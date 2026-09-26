#!/usr/bin/env python3
"""PokeMyth CategoryNode K-full — DAT/OTB wire ids (74 leaves).

Must match source/thing_category.h/.cpp (rme_wire::DatSignature + CategoryDefinition keys).
UI groups (Items / Outfits / Pokemon / Effects / Missiles) are folders only —
they are not DAT sections. Wire ids 0–73 are leaves.
"""

from __future__ import annotations

# 0x504D ('PM') | 0x4A (74 sections) | 0x33 (client 3.33)
DAT_SIGNATURE = 0x504D4A33
SPR_SIGNATURE = 0x504D5350
DAT_SECTION_COUNT = 74
ITEM_ATTR_DATCATEGORY = 0x2E

# Locked K-full leaf keys (ObjectBuilder docs/DAT_WIRE.md). Id 0 is item.
CATEGORY_KEYS: tuple[str, ...] = (
    "item",
    "pokeball",
    "evolveStone",
    "evolveStoneShiny",
    "megaStone",
    "potion",
    "heldX",
    "heldY",
    "heldZ",
    "container",
    "corpseBase",
    "corpseShiny",
    "corpseOriginal",
    "corpseAlolan",
    "corpseGalarian",
    "corpseHisuian",
    "corpsePaldean",
    "pokemonIconAlive",
    "pokemonIconAliveShiny",
    "pokemonIconAliveMega",
    "pokemonIconAliveAlolan",
    "pokemonIconAliveGalarian",
    "pokemonIconAliveHisuian",
    "pokemonIconAlivePaldean",
    "pokemonIconAliveOriginal",
    "pokemonIconFainted",
    "pokemonIconFaintedShiny",
    "pokemonIconFaintedMega",
    "pokemonIconFaintedAlolan",
    "pokemonIconFaintedGalarian",
    "pokemonIconFaintedHisuian",
    "pokemonIconFaintedPaldean",
    "pokemonIconFaintedOriginal",
    "natureVegetation",
    "natureWater",
    "natureTerrain",
    "floor",
    "wall",
    "door",
    "window",
    "decoration",
    "food",
    "outfit",
    "npc",
    "pokemon",
    "pokemonShiny",
    "pokemonMega",
    "pokemonAlolan",
    "pokemonGalarian",
    "pokemonHisuian",
    "pokemonPaldean",
    "pokemonOriginal",
    "pokemonAddon",
    "pokemonAddonShiny",
    "pokemonAddonMega",
    "pokemonAddonAlolan",
    "pokemonAddonGalarian",
    "pokemonAddonHisuian",
    "pokemonAddonPaldean",
    "pokemonAddonOriginal",
    "pokemonFly",
    "pokemonSurf",
    "pokemonRide",
    "pokemonCombat",
    "visualEffect",
    "effectPokeball",
    "missile",
    "missilePokeball",
    "pokemonLoots",
    "economy",
    "berries",
    "pokemonItems",
    "floorBorders",
    "structures",
)

# Folder path for the mapper tree. First segment is the UI group (not a section).
CATEGORY_UI_PATHS: tuple[str, ...] = (
    "Items/Uncategorized",
    "Items/Pokemon/Poke Balls",
    "Items/Pokemon/Evo Items/Evo Stones",
    "Items/Pokemon/Evo Items/Shiny Stones",
    "Items/Pokemon/Evo Items/Mega Stones",
    "Items/Pokemon/Potions",
    "Items/Pokemon/Held Items/HeldX",
    "Items/Pokemon/Held Items/HeldY",
    "Items/Pokemon/Held Items/HeldZ",
    "Items/Pokemon/Containers",
    "Items/Pokemon/Corpses/Base",
    "Items/Pokemon/Corpses/Shiny",
    "Items/Pokemon/Corpses/Original",
    "Items/Pokemon/Corpses/Alolan",
    "Items/Pokemon/Corpses/Galarian",
    "Items/Pokemon/Corpses/Hisuian",
    "Items/Pokemon/Corpses/Paldean",
    "Items/Pokemon/Icons/Alive/Base",
    "Items/Pokemon/Icons/Alive/Shiny",
    "Items/Pokemon/Icons/Alive/Mega",
    "Items/Pokemon/Icons/Alive/Alolan",
    "Items/Pokemon/Icons/Alive/Galarian",
    "Items/Pokemon/Icons/Alive/Hisuian",
    "Items/Pokemon/Icons/Alive/Paldean",
    "Items/Pokemon/Icons/Alive/Original",
    "Items/Pokemon/Icons/Fainted/Base",
    "Items/Pokemon/Icons/Fainted/Shiny",
    "Items/Pokemon/Icons/Fainted/Mega",
    "Items/Pokemon/Icons/Fainted/Alolan",
    "Items/Pokemon/Icons/Fainted/Galarian",
    "Items/Pokemon/Icons/Fainted/Hisuian",
    "Items/Pokemon/Icons/Fainted/Paldean",
    "Items/Pokemon/Icons/Fainted/Original",
    "Items/World/Nature/Vegetation",
    "Items/World/Nature/Water",
    "Items/World/Nature/Terrain",
    "Items/World/Architecture/Floors",
    "Items/World/Architecture/Walls",
    "Items/World/Architecture/Doors",
    "Items/World/Architecture/Windows",
    "Items/World/Decorations",
    "Items/World/Food",
    "Outfits/Trainers",
    "Outfits/NPCs",
    "Pokemon/Sprites/Base",
    "Pokemon/Sprites/Shiny",
    "Pokemon/Sprites/Mega",
    "Pokemon/Sprites/Alolan",
    "Pokemon/Sprites/Galarian",
    "Pokemon/Sprites/Hisuian",
    "Pokemon/Sprites/Paldean",
    "Pokemon/Sprites/Original",
    "Pokemon/Addons/Base",
    "Pokemon/Addons/Shiny",
    "Pokemon/Addons/Mega",
    "Pokemon/Addons/Alolan",
    "Pokemon/Addons/Galarian",
    "Pokemon/Addons/Hisuian",
    "Pokemon/Addons/Paldean",
    "Pokemon/Addons/Original",
    "Pokemon/Actions/Movement/Fly",
    "Pokemon/Actions/Movement/Surf",
    "Pokemon/Actions/Movement/Ride",
    "Pokemon/Actions/Combat",
    "Effects/Move Effects",
    "Effects/Poke Ball Effects",
    "Missiles/General",
    "Missiles/Poke Balls",
    "Items/Pokemon/Pokemon Loots",
    "Items/Pokemon/Economy",
    "Items/Pokemon/Berries",
    "Items/Pokemon/Pokemon Items",
    "Items/World/Floor Borders",
    "Items/World/Structures",
)

assert len(CATEGORY_KEYS) == DAT_SECTION_COUNT
assert len(CATEGORY_UI_PATHS) == DAT_SECTION_COUNT


def category_key(dat_category: int) -> str | None:
    if 0 <= dat_category < len(CATEGORY_KEYS):
        return CATEGORY_KEYS[dat_category]
    return None


def is_known_dat_category(dat_category: int) -> bool:
    return 0 <= dat_category < DAT_SECTION_COUNT
