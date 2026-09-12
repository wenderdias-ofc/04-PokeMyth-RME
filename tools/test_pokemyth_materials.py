#!/usr/bin/env python3
"""Sanity checks for generated PokeMyth materials (no items.lua required)."""

from __future__ import annotations

import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
RME_ROOT = SCRIPT_DIR.parent
sys.path.insert(0, str(SCRIPT_DIR))

from generate_pokemyth_materials import (  # noqa: E402
    OUTPUT_ROOTS,
    _attr_int,
    parse_materials_xml,
)
from pokemyth_items import load_catalog  # noqa: E402


def main() -> int:
    catalog = load_catalog(None, None, RME_ROOT / "data" / "materials" / "tilesets")
    errors: list[str] = []

    item_attrs = {
        "item": ("id",),
        "door": ("id",),
        "borderitem": ("item",),
        "carpet": ("id",),
        "match_item": ("id",),
        "replace_item": ("id", "with"),
        "replace_border": ("with",),
    }

    for root in OUTPUT_ROOTS:
        borders_path = root / "borders" / "borders.xml"
        if not borders_path.is_file():
            errors.append(f"missing {borders_path}")
            continue
        try:
            borders_root = parse_materials_xml(borders_path)
        except Exception as exc:
            errors.append(f"parse {borders_path}: {exc}")
            continue
        live_borders = {
            _attr_int(b, "id") for b in borders_root if b.tag == "border" and _attr_int(b, "id")
        }
        live_brushes: set[str] = set()
        brush_dir = root / "brushs"
        for path in sorted(brush_dir.glob("*.xml")):
            try:
                tree = parse_materials_xml(path)
            except Exception as exc:
                errors.append(f"parse {path}: {exc}")
                continue
            for el in tree.iter():
                if el.tag == "brush" and el.get("name"):
                    live_brushes.add(el.get("name") or "")
                names = item_attrs.get(el.tag)
                if not names:
                    continue
                for attr in names:
                    iid = _attr_int(el, attr)
                    if iid and not catalog.exists(iid):
                        errors.append(f"{path.name}: unknown {el.tag} {attr}={iid}")

        for path in sorted(brush_dir.glob("*.xml")):
            tree = parse_materials_xml(path)
            for el in tree.iter():
                if el.tag in ("friend", "enemy"):
                    name = el.get("name") or ""
                    if name not in ("all", "none") and name not in live_brushes:
                        errors.append(f"{path.name}: dangling friend/enemy {name}")
                if el.tag in ("border", "optional", "match_border"):
                    bid = _attr_int(el, "id")
                    if bid and bid not in live_borders:
                        errors.append(f"{path.name}: dangling border id {bid}")
                if el.tag == "border":
                    to = el.get("to")
                    if to and to not in ("all", "none") and to not in live_brushes:
                        errors.append(f"{path.name}: dangling to={to}")

        walls_ts = root / "tilesets" / "walls.xml"
        if walls_ts.is_file():
            tree = parse_materials_xml(walls_ts)
            for el in tree.iter():
                if el.tag == "brush":
                    name = el.get("name") or ""
                    if name not in live_brushes:
                        errors.append(f"tileset walls: missing brush {name}")

        if not live_borders:
            errors.append(f"{root}: no borders kept")
        if "grass" not in live_brushes or "void" not in live_brushes:
            errors.append(f"{root}: expected core ground brushes grass/void")

    if errors:
        print("FAIL")
        for err in errors[:50]:
            print(" ", err)
        if len(errors) > 50:
            print(f"  ... {len(errors) - 50} more")
        return 1
    print("OK: generated materials only reference catalog IDs and live brushes/borders")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
