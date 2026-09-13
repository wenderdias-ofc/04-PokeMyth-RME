#!/usr/bin/env python3
"""Assert C++ CategoryNode hierarchy v1.1 matches the locked wire contract."""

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
    DAT_SECTION_COUNT,
    DAT_SIGNATURE,
    DAT_SIGNATURE_LEGACY,
    DAT_SIGNATURE_V17,
    DAT_SIGNATURE_V37,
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


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def parse_cpp_signature(header: str) -> int:
    match = re.search(r"\bDatSignature\s*=\s*(0x[0-9A-Fa-f]+)u", header)
    if not match:
        raise SystemExit("missing rme_wire::DatSignature")
    return int(match.group(1), 16)


def parse_cpp_keys(registry: str) -> list[str]:
    keys = re.findall(r'CategoryPaletteType::\w+,\s*"([A-Za-z][A-Za-z0-9]*)"\}', registry)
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
        raise ValueError("DAT too small for 36-section header")
    signature = struct.unpack_from("<I", blob, 0)[0]
    counts = list(struct.unpack_from("<" + "H" * DAT_SECTION_COUNT, blob, 4))
    return signature, counts


def main() -> int:
    errors: list[str] = []
    header = _read(HEADER)
    registry = _read(REGISTRY)
    items_py = _read(ITEMS_PY)
    graphics = _read(GRAPHICS)

    cpp_sig = parse_cpp_signature(header)
    if cpp_sig != DAT_SIGNATURE:
        errors.append(f"C++ DatSignature 0x{cpp_sig:08X} != 0x{DAT_SIGNATURE:08X}")
    if "0x504D2433" not in header:
        errors.append("thing_category.h must name 0x504D2433")
    if re.search(r"\bDatSignature\s*=\s*0x504D2533", header):
        errors.append("DatSignature must be 0x504D2433 only, not 0x504D2533")
    if "0x504D2633" in header:
        errors.append("thing_category.h must not keep replaced 38-section 0x504D2633")
    if "corpseMega" in header or "corpseMega" in registry or "CorpseMega" in header:
        errors.append("corpseMega must not be a wire id")
    if "corpseRegional" in header or "corpseRegional" in registry or "CorpseRegional" in header:
        errors.append("corpseRegional must not be a wire id")
    if "DatSignatureV37" not in header or "0x504D2533" not in header:
        errors.append("thing_category.h must keep rejected 37-section DatSignatureV37")
    if "DatSignatureV17" not in header or "0x504D1333" not in header:
        errors.append("thing_category.h must keep rejected 17-section DatSignatureV17")
    if hex(DAT_SIGNATURE_LEGACY)[2:].upper() not in header.upper() and "0x504D0333" not in header:
        errors.append("thing_category.h must keep rejected 8-section DatSignatureLegacy")

    last = parse_cpp_enum_last(header)
    if last != DAT_SECTION_COUNT:
        errors.append(f"ThingCategory::Last {last} != {DAT_SECTION_COUNT}")

    cpp_keys = parse_cpp_keys(registry)
    if cpp_keys != list(CATEGORY_KEYS):
        errors.append(f"registry keys drifted:\n  cpp={cpp_keys}\n  locked={list(CATEGORY_KEYS)}")

    frozen = CATEGORY_KEYS[:10]
    expected_frozen = (
        "item",
        "outfit",
        "npc",
        "pokemon",
        "pokemonAddon",
        "pokemonAbility",
        "visualEffect",
        "missile",
        "corpseBase",
        "corpseShiny",
    )
    if frozen != expected_frozen:
        errors.append("ids 0–9 are not stable")

    rest = CATEGORY_KEYS[10:]
    expected_rest = (
        "corpsePokeMyth",
        "pokeball",
        "pokemonIconAlive",
        "pokemonIconFainted",
        "evolveStone",
        "megaStone",
        "corpseAlolan",
        "corpseGalarian",
        "corpseHisuian",
        "corpsePaldean",
        "evolveStoneShiny",
        "natureVegetation",
        "natureWater",
        "natureTerrain",
        "floor",
        "wall",
        "door",
        "window",
        "decoration",
        "container",
        "food",
        "potion",
        "held",
        "effectPokeball",
        "missileMove",
        "missilePokeball",
    )
    if rest != expected_rest:
        errors.append(f"ids 10–35 keys drifted: {rest}")

    if category_key(0) != "item" or category_key(10) != "corpsePokeMyth":
        errors.append("category_key lookup failed for item / corpsePokeMyth")
    if category_key(35) != "missilePokeball":
        errors.append("category_key lookup failed for missilePokeball")
    if is_known_dat_category(16) is False or is_known_dat_category(36) is True:
        errors.append("is_known_dat_category bounds failed")

    if f"ITEM_ATTR_DATCATEGORY = {ITEM_ATTR_DATCATEGORY}" not in items_py and "0x2E" not in items_py:
        errors.append("pokemyth_items.py must be aware of ITEM_ATTR_DATCATEGORY 0x2E")

    blob = empty_section_dat()
    if len(blob) != 4 + 2 * DAT_SECTION_COUNT:
        errors.append(f"empty 36-section DAT size {len(blob)} != {4 + 2 * DAT_SECTION_COUNT}")
    signature, counts = parse_dat_header(blob)
    if signature != DAT_SIGNATURE:
        errors.append("fixture signature mismatch")
    if counts != [0] * DAT_SECTION_COUNT:
        errors.append("empty leaves must serialize as 36 zero U16 counts")
    if signature in (DAT_SIGNATURE_V37, DAT_SIGNATURE_V17, DAT_SIGNATURE_LEGACY):
        errors.append("fixture used a rejected signature")

    for name, value in (
        ("DatSignatureV37", DAT_SIGNATURE_V37),
        ("DatSignatureV17", DAT_SIGNATURE_V17),
        ("DatSignatureLegacy", DAT_SIGNATURE_LEGACY),
    ):
        if name not in graphics:
            errors.append(f"graphics.cpp must reject {name} explicitly")
        if f"0x{value:08X}" not in graphics.upper() and name not in graphics:
            errors.append(f"graphics.cpp must name rejected signature {name}")

    # Synthetic OTB attrs: server 4242 + datCategory 16 (corpseAlolan) must not become 0.
    otb_attrs = struct.pack("<I", 0)
    otb_attrs += struct.pack("<BH", ITEM_ATTR_SERVERID, 2) + struct.pack("<H", 4242)
    otb_attrs += struct.pack("<BH", ITEM_ATTR_DATCATEGORY, 1) + struct.pack("<B", 16)
    server_id, dat_category = _read_otb_item_attrs(otb_attrs)
    if server_id != 4242 or dat_category != 16:
        errors.append(f"OTB datCategory 16 rematerialized: server={server_id} cat={dat_category}")
    if category_key(dat_category or -1) != "corpseAlolan":
        errors.append("OTB datCategory 16 must stay corpseAlolan")
    for leaf_id in range(16, 36):
        if not is_known_dat_category(leaf_id):
            errors.append(f"leaf {leaf_id} should be a known DAT/OTB category")
        if category_key(leaf_id) != CATEGORY_KEYS[leaf_id]:
            errors.append(f"leaf {leaf_id} key mismatch")

    if errors:
        print("FAIL")
        for err in errors:
            print(" ", err)
        return 1

    print(f"OK: hierarchy v1.1 — signature 0x{DAT_SIGNATURE:08X}, {DAT_SECTION_COUNT} sections")
    for i, key in enumerate(CATEGORY_KEYS):
        print(f"  {i:2d}  {key}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
