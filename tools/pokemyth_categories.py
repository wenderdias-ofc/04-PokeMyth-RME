#!/usr/bin/env python3
"""PokeMyth CategoryNode hierarchy v1 — DAT/OTB wire ids.

Must match source/thing_category.h (rme_wire::DatSignature + ThingCategory keys).
"""

from __future__ import annotations

# 0x504D ('PM') | 0x25 (37 sections) | 0x33 (client 3.33)
DAT_SIGNATURE = 0x504D2533
DAT_SIGNATURE_V17 = 0x504D1333
DAT_SIGNATURE_LEGACY = 0x504D0333
SPR_SIGNATURE = 0x504D5350
DAT_SECTION_COUNT = 37
ITEM_ATTR_DATCATEGORY = 0x2E

# Locked wire keys. Ids 0–16 are frozen; 17–36 are empty DAT leaves.
# corpseMega is not a PokeMyth category.
CATEGORY_KEYS: tuple[str, ...] = (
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
    "corpseRegional",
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

assert len(CATEGORY_KEYS) == DAT_SECTION_COUNT
assert CATEGORY_KEYS[0] == "item"
assert CATEGORY_KEYS[16] == "megaStone"
assert CATEGORY_KEYS[17] == "corpseAlolan"
assert CATEGORY_KEYS[36] == "missilePokeball"
assert "corpseMega" not in CATEGORY_KEYS


def category_key(dat_category: int) -> str | None:
    if 0 <= dat_category < len(CATEGORY_KEYS):
        return CATEGORY_KEYS[dat_category]
    return None


def is_known_dat_category(dat_category: int) -> bool:
    return 0 <= dat_category < DAT_SECTION_COUNT
