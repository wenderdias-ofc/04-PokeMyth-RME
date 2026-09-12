#!/usr/bin/env python3
"""Filter stock Tibia borders/brushes down to IDs that exist in PokeMyth.

Stock RME materials reference classic Tibia server IDs. PokeMyth items.lua / items.otb
only contain a subset (and ground-ness comes from OTB group). Loading those files as-is
floods RME with Invalid item ID / no itemtype / not ground item / brush load errors.

This generator:
  1. Builds an item catalog from items.lua (required in normal use) and optional items.otb
  2. Drops border sprites and brush members whose IDs are not in that catalog
  3. Drops borders/brushes that become empty, plus dangling friend/border/to refs
  4. Writes the result into both data/materials and bin/data/materials
  5. Optionally regenerates PokeMyth tilesets (including wall-brush links)

When items.lua changes:
  python tools/generate_pokemyth_materials.py --items-lua /path/to/items.lua
  python tools/generate_pokemyth_materials.py --items-lua /path/to/items.lua --items-otb /path/to/items.otb

OTB is optional but preferred: it is the authority for "does this ID exist" and
"is this a ground tile". Without it, named items.lua IDs are the allowlist and the
editor skips leftover wrong-typed ground members at load time.
"""

from __future__ import annotations

import argparse
import re
import sys
import xml.etree.ElementTree as ET
import xml.sax.saxutils as saxutils
from collections import defaultdict
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
RME_ROOT = SCRIPT_DIR.parent
if str(SCRIPT_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPT_DIR))

from pokemyth_items import ItemCatalog, load_catalog  # noqa: E402

OUTPUT_ROOTS = [
    RME_ROOT / "data" / "materials",
    RME_ROOT / "bin" / "data" / "materials",
]
STOCK_MATERIALS = SCRIPT_DIR / "stock_materials"
SOURCE_MATERIALS = STOCK_MATERIALS

BRUSH_INDEX_FILES = [
    "animals.xml",
    "brushes.xml",
    "constructions.xml",
    "decorations.xml",
    "doodads.xml",
    "fields.xml",
    "flowers.xml",
    "grass.xml",
    "grounds.xml",
    "holes.xml",
    "natural_products.xml",
    "plants.xml",
    "statues.xml",
    "stones.xml",
    "trees.xml",
    "tiny_borders.xml",
    "walls.xml",
]


def _escape_ampersands(text: str) -> str:
    return re.sub(r"&(?!amp;|lt;|gt;|quot;|apos;|#)", "&amp;", text)


def parse_materials_xml(path: Path) -> ET.Element:
    text = path.read_text(encoding="utf-8", errors="replace")
    text = _escape_ampersands(text)
    return ET.fromstring(text)


def _attr_int(elem: ET.Element, *names: str) -> int:
    for name in names:
        raw = elem.get(name)
        if raw is not None and str(raw).strip() != "":
            try:
                return int(raw)
            except ValueError:
                return 0
    return 0


def _elem_to_string(elem: ET.Element, indent: int = 0) -> list[str]:
    pad = "\t" * indent
    attrs = "".join(
        f' {k}="{saxutils.escape(v, {'"': "&quot;"})}"' for k, v in elem.attrib.items()
    )
    children = list(elem)
    text = saxutils.escape((elem.text or "").strip())
    if not children and not text:
        return [f"{pad}<{elem.tag}{attrs}/>"]
    if not children:
        return [f"{pad}<{elem.tag}{attrs}>{text}</{elem.tag}>"]
    lines = [f"{pad}<{elem.tag}{attrs}>"]
    if text:
        lines.append(f"{pad}\t{text}")
    for child in children:
        lines.extend(_elem_to_string(child, indent + 1))
    lines.append(f"{pad}</{elem.tag}>")
    return lines


def write_materials_xml(path: Path, children: list[ET.Element], header_comment: str) -> None:
    lines = [
        '<?xml version="1.0" encoding="UTF-8"?>',
        f"<!-- {header_comment} -->",
        "<materials>",
    ]
    for child in children:
        lines.extend(_elem_to_string(child, 1))
    lines.append("</materials>")
    lines.append("")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(lines), encoding="utf-8")


def filter_border(elem: ET.Element, catalog: ItemCatalog) -> ET.Element | None:
    original_items = [c for c in list(elem) if c.tag == "borderitem"]
    kept: list[ET.Element] = []
    for child in list(elem):
        if child.tag != "borderitem":
            kept.append(child)
            continue
        item_id = _attr_int(child, "item")
        if catalog.exists(item_id):
            kept.append(child)
    remaining = [c for c in kept if c.tag == "borderitem"]
    if not remaining:
        return None
    # Full 12-edge sets that collapsed to a couple of leftovers paint badly;
    # keep a usable partial (>=4 edges) or a small border that fully resolved.
    if len(original_items) >= 4 and len(remaining) < 4:
        return None
    if len(original_items) < 4 and len(remaining) != len(original_items):
        return None
    out = ET.Element("border", elem.attrib)
    out.extend(kept)
    return out


def _required_ids_in_item_bearing_node(elem: ET.Element) -> list[int]:
    ids: list[int] = []
    tag = elem.tag
    if tag == "item":
        ids.append(_attr_int(elem, "id"))
    elif tag == "door":
        ids.append(_attr_int(elem, "id"))
    elif tag == "carpet":
        ids.append(_attr_int(elem, "id"))
    elif tag == "borderitem":
        ids.append(_attr_int(elem, "item"))
    elif tag == "match_item":
        ids.append(_attr_int(elem, "id"))
    elif tag == "replace_item":
        ids.append(_attr_int(elem, "id"))
        ids.append(_attr_int(elem, "with"))
    elif tag == "replace_border":
        ids.append(_attr_int(elem, "with"))
    return [i for i in ids if i > 0]


def _node_ids_valid(elem: ET.Element, catalog: ItemCatalog, require_ground: bool) -> bool:
    for item_id in _required_ids_in_item_bearing_node(elem):
        if not catalog.exists(item_id):
            return False
        if require_ground and elem.tag == "item" and not catalog.is_ground(item_id):
            return False
    ge = _attr_int(elem, "ground_equivalent")
    if ge:
        if not catalog.exists(ge):
            return False
        if not catalog.is_ground(ge):
            return False
    return True


def filter_tree(elem: ET.Element, catalog: ItemCatalog, require_ground_items: bool) -> ET.Element | None:
    """Deep-copy elem, dropping children whose item IDs are unknown / wrong-typed."""
    if not _node_ids_valid(elem, catalog, require_ground_items):
        return None

    out = ET.Element(elem.tag, elem.attrib)
    for child in list(elem):
        child_require = require_ground_items and child.tag == "item" and elem.tag == "brush"
        # Ground <item> members must be ground when we know types; nested doodad
        # <item> nodes are decorations, never require ground.
        if elem.tag == "brush" and elem.get("type") == "ground" and child.tag == "item":
            child_require = True
        else:
            child_require = False
        kept = filter_tree(child, catalog, child_require)
        if kept is not None:
            out.append(kept)

    # Drop now-empty structural wrappers that are useless without children.
    empty_if_childless = {
        "composite",
        "alternate",
        "tile",
        "wall",
        "specific",
        "conditions",
        "actions",
        "table",
        "carpet",
    }
    if elem.tag in empty_if_childless and len(out) == 0:
        # carpet/table nodes may be id-only (no children) — keep those.
        if elem.tag in ("carpet", "table") and elem.get("id"):
            return out
        return None
    return out


def brush_is_forward_decl(elem: ET.Element) -> bool:
    return len(list(elem)) == 0


def brush_still_useful(elem: ET.Element) -> bool:
    """A defined brush must keep at least one paintable member."""
    if brush_is_forward_decl(elem):
        return True
    brush_type = (elem.get("type") or "").lower()
    if brush_type in ("ground", "border"):
        return any(c.tag == "item" for c in elem)
    if brush_type == "wall":
        return any(c.tag == "item" or (c.tag == "wall" and any(x.tag == "item" for x in c)) for c in elem.iter())
    if brush_type == "wall decoration":
        return any(c.tag == "item" for c in elem.iter())
    if brush_type == "carpet":
        return any(c.tag == "carpet" or c.tag == "item" for c in elem.iter())
    if brush_type == "table":
        return any(c.tag == "item" for c in elem.iter())
    # doodad and unknown
    return any(c.tag in ("item", "composite") for c in elem.iter() if c is not elem)


def collect_brush_names(files: list[tuple[str, list[ET.Element]]]) -> set[str]:
    names: set[str] = set()
    for _, brushes in files:
        for brush in brushes:
            name = brush.get("name")
            if name:
                names.add(name)
    return names


def collect_border_ids(borders: list[ET.Element]) -> set[int]:
    ids: set[int] = set()
    for border in borders:
        bid = _attr_int(border, "id")
        if bid:
            ids.add(bid)
    return ids


def scrub_brush_refs(brush: ET.Element, live_brushes: set[str], live_borders: set[int]) -> None:
    keep_children: list[ET.Element] = []
    for child in list(brush):
        if child.tag in ("friend", "enemy"):
            name = child.get("name") or ""
            if name in ("all", "none") or name in live_brushes:
                keep_children.append(child)
            continue
        if child.tag == "border":
            bid = _attr_int(child, "id")
            if bid and bid not in live_borders:
                continue
            to = child.get("to")
            if to and to not in ("all", "none") and to not in live_brushes:
                child.attrib.pop("to", None)
            # Drop specific cases that reference missing borders / items (already filtered)
            specifics = [s for s in list(child) if s.tag == "specific"]
            for spec in specifics:
                for cond in list(spec):
                    if cond.tag == "conditions":
                        for match in list(cond):
                            if match.tag == "match_border" and _attr_int(match, "id") not in live_borders:
                                cond.remove(match)
                if len(spec) == 0:
                    child.remove(spec)
            keep_children.append(child)
            continue
        if child.tag == "optional":
            bid = _attr_int(child, "id")
            if bid and bid not in live_borders:
                continue
            keep_children.append(child)
            continue
        keep_children.append(child)
    brush[:] = keep_children


def drop_useless_after_scrub(brush: ET.Element) -> bool:
    return brush_still_useful(brush)


def filter_borders_file(src: Path, catalog: ItemCatalog) -> tuple[list[ET.Element], dict[str, int]]:
    root = parse_materials_xml(src)
    kept: list[ET.Element] = []
    stats = {"borders_in": 0, "borders_out": 0, "borderitems_in": 0, "borderitems_out": 0}
    for child in list(root):
        if child.tag != "border":
            continue
        stats["borders_in"] += 1
        stats["borderitems_in"] += sum(1 for c in child if c.tag == "borderitem")
        filtered = filter_border(child, catalog)
        if filtered is None:
            continue
        stats["borders_out"] += 1
        stats["borderitems_out"] += sum(1 for c in filtered if c.tag == "borderitem")
        kept.append(filtered)
    return kept, stats


def filter_brush_file(
    src: Path, catalog: ItemCatalog
) -> tuple[list[ET.Element], dict[str, int]]:
    root = parse_materials_xml(src)
    kept: list[ET.Element] = []
    stats = defaultdict(int)
    for child in list(root):
        if child.tag != "brush":
            continue
        stats["brushes_in"] += 1
        btype = (child.get("type") or "").lower()
        stats[f"type_{btype}_in"] += 1
        if brush_is_forward_decl(child):
            kept.append(ET.Element("brush", child.attrib))
            continue
        require_ground = btype in ("ground", "border")
        filtered = filter_tree(child, catalog, require_ground)
        if filtered is None or not brush_still_useful(filtered):
            stats["brushes_dropped"] += 1
            continue
        # If lookid/server_lookid vanished, retarget to first remaining item.
        look = _attr_int(filtered, "lookid", "server_lookid")
        if look and not catalog.exists(look):
            replacement = None
            for node in filtered.iter():
                if node.tag == "item":
                    replacement = _attr_int(node, "id")
                    if replacement:
                        break
            if replacement:
                if "lookid" in filtered.attrib:
                    filtered.set("lookid", str(replacement))
                if "server_lookid" in filtered.attrib:
                    filtered.set("server_lookid", str(replacement))
            else:
                filtered.attrib.pop("lookid", None)
                filtered.attrib.pop("server_lookid", None)
        kept.append(filtered)
        stats["brushes_out"] += 1
        stats[f"type_{btype}_out"] += 1
    return kept, dict(stats)


def prune_forward_decls(files: list[tuple[str, list[ET.Element]]]) -> None:
    defined: set[str] = set()
    for _, brushes in files:
        for brush in brushes:
            if not brush_is_forward_decl(brush) and brush.get("name"):
                defined.add(brush.get("name") or "")
    for _, brushes in files:
        brushes[:] = [
            b
            for b in brushes
            if not brush_is_forward_decl(b) or (b.get("name") or "") in defined
        ]


def write_index(path: Path, includes: list[str], comment: str) -> None:
    lines = [
        '<?xml version="1.0" encoding="UTF-8"?>',
        f"<!-- {comment} -->",
        "<materials>",
    ]
    for rel in includes:
        lines.append(f'\t<include file="{rel}"/>')
    lines.append("</materials>")
    lines.append("")
    path.write_text("\n".join(lines), encoding="utf-8")


def sync_to_roots(
    borders: list[ET.Element],
    brush_files: list[tuple[str, list[ET.Element]]],
    header: str,
) -> None:
    live_brush_files = [(name, elems) for name, elems in brush_files if elems]
    for out_root in OUTPUT_ROOTS:
        borders_dir = out_root / "borders"
        brush_dir = out_root / "brushs"
        borders_dir.mkdir(parents=True, exist_ok=True)
        brush_dir.mkdir(parents=True, exist_ok=True)

        write_materials_xml(borders_dir / "borders.xml", borders, header)
        write_index(out_root / "borders.xml", ["borders/borders.xml"], header)

        present: list[str] = []
        wanted = {name for name, _ in live_brush_files}
        for name, elems in live_brush_files:
            write_materials_xml(brush_dir / name, elems, header)
            present.append(f"brushs/{name}")
        for stale in brush_dir.glob("*.xml"):
            if stale.name not in wanted:
                stale.unlink()
        write_index(out_root / "brushs.xml", present, header)

        db = out_root / "materials.db"
        if db.is_file():
            db.unlink()


def patch_wall_tileset_brushes(live_wall_names: list[str]) -> None:
    """Replace <brush name=...> entries in walls tileset with surviving wall brushes."""
    for out_root in OUTPUT_ROOTS:
        path = out_root / "tilesets" / "walls.xml"
        if not path.is_file():
            continue
        root = parse_materials_xml(path)
        tileset = root.find("tileset")
        if tileset is None:
            continue
        section = None
        for child in tileset:
            if child.tag in ("terrain_and_raw", "items", "doodad_and_raw"):
                section = child
                break
        if section is None:
            continue
        items = [c for c in list(section) if c.tag != "brush"]
        section[:] = []
        for name in live_wall_names:
            ET.SubElement(section, "brush", {"name": name})
        section.extend(items)
        # Reuse existing tileset writer style
        from generate_pokemyth_tilesets import write_tileset_file

        ids: list[int] = []
        for item in items:
            if item.get("id"):
                ids.append(int(item.get("id")))
            elif item.get("fromid") and item.get("toid"):
                a, b = int(item.get("fromid")), int(item.get("toid"))
                ids.extend(range(a, b + 1))
        write_tileset_file(path, "Walls", section.tag, ids, brush_names=live_wall_names)


def generate(
    catalog: ItemCatalog,
    source_root: Path = SOURCE_MATERIALS,
    also_tilesets: bool = False,
    items_lua: Path | None = None,
) -> dict:
    header = (
        "Generated by tools/generate_pokemyth_materials.py from PokeMyth item IDs. "
        "Regenerate when items.lua / items.otb change."
    )
    borders, border_stats = filter_borders_file(
        source_root / "borders" / "borders.xml", catalog
    )
    live_borders = collect_border_ids(borders)

    brush_files: list[tuple[str, list[ET.Element]]] = []
    brush_stats: dict[str, dict] = {}
    for name in BRUSH_INDEX_FILES:
        src = source_root / "brushs" / name
        if not src.is_file():
            continue
        kept, stats = filter_brush_file(src, catalog)
        brush_files.append((name, kept))
        brush_stats[name] = stats

    # Two-pass ref scrub so friend/to/border ids match survivors
    prune_forward_decls(brush_files)
    live_brushes = collect_brush_names(brush_files)
    for _name, brushes in brush_files:
        for brush in brushes:
            scrub_brush_refs(brush, live_brushes, live_borders)
        brushes[:] = [b for b in brushes if drop_useless_after_scrub(b)]
    prune_forward_decls(brush_files)
    live_brushes = collect_brush_names(brush_files)

    # Final wall-brush names (defined, not stubs), stable order
    wall_names: list[str] = []
    seen: set[str] = set()
    for name, brushes in brush_files:
        if name != "walls.xml":
            continue
        for brush in brushes:
            bname = brush.get("name") or ""
            if brush_is_forward_decl(brush) or not bname or bname in seen:
                continue
            if (brush.get("type") or "").lower() != "wall":
                continue
            seen.add(bname)
            wall_names.append(bname)

    sync_to_roots(borders, brush_files, header)
    patch_wall_tileset_brushes(wall_names)

    if also_tilesets and items_lua and items_lua.is_file():
        from generate_pokemyth_tilesets import DEFAULT_WALLS_BRUSH, generate as gen_tilesets

        gen_tilesets(
            items_lua,
            OUTPUT_ROOTS[0] / "brushs" / "walls.xml",
            OUTPUT_ROOTS,
            delete_sqlite=True,
        )

    return {
        "catalog": catalog.source,
        "borders": border_stats,
        "brushes": brush_stats,
        "live_brushes": len(live_brushes),
        "live_borders": len(live_borders),
        "wall_brushes": wall_names,
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--items-lua",
        type=Path,
        default=None,
        help="Path to PokeMyth Server data/items/items.lua",
    )
    parser.add_argument(
        "--items-otb",
        type=Path,
        default=None,
        help="Optional items.otb (authoritative existence + ground group)",
    )
    parser.add_argument(
        "--source-materials",
        type=Path,
        default=SOURCE_MATERIALS,
        help="Stock materials tree to filter (defaults to tools/stock_materials)",
    )
    parser.add_argument(
        "--skip-tilesets",
        action="store_true",
        help="Do not regenerate tileset XMLs even if items.lua is provided",
    )
    args = parser.parse_args()

    tilesets_dir = RME_ROOT / "data" / "materials" / "tilesets"
    catalog = load_catalog(args.items_lua, args.items_otb, tilesets_dir)

    # Filter from a snapshot of the current source so re-running is idempotent
    # on already-filtered files (unknown IDs are already gone).
    result = generate(
        catalog,
        source_root=args.source_materials,
        also_tilesets=not args.skip_tilesets,
        items_lua=args.items_lua,
    )

    print("PokeMyth borders/brushes generated.")
    print(f"  catalog: {result['catalog']}")
    b = result["borders"]
    print(
        f"  borders: {b['borders_out']}/{b['borders_in']} kept "
        f"({b['borderitems_out']}/{b['borderitems_in']} sprites)"
    )
    print(f"  live brushes: {result['live_brushes']}")
    print(f"  wall brushes linked: {len(result['wall_brushes'])}")
    for name, stats in result["brushes"].items():
        inn = stats.get("brushes_in", 0)
        out = stats.get("brushes_out", 0)
        dropped = stats.get("brushes_dropped", 0)
        print(f"    {name}: {out} kept / {inn} in ({dropped} dropped)")
    for path in OUTPUT_ROOTS:
        print(f"  wrote: {path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
