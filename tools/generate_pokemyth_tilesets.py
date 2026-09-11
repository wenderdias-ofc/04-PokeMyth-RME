#!/usr/bin/env python3
"""Generate RME tileset XMLs from PokeMyth items.lua categories.

Replaces stock Tibia palette tilesets with PokeMyth-correct ID groupings.
Writes into data/materials and bin/data/materials under the RME root.
"""

from __future__ import annotations

import argparse
import re
import shutil
import xml.sax.saxutils as saxutils
from collections import defaultdict
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
RME_ROOT = SCRIPT_DIR.parent
DEFAULT_ITEMS_LUA = (
    Path(r"C:\PokeTibiaProject\PokeMyth\Game\PokeMyth-Server\data\items\items.lua")
)
DEFAULT_WALLS_BRUSH = RME_ROOT / "data" / "materials" / "brushs" / "walls.xml"
OUTPUT_ROOTS = [
    RME_ROOT / "data" / "materials",
    RME_ROOT / "bin" / "data" / "materials",
]

# (filename stem, display name, xml wrapper section, predicate)
# ambient buckets use name-based predicates applied only to ambient category.
SIMPLE_SECTION_TILESETS = [
    ("pokemon", "Pokemon", "items", "pokemon"),
    ("containers", "Containers", "items", "containers"),
    ("equipment", "Equipment", "items", "equipment"),
    ("fields", "Fields", "items", "fields"),
    ("consumables", "Consumables", "items", "consumables"),
    ("loot", "Loot", "items", "loot"),
    ("misc", "Misc", "items", "misc"),
    ("structures", "Structures", "doodad_and_raw", "structures"),
]


def parse_items_lua(path: Path) -> dict[str, dict[int, str]]:
    """Return {category: {id: name}} using top-level items.lua keys."""
    text = path.read_text(encoding="utf-8", errors="replace")

    cat_starts: list[tuple[str, int]] = []
    for m in re.finditer(r"(?m)^\t(\w+)\s*=\s*\{", text):
        cat_starts.append((m.group(1), m.start()))

    categories: dict[str, dict[int, str]] = {}
    for i, (name, start) in enumerate(cat_starts):
        end = cat_starts[i + 1][1] if i + 1 < len(cat_starts) else len(text)
        block = text[start:end]
        id_names: dict[int, str] = {}
        # Walk brace-balanced table entries that start with id= or fromId=
        pos = 0
        markers = ("{ id =", "{id =", "{ fromId =", "{fromId =")
        while True:
            found = -1
            for marker in markers:
                idx = block.find(marker, pos)
                if idx != -1 and (found == -1 or idx < found):
                    found = idx
            if found == -1:
                break
            depth = 0
            j = found
            while j < len(block):
                ch = block[j]
                if ch == "{":
                    depth += 1
                elif ch == "}":
                    depth -= 1
                    if depth == 0:
                        j += 1
                        break
                j += 1
            entry = block[found:j]
            pos = j

            name_m = re.search(r'name\s*=\s*"((?:\\.|[^"\\])*)"', entry)
            item_name = name_m.group(1) if name_m else ""

            id_m = re.search(r"\bid\s*=\s*(\d+)", entry)
            from_m = re.search(r"fromId\s*=\s*(\d+)", entry)
            to_m = re.search(r"toId\s*=\s*(\d+)", entry)

            if id_m:
                iid = int(id_m.group(1))
                if iid > 0:
                    id_names[iid] = item_name
            elif from_m:
                a = int(from_m.group(1))
                b = int(to_m.group(1)) if to_m else a
                if b < a:
                    b = a
                # Safety cap for corrupt ranges
                if b - a > 50000:
                    continue
                for iid in range(a, b + 1):
                    if iid > 0:
                        id_names[iid] = item_name

        categories[name] = id_names
    return categories


def compact_ranges(ids: list[int]) -> list[tuple[int, int]]:
    if not ids:
        return []
    ids = sorted(set(ids))
    ranges: list[tuple[int, int]] = []
    start = prev = ids[0]
    for iid in ids[1:]:
        if iid == prev + 1:
            prev = iid
            continue
        ranges.append((start, prev))
        start = prev = iid
    ranges.append((start, prev))
    return ranges


def xml_item_lines(ids: list[int], indent: str = "\t\t\t") -> list[str]:
    lines: list[str] = []
    for a, b in compact_ranges(ids):
        if a == b:
            lines.append(f'{indent}<item id="{a}"/>')
        else:
            lines.append(f'{indent}<item fromid="{a}" toid="{b}"/>')
    return lines


def ambient_bucket(name: str) -> str:
    n = name.lower()
    if "wall" in n:
        return "walls"
    if "roof" in n:
        return "roofs"
    if "floor" in n or "tile" in n or "marble" in n:
        return "floors"
    if "grass" in n:
        return "grass"
    if "water" in n or "sea" in n or "swamp" in n:
        return "water"
    if "tree" in n or "bush" in n:
        return "trees"
    if "rock" in n or ("stone" in n and "wall" not in n):
        return "rocks"
    if "sand" in n or "dirt" in n or "earth" in n or "mud" in n:
        return "earth"
    if "snow" in n or "ice" in n:
        return "snow"
    return "ambient"


def parse_valid_wall_brushes(
    walls_brush_path: Path, id_to_name: dict[int, str]
) -> list[str]:
    """Return brush names whose server_lookid exists and is a wall-like name."""
    if not walls_brush_path.is_file():
        return []
    text = walls_brush_path.read_text(encoding="utf-8", errors="replace")
    valid: list[str] = []
    seen: set[str] = set()
    for m in re.finditer(
        r'<brush\s+name="([^"]+)"[^>]*server_lookid="(\d+)"', text
    ):
        brush_name = m.group(1)
        lookid = int(m.group(2))
        item_name = id_to_name.get(lookid, "")
        if not item_name:
            continue
        if "wall" not in item_name.lower() and "wall" not in brush_name.lower():
            # still allow if lookid name has wall from brush name heuristic
            if "wall" not in brush_name.lower() and "palisade" not in brush_name.lower():
                continue
        if brush_name in seen:
            continue
        seen.add(brush_name)
        valid.append(brush_name)
    return valid


def write_tileset_file(
    path: Path,
    tileset_name: str,
    section: str,
    ids: list[int],
    brush_names: list[str] | None = None,
) -> None:
    lines = [
        '<?xml version="1.0" encoding="UTF-8"?>',
        "<materials>",
        f'\t<tileset name="{saxutils.escape(tileset_name)}">',
        f"\t\t<{section}>",
    ]
    if brush_names:
        for bn in brush_names:
            lines.append(f'\t\t\t<brush name="{saxutils.escape(bn)}"/>')
    lines.extend(xml_item_lines(ids))
    lines.append(f"\t\t</{section}>")
    lines.append("\t</tileset>")
    lines.append("</materials>")
    lines.append("")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(lines), encoding="utf-8")


def write_tilesets_index(path: Path, stems: list[str]) -> None:
    lines = [
        '<?xml version="1.0" encoding="UTF-8"?>',
        "<materials>",
        "\t<!-- PokeMyth tilesets generated from items.lua -->",
    ]
    for stem in stems:
        lines.append(f'\t<include file="tilesets/{stem}.xml"/>')
    lines.append("</materials>")
    lines.append("")
    path.write_text("\n".join(lines), encoding="utf-8")


def clear_old_tilesets(tilesets_dir: Path, keep_stems: set[str]) -> None:
    if not tilesets_dir.is_dir():
        return
    for f in tilesets_dir.glob("*.xml"):
        if f.stem not in keep_stems:
            f.unlink()


def generate(
    items_lua: Path,
    walls_brush: Path,
    output_roots: list[Path],
    delete_sqlite: bool = True,
) -> dict:
    categories = parse_items_lua(items_lua)

    # Flat id -> name from all categories (later overwrites earlier is fine)
    id_to_name: dict[int, str] = {}
    for cat_map in categories.values():
        id_to_name.update(cat_map)

    # Ambient buckets
    ambient = categories.get("ambient", {})
    buckets: dict[str, list[int]] = defaultdict(list)
    for iid, name in ambient.items():
        buckets[ambient_bucket(name)].append(iid)

    wall_brushes = parse_valid_wall_brushes(walls_brush, id_to_name)

    ambient_tilesets = [
        ("walls", "Walls", "terrain_and_raw", buckets.get("walls", []), wall_brushes),
        ("floors", "Floors", "terrain_and_raw", buckets.get("floors", []), None),
        ("grass", "Grass", "terrain_and_raw", buckets.get("grass", []), None),
        ("water", "Water", "terrain_and_raw", buckets.get("water", []), None),
        ("earth", "Earth", "terrain_and_raw", buckets.get("earth", []), None),
        ("snow", "Snow", "terrain_and_raw", buckets.get("snow", []), None),
        ("roofs", "Roofs", "terrain_and_raw", buckets.get("roofs", []), None),
        ("trees", "Trees", "doodad_and_raw", buckets.get("trees", []), None),
        ("rocks", "Rocks", "doodad_and_raw", buckets.get("rocks", []), None),
        ("ambient", "Ambient", "doodad_and_raw", buckets.get("ambient", []), None),
    ]

    generated: list[tuple[str, str, int]] = []
    stems: list[str] = []

    # Deterministic order matching plan: terrain-ish first, then doodad, then items
    for stem, display, section, ids, brushes in ambient_tilesets:
        stems.append(stem)
        generated.append((stem, display, len(set(ids))))

    for stem, display, section, cat_key in SIMPLE_SECTION_TILESETS:
        stems.append(stem)
        cat_ids = list(categories.get(cat_key, {}).keys())
        generated.append((stem, display, len(set(cat_ids))))

    for out_root in output_roots:
        tilesets_dir = out_root / "tilesets"
        tilesets_dir.mkdir(parents=True, exist_ok=True)

        # Write ambient-derived
        for stem, display, section, ids, brushes in ambient_tilesets:
            write_tileset_file(
                tilesets_dir / f"{stem}.xml",
                display,
                section,
                ids,
                brush_names=brushes,
            )

        # Write simple category tilesets
        for stem, display, section, cat_key in SIMPLE_SECTION_TILESETS:
            cat_ids = list(categories.get(cat_key, {}).keys())
            write_tileset_file(
                tilesets_dir / f"{stem}.xml",
                display,
                section,
                cat_ids,
            )

        clear_old_tilesets(tilesets_dir, set(stems))
        write_tilesets_index(out_root / "tilesets.xml", stems)

        if delete_sqlite:
            db = out_root / "materials.db"
            if db.is_file():
                db.unlink()

    return {
        "categories_found": sorted(categories.keys()),
        "tilesets": generated,
        "wall_brushes": wall_brushes,
        "total_named_ids": len(id_to_name),
        "output_roots": [str(p) for p in output_roots],
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--items-lua",
        type=Path,
        default=DEFAULT_ITEMS_LUA,
        help="Path to server items.lua",
    )
    parser.add_argument(
        "--walls-brush",
        type=Path,
        default=DEFAULT_WALLS_BRUSH,
        help="Path to walls.xml brushes for optional valid wall brush links",
    )
    parser.add_argument(
        "--keep-sqlite",
        action="store_true",
        help="Do not delete materials.db",
    )
    args = parser.parse_args()

    if not args.items_lua.is_file():
        raise SystemExit(f"items.lua not found: {args.items_lua}")

    # Ensure materials.xml still includes tilesets.xml in each root
    for root in OUTPUT_ROOTS:
        materials = root / "materials.xml"
        if not materials.is_file():
            materials.parent.mkdir(parents=True, exist_ok=True)
            materials.write_text(
                "\n".join(
                    [
                        '<?xml version="1.0" encoding="UTF-8"?>',
                        "<materials>",
                        '\t<metaitem id="80"/>',
                        '\t<metaitem id="81"/>',
                        '\t<metaitem id="82"/>',
                        '\t<metaitem id="83"/>',
                        '\t<metaitem id="84"/>',
                        '\t<metaitem id="85"/>',
                        '\t<metaitem id="86"/>',
                        '\t<metaitem id="87"/>',
                        '\t<metaitem id="88"/>',
                        '\t<metaitem id="89"/>',
                        '\t<include file="borders.xml"/>',
                        '\t<include file="brushs.xml"/>',
                        '\t<include file="tilesets.xml"/>',
                        "</materials>",
                        "",
                    ]
                ),
                encoding="utf-8",
            )

    result = generate(
        args.items_lua,
        args.walls_brush,
        OUTPUT_ROOTS,
        delete_sqlite=not args.keep_sqlite,
    )

    print("PokeMyth tilesets generated.")
    print(f"  items.lua: {args.items_lua}")
    print(f"  named IDs: {result['total_named_ids']}")
    print(f"  categories: {', '.join(result['categories_found'])}")
    print(f"  wall brushes kept: {len(result['wall_brushes'])}")
    for stem, display, count in result["tilesets"]:
        print(f"  - {display} ({stem}.xml): {count} ids")
    for path in result["output_roots"]:
        print(f"  wrote: {path}")
    if result["wall_brushes"]:
        preview = ", ".join(result["wall_brushes"][:12])
        more = "" if len(result["wall_brushes"]) <= 12 else "..."
        print(f"  wall brush sample: {preview}{more}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
