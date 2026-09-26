#!/usr/bin/env python3
"""Assert C++ CategoryNode K-full matches the locked 74-leaf wire contract."""

from __future__ import annotations

import re
import struct
import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
RME_ROOT = SCRIPT_DIR.parent
sys.path.insert(0, str(SCRIPT_DIR))

from pokemyth_categories import (  # noqa: E402
    CATEGORY_KEYS,
    CATEGORY_UI_PATHS,
    DAT_SECTION_COUNT,
    DAT_SIGNATURE,
    ITEM_ATTR_DATCATEGORY,
    category_key,
    is_known_dat_category,
)
from pokemyth_items import (  # noqa: E402
    ITEM_ATTR_SERVERID,
    _read_otb_item_attrs,
)

HEADER = RME_ROOT / "source" / "thing_category.h"
REGISTRY = RME_ROOT / "source" / "thing_category.cpp"
ITEMS_PY = SCRIPT_DIR / "pokemyth_items.py"
GRAPHICS = RME_ROOT / "source" / "graphics.cpp"
PALETTE = RME_ROOT / "source" / "palette_brushlist.cpp"

NATIVE_DAT_SIGNATURE = 0x504D4A33
UI_GROUPS = ("Items", "Outfits", "Pokemon", "Effects", "Missiles")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def parse_cpp_signature(header: str) -> int:
    match = re.search(r"\bDatSignature\s*=\s*(0x[0-9A-Fa-f]+)u", header)
    if not match:
        raise SystemExit("missing rme_wire::DatSignature")
    return int(match.group(1), 16)


def parse_cpp_keys(registry: str) -> list[str]:
    keys = re.findall(r'"([A-Za-z][A-Za-z0-9]*)",\s*"[^"]+"\s*\}', registry)
    if not keys:
        raise SystemExit("failed to parse CategoryDefinition keys")
    return keys


def parse_cpp_enum_last(header: str) -> int:
    match = re.search(r"Last\s*=\s*(\d+)", header)
    if not match:
        raise SystemExit("missing ThingCategory::Last")
    return int(match.group(1))


def empty_section_dat() -> bytes:
    header = struct.pack("<I", DAT_SIGNATURE)
    header += struct.pack("<" + "H" * DAT_SECTION_COUNT, *([0] * DAT_SECTION_COUNT))
    return header


def parse_dat_header(blob: bytes) -> tuple[int, list[int]]:
    if len(blob) < 4 + 2 * DAT_SECTION_COUNT:
        raise ValueError(f"DAT too small for {DAT_SECTION_COUNT}-section header")
    signature = struct.unpack_from("<I", blob, 0)[0]
    counts = list(struct.unpack_from("<" + "H" * DAT_SECTION_COUNT, blob, 4))
    return signature, counts


def main() -> int:
    errors: list[str] = []
    header = _read(HEADER)
    registry = _read(REGISTRY)
    items_py = _read(ITEMS_PY)
    graphics = _read(GRAPHICS)
    palette = _read(PALETTE)

    if DAT_SIGNATURE != NATIVE_DAT_SIGNATURE:
        errors.append(f"Python DAT_SIGNATURE 0x{DAT_SIGNATURE:08X} != 0x{NATIVE_DAT_SIGNATURE:08X}")
    cpp_sig = parse_cpp_signature(header)
    if cpp_sig != DAT_SIGNATURE:
        errors.append(f"C++ DatSignature 0x{cpp_sig:08X} != 0x{DAT_SIGNATURE:08X}")
    if "0x504D4A33" not in header:
        errors.append("thing_category.h must name 0x504D4A33")
    if "0x504D2433" in header or "0x504D2433" in graphics:
        errors.append("v1.1 36-section signature 0x504D2433 must not remain as native")

    last = parse_cpp_enum_last(header)
    if last != DAT_SECTION_COUNT:
        errors.append(f"ThingCategory::Last {last} != {DAT_SECTION_COUNT}")

    cpp_keys = parse_cpp_keys(registry)
    if cpp_keys != list(CATEGORY_KEYS):
        errors.append(f"registry keys drifted:\n  cpp={cpp_keys}\n  locked={list(CATEGORY_KEYS)}")

    if len(CATEGORY_KEYS) != 74:
        errors.append(f"CATEGORY_KEYS length {len(CATEGORY_KEYS)} != 74")
    if CATEGORY_KEYS[0] != "item":
        errors.append("id 0 must be item (Uncategorized)")
    if CATEGORY_KEYS[6:9] != ("heldX", "heldY", "heldZ"):
        errors.append("ids 6–8 must be heldX/Y/Z")
    if CATEGORY_KEYS[17] != "pokemonIconAlive" or CATEGORY_KEYS[24] != "pokemonIconAliveOriginal":
        errors.append("icon alive×8 must occupy ids 17–24")
    if CATEGORY_KEYS[25] != "pokemonIconFainted" or CATEGORY_KEYS[32] != "pokemonIconFaintedOriginal":
        errors.append("icon fainted×8 must occupy ids 25–32")
    if CATEGORY_KEYS[42] != "outfit" or CATEGORY_KEYS[43] != "npc":
        errors.append("outfits trainers/npc must be ids 42 and 43")
    if CATEGORY_KEYS[44] != "pokemon" or CATEGORY_KEYS[52] != "pokemonAddon":
        errors.append("pokemon sprites/addons base must be ids 44 and 52")
    if CATEGORY_KEYS[60:64] != ("pokemonFly", "pokemonSurf", "pokemonRide", "pokemonCombat"):
        errors.append("fly/surf/ride/combat must be ids 60–63")
    if CATEGORY_KEYS[66] != "missile" or CATEGORY_KEYS[67] != "missilePokeball":
        errors.append("missiles General + Poké Balls must be ids 66 and 67")
    if CATEGORY_KEYS[68:74] != ("pokemonLoots", "economy", "berries", "pokemonItems", "floorBorders", "structures"):
        errors.append("item leaves 68–73 drifted")

    groups = [path.split("/", 1)[0] for path in CATEGORY_UI_PATHS]
    if any(g not in UI_GROUPS for g in groups):
        errors.append(f"UI paths must start with {UI_GROUPS}, got {sorted(set(groups))}")
    if set(groups) != set(UI_GROUPS):
        errors.append(f"missing UI groups: {set(UI_GROUPS) - set(groups)}")
    if groups.count("Items") == DAT_SECTION_COUNT:
        errors.append("UI groups must not all be Items — folders are not sections")

    if category_key(0) != "item" or category_key(73) != "structures":
        errors.append("category_key lookup failed for item / structures")
    if is_known_dat_category(73) is False or is_known_dat_category(74) is True:
        errors.append("is_known_dat_category bounds failed")

    if f"ITEM_ATTR_DATCATEGORY = {ITEM_ATTR_DATCATEGORY}" not in items_py and "0x2E" not in items_py:
        errors.append("pokemyth_items.py must be aware of ITEM_ATTR_DATCATEGORY 0x2E")

    blob = empty_section_dat()
    if len(blob) != 4 + 2 * DAT_SECTION_COUNT:
        errors.append(f"empty {DAT_SECTION_COUNT}-section DAT size {len(blob)} != {4 + 2 * DAT_SECTION_COUNT}")
    signature, counts = parse_dat_header(blob)
    if signature != DAT_SIGNATURE:
        errors.append("fixture signature mismatch")
    if counts != [0] * DAT_SECTION_COUNT:
        errors.append(f"empty leaves must serialize as {DAT_SECTION_COUNT} zero U16 counts")

    if "datSignature != rme_wire::DatSignature" not in graphics:
        errors.append("graphics.cpp must accept 0x504D4A33 via rme_wire::DatSignature")

    if "categoryTree" not in palette and "CategoryNode" not in palette:
        errors.append("palette_brushlist.cpp must expose a CategoryNode leaf tree")

    # Synthetic OTB attrs: server 4242 + datCategory 13 (corpseAlolan) must not become 0.
    otb_attrs = struct.pack("<I", 0)
    otb_attrs += struct.pack("<BH", ITEM_ATTR_SERVERID, 2) + struct.pack("<H", 4242)
    otb_attrs += struct.pack("<BH", ITEM_ATTR_DATCATEGORY, 1) + struct.pack("<B", 13)
    server_id, dat_category = _read_otb_item_attrs(otb_attrs)
    if server_id != 4242 or dat_category != 13:
        errors.append(f"OTB datCategory 13 rematerialized: server={server_id} cat={dat_category}")
    if category_key(dat_category or -1) != "corpseAlolan":
        errors.append("OTB datCategory 13 must stay corpseAlolan")
    for leaf_id in range(DAT_SECTION_COUNT):
        if not is_known_dat_category(leaf_id):
            errors.append(f"leaf {leaf_id} should be a known DAT/OTB category")
        if category_key(leaf_id) != CATEGORY_KEYS[leaf_id]:
            errors.append(f"leaf {leaf_id} key mismatch")

    if errors:
        print("FAIL")
        for err in errors:
            print(" ", err)
        return 1

    print(f"OK: K-full — signature 0x{DAT_SIGNATURE:08X}, {DAT_SECTION_COUNT} leaf sections")
    for i, key in enumerate(CATEGORY_KEYS):
        print(f"  {i:2d}  {key}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
