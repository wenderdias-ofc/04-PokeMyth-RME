#!/usr/bin/env python3
"""PokeMyth CategoryNode K-full — DAT/OTB wire ids (68 leaves).

Must match source/thing_category.h (rme_wire::DatSignature + ThingCategory keys).
UI groups (Items / Outfits / Pokémon / Effects / Missiles) are folders only —
they are not DAT sections. Wire ids 0–67 are leaves.
"""

from __future__ import annotations

# 0x504D ('PM') | 0x44 (68 sections) | 0x33 (client 3.33)
DAT_SIGNATURE = 0x504D4433
SPR_SIGNATURE = 0x504D5350
DAT_SECTION_COUNT = 68
ITEM_ATTR_DATCATEGORY = 0x2E

# Locked K-full leaf keys (ObjectBuilder CategoryNode / DAT_WIRE). Id 0 is item.
CATEGORY_KEYS: tuple[str, ...] = (
    "item",  # 0 Uncategorized
    "heldX",
    "heldY",
    "heldZ",
    "corpseBase",
    "corpseShiny",
    "corpseOriginal",
    "corpseAlolan",
    "corpseGalarian",
    "corpseHisuian",
    "corpsePaldean",
    "corpseMega",
    "pokemonIconAlive",
    "pokemonIconAliveShiny",
    "pokemonIconAliveAlolan",
    "pokemonIconAliveGalarian",
    "pokemonIconAliveHisuian",
    "pokemonIconAlivePaldean",
    "pokemonIconAliveMega",
    "pokemonIconAliveRegional",
    "pokemonIconFainted",
    "pokemonIconFaintedShiny",
    "pokemonIconFaintedAlolan",
    "pokemonIconFaintedGalarian",
    "pokemonIconFaintedHisuian",
    "pokemonIconFaintedPaldean",
    "pokemonIconFaintedMega",
    "pokemonIconFaintedRegional",
    "natureVegetation",
    "natureWater",
    "natureTerrain",
    "natureRock",
    "natureTree",
    "natureFlower",
    "natureCave",
    "floor",
    "wall",
    "door",
    "window",
    "decoration",
    "container",
    "roof",
    "stairs",
    "fence",
    "food",
    "potion",
    "berry",
    "pokeball",
    "evolveStone",
    "evolveStoneShiny",
    "megaStone",
    "outfit",
    "outfitAddon",
    "npc",
    "pokemon",
    "pokemonAddon",
    "pokemonAbility",
    "pokemonFly",
    "pokemonSurf",
    "pokemonRide",
    "pokemonCombat",
    "visualEffect",
    "effectPokeball",
    "effectMove",
    "effectStatus",
    "missile",
    "missileMove",
    "missilePokeball",
)

# Folder path for the mapper tree. First segment is the UI group (not a section).
CATEGORY_UI_PATHS: tuple[str, ...] = (
    "Items/Uncategorized",
    "Items/Held/X",
    "Items/Held/Y",
    "Items/Held/Z",
    "Items/Corpses/Base",
    "Items/Corpses/Shiny",
    "Items/Corpses/Original",
    "Items/Corpses/Alolan",
    "Items/Corpses/Galarian",
    "Items/Corpses/Hisuian",
    "Items/Corpses/Paldean",
    "Items/Corpses/Mega",
    "Items/Icons/Alive/Original",
    "Items/Icons/Alive/Shiny",
    "Items/Icons/Alive/Alolan",
    "Items/Icons/Alive/Galarian",
    "Items/Icons/Alive/Hisuian",
    "Items/Icons/Alive/Paldean",
    "Items/Icons/Alive/Mega",
    "Items/Icons/Alive/Regional",
    "Items/Icons/Fainted/Original",
    "Items/Icons/Fainted/Shiny",
    "Items/Icons/Fainted/Alolan",
    "Items/Icons/Fainted/Galarian",
    "Items/Icons/Fainted/Hisuian",
    "Items/Icons/Fainted/Paldean",
    "Items/Icons/Fainted/Mega",
    "Items/Icons/Fainted/Regional",
    "Items/World/Nature/Vegetation",
    "Items/World/Nature/Water",
    "Items/World/Nature/Terrain",
    "Items/World/Nature/Rock",
    "Items/World/Nature/Tree",
    "Items/World/Nature/Flower",
    "Items/World/Nature/Cave",
    "Items/World/Architecture/Floor",
    "Items/World/Architecture/Wall",
    "Items/World/Architecture/Door",
    "Items/World/Architecture/Window",
    "Items/World/Architecture/Decoration",
    "Items/World/Architecture/Container",
    "Items/World/Architecture/Roof",
    "Items/World/Architecture/Stairs",
    "Items/World/Architecture/Fence",
    "Items/World/Food/Food",
    "Items/World/Food/Potion",
    "Items/World/Food/Berry",
    "Items/Poké Balls",
    "Items/Stones/Evolve",
    "Items/Stones/Evolve Shiny",
    "Items/Stones/Mega",
    "Outfits/Trainers",
    "Outfits/Trainers/Addon",
    "Outfits/NPC",
    "Pokémon/Sprites",
    "Pokémon/Addons",
    "Pokémon/Ability",
    "Pokémon/Fly",
    "Pokémon/Surf",
    "Pokémon/Ride",
    "Pokémon/Combat",
    "Effects/General",
    "Effects/Poké Balls",
    "Effects/Move",
    "Effects/Status",
    "Missiles/General",
    "Missiles/Move",
    "Missiles/Poké Balls",
)

assert len(CATEGORY_KEYS) == DAT_SECTION_COUNT
assert len(CATEGORY_UI_PATHS) == DAT_SECTION_COUNT
assert CATEGORY_KEYS[0] == "item"
assert CATEGORY_KEYS[1] == "heldX"
assert CATEGORY_KEYS[3] == "heldZ"
assert CATEGORY_KEYS[12] == "pokemonIconAlive"
assert CATEGORY_KEYS[20] == "pokemonIconFainted"
assert CATEGORY_KEYS[51] == "outfit"
assert CATEGORY_KEYS[53] == "npc"
assert CATEGORY_KEYS[54] == "pokemon"
assert CATEGORY_KEYS[57] == "pokemonFly"
assert CATEGORY_KEYS[60] == "pokemonCombat"
assert CATEGORY_KEYS[61] == "visualEffect"
assert CATEGORY_KEYS[65] == "missile"
assert CATEGORY_KEYS[67] == "missilePokeball"
assert CATEGORY_UI_PATHS[0].startswith("Items/")
assert CATEGORY_UI_PATHS[51].startswith("Outfits/")
assert CATEGORY_UI_PATHS[54].startswith("Pokémon/")
assert CATEGORY_UI_PATHS[61].startswith("Effects/")
assert CATEGORY_UI_PATHS[65].startswith("Missiles/")


def category_key(dat_category: int) -> str | None:
    if 0 <= dat_category < len(CATEGORY_KEYS):
        return CATEGORY_KEYS[dat_category]
    return None


def is_known_dat_category(dat_category: int) -> bool:
    return 0 <= dat_category < DAT_SECTION_COUNT
