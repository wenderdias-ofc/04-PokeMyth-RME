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

import pokemyth_categories as categories_mod  # noqa: E402
from pokemyth_categories import (  # noqa: E402
    CATEGORY_KEYS,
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
CATEGORIES_PY = SCRIPT_DIR / "pokemyth_categories.py"
GRAPHICS = RME_ROOT / "source" / "graphics.cpp"
HIERARCHY_DOC = RME_ROOT / "docs" / "category-hierarchy-v1.md"
TOOLS_README = SCRIPT_DIR / "README.md"

# Catalogued-but-rejected leftovers. Native loader knows 0x504D2433 only.
OBSOLETE_SIG_NAMES = (
    "DatSignatureV37",
    "DatSignatureV17",
    "DatSignatureLegacy",
    "DAT_SIGNATURE_V37",
    "DAT_SIGNATURE_V17",
    "DAT_SIGNATURE_LEGACY",
)
OBSOLETE_SIG_HEXES = (
    "0x504D2533",
    "0x504D1333",
    "0x504D0333",
    "0x504D2633",
)
# Unprefixed 8-digit forms so 0x504D2533u still matches.
OBSOLETE_SIG_DIGITS = ("504D2533", "504D1333", "504D0333", "504D2633")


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
    if DAT_SIGNATURE != 0x504D2433:
        errors.append(f"Python DAT_SIGNATURE 0x{DAT_SIGNATURE:08X} != 0x504D2433")
    if cpp_sig != DAT_SIGNATURE:
        errors.append(f"C++ DatSignature 0x{cpp_sig:08X} != 0x{DAT_SIGNATURE:08X}")
    if "0x504D2433" not in header:
        errors.append("thing_category.h must name 0x504D2433")
    if re.search(r"\bDatSignature\s*=\s*0x504D2533", header):
        errors.append("DatSignature must be 0x504D2433 only, not 0x504D2533")
    if "corpseMega" in header or "corpseMega" in registry or "CorpseMega" in header:
        errors.append("corpseMega must not be a wire id")
    if "corpseRegional" in header or "corpseRegional" in registry or "CorpseRegional" in header:
        errors.append("corpseRegional must not be a wire id")
    if "corpsePokeMyth" in header or "CorpsePokeMyth" in header or "corpsePokeMyth" in registry:
        errors.append("id 10 key is corpseOriginal; corpsePokeMyth must be gone")
    if "CorpseOriginal" not in header:
        errors.append("thing_category.h must name ThingCategory::CorpseOriginal")

    categories_py = _read(CATEGORIES_PY)
    docs = _read(HIERARCHY_DOC)
    tools_readme = _read(TOOLS_README)
    contract_files = (header, graphics, categories_py, docs, tools_readme, registry)
    for name in OBSOLETE_SIG_NAMES:
        if name in header or name in graphics or name in categories_py:
            errors.append(f"obsolete signature helper {name} must be removed")
        if hasattr(categories_mod, name):
            errors.append(f"pokemyth_categories must not export {name}")
        if name in docs or name in tools_readme:
            errors.append(f"docs must not catalogue obsolete helper {name}")
    for hex_sig, digits in zip(OBSOLETE_SIG_HEXES, OBSOLETE_SIG_DIGITS):
        needle = hex_sig.lower()
        digits_l = digits.lower()
        if any(needle in blob.lower() or digits_l in blob.lower() for blob in contract_files):
            errors.append(f"obsolete DAT magic {hex_sig} must not be catalogued as readable")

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
        "corpseOriginal",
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

    if category_key(0) != "item" or category_key(10) != "corpseOriginal":
        errors.append("category_key lookup failed for item / corpseOriginal")
    if category_key(35) != "missilePokeball":
        errors.append("category_key lookup failed for missilePokeball")
    if is_known_dat_category(16) is False or is_known_dat_category(36) is True:
        errors.append("is_known_dat_category bounds failed")
    if "corpsePokeMyth" in CATEGORY_KEYS:
        errors.append("CATEGORY_KEYS must use corpseOriginal at id 10")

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

    if "datSignature != rme_wire::DatSignature" not in graphics:
        errors.append("graphics.cpp must reject non-0x504D2433 with a single DatSignature check")
    if graphics.lower().count("if (datsignature") != 1:
        errors.append("graphics.cpp must keep one DAT signature check, not per-format branches")
    if "isRejectedDatSignature" in header or "RejectedDatSignatures" in header:
        errors.append("named reject-list leftovers must not catalogue old DAT magics")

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
