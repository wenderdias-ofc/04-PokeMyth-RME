# CategoryNode K-full (PokeMyth DAT)

RME wire contract for native 3.33 DAT/OTB. Same leaf ids as ObjectBuilder CategoryNode K-full (`docs/DAT_WIRE.md` in PokeMyth-ObjectBuilder).

**UI groups are not DAT sections.** Items / Outfits / Pokemon / Effects / Missiles are folders. Only leaves occupy header slots 0–73.

Map OTBM files store **server item IDs only**. This hierarchy is DAT header + OTB `datCategory` metadata. Existing map items are not rematerialized or moved.

## Signature

Accepted signature is **`0x504D4A33` only**. Any other DAT magic is rejected. Convert a previous 68-section `0x504D4433` DAT in ObjectBuilder first.

| Constant (`rme_wire`) | Value | Meaning |
| --- | --- | --- |
| `DatSignature` | `0x504D4A33` | 74-section DAT (`'PM'` + `0x4A` = 74 + `0x33` client 3.33) |
| `SprSignature` | `0x504D5350` | SPR (`'PMSP'`) |
| `ItemAttrDatCategory` | `0x2E` | OTB attribute for the wire id below |

DAT header: `U32 signature` then **74** little-endian `U16` section maxima, in id order. Count `0` means an empty leaf (no body). RME loads populated leaves the same way as other packed sections.

## Wire ids (leaves only)

Id **0** is `item` (Uncategorized). Missing OTB `datCategory` stays here.

| Id | Key | UI path |
| ---: | --- | --- |
| 0 | `item` | Items/Uncategorized |
| 1 | `pokeball` | Items/Pokemon/Poke Balls |
| 2 | `evolveStone` | Items/Pokemon/Evo Items/Evo Stones |
| 3 | `evolveStoneShiny` | Items/Pokemon/Evo Items/Shiny Stones |
| 4 | `megaStone` | Items/Pokemon/Evo Items/Mega Stones |
| 5 | `potion` | Items/Pokemon/Potions |
| 6 | `heldX` | Items/Pokemon/Held Items/HeldX |
| 7 | `heldY` | Items/Pokemon/Held Items/HeldY |
| 8 | `heldZ` | Items/Pokemon/Held Items/HeldZ |
| 9 | `container` | Items/Pokemon/Containers |
| 10 | `corpseBase` | Items/Pokemon/Corpses/Base |
| 11 | `corpseShiny` | Items/Pokemon/Corpses/Shiny |
| 12 | `corpseOriginal` | Items/Pokemon/Corpses/Original |
| 13 | `corpseAlolan` | Items/Pokemon/Corpses/Alolan |
| 14 | `corpseGalarian` | Items/Pokemon/Corpses/Galarian |
| 15 | `corpseHisuian` | Items/Pokemon/Corpses/Hisuian |
| 16 | `corpsePaldean` | Items/Pokemon/Corpses/Paldean |
| 17 | `pokemonIconAlive` | Items/Pokemon/Icons/Alive/Base |
| 18 | `pokemonIconAliveShiny` | Items/Pokemon/Icons/Alive/Shiny |
| 19 | `pokemonIconAliveMega` | Items/Pokemon/Icons/Alive/Mega |
| 20 | `pokemonIconAliveAlolan` | Items/Pokemon/Icons/Alive/Alolan |
| 21 | `pokemonIconAliveGalarian` | Items/Pokemon/Icons/Alive/Galarian |
| 22 | `pokemonIconAliveHisuian` | Items/Pokemon/Icons/Alive/Hisuian |
| 23 | `pokemonIconAlivePaldean` | Items/Pokemon/Icons/Alive/Paldean |
| 24 | `pokemonIconAliveOriginal` | Items/Pokemon/Icons/Alive/Original |
| 25 | `pokemonIconFainted` | Items/Pokemon/Icons/Fainted/Base |
| 26 | `pokemonIconFaintedShiny` | Items/Pokemon/Icons/Fainted/Shiny |
| 27 | `pokemonIconFaintedMega` | Items/Pokemon/Icons/Fainted/Mega |
| 28 | `pokemonIconFaintedAlolan` | Items/Pokemon/Icons/Fainted/Alolan |
| 29 | `pokemonIconFaintedGalarian` | Items/Pokemon/Icons/Fainted/Galarian |
| 30 | `pokemonIconFaintedHisuian` | Items/Pokemon/Icons/Fainted/Hisuian |
| 31 | `pokemonIconFaintedPaldean` | Items/Pokemon/Icons/Fainted/Paldean |
| 32 | `pokemonIconFaintedOriginal` | Items/Pokemon/Icons/Fainted/Original |
| 33 | `natureVegetation` | Items/World/Nature/Vegetation |
| 34 | `natureWater` | Items/World/Nature/Water |
| 35 | `natureTerrain` | Items/World/Nature/Terrain |
| 36 | `floor` | Items/World/Architecture/Floors |
| 37 | `wall` | Items/World/Architecture/Walls |
| 38 | `door` | Items/World/Architecture/Doors |
| 39 | `window` | Items/World/Architecture/Windows |
| 40 | `decoration` | Items/World/Decorations |
| 41 | `food` | Items/World/Food |
| 42 | `outfit` | Outfits/Trainers |
| 43 | `npc` | Outfits/NPCs |
| 44 | `pokemon` | Pokemon/Sprites/Base |
| 45 | `pokemonShiny` | Pokemon/Sprites/Shiny |
| 46 | `pokemonMega` | Pokemon/Sprites/Mega |
| 47 | `pokemonAlolan` | Pokemon/Sprites/Alolan |
| 48 | `pokemonGalarian` | Pokemon/Sprites/Galarian |
| 49 | `pokemonHisuian` | Pokemon/Sprites/Hisuian |
| 50 | `pokemonPaldean` | Pokemon/Sprites/Paldean |
| 51 | `pokemonOriginal` | Pokemon/Sprites/Original |
| 52 | `pokemonAddon` | Pokemon/Addons/Base |
| 53 | `pokemonAddonShiny` | Pokemon/Addons/Shiny |
| 54 | `pokemonAddonMega` | Pokemon/Addons/Mega |
| 55 | `pokemonAddonAlolan` | Pokemon/Addons/Alolan |
| 56 | `pokemonAddonGalarian` | Pokemon/Addons/Galarian |
| 57 | `pokemonAddonHisuian` | Pokemon/Addons/Hisuian |
| 58 | `pokemonAddonPaldean` | Pokemon/Addons/Paldean |
| 59 | `pokemonAddonOriginal` | Pokemon/Addons/Original |
| 60 | `pokemonFly` | Pokemon/Actions/Movement/Fly |
| 61 | `pokemonSurf` | Pokemon/Actions/Movement/Surf |
| 62 | `pokemonRide` | Pokemon/Actions/Movement/Ride |
| 63 | `pokemonCombat` | Pokemon/Actions/Combat |
| 64 | `visualEffect` | Effects/Move Effects |
| 65 | `effectPokeball` | Effects/Poke Ball Effects |
| 66 | `missile` | Missiles/General |
| 67 | `missilePokeball` | Missiles/Poke Balls |
| 68 | `pokemonLoots` | Items/Pokemon/Pokemon Loots |
| 69 | `economy` | Items/Pokemon/Economy |
| 70 | `berries` | Items/Pokemon/Berries |
| 71 | `pokemonItems` | Items/Pokemon/Pokemon Items |
| 72 | `floorBorders` | Items/World/Floor Borders |
| 73 | `structures` | Items/World/Structures |

`ThingCategory::Last` / `Invalid` = 74 (not a DAT section).

Unknown `datCategory` values **> 73** warn and default to `item` (0). Ids **1–73** are first-class: load/save does not remap them onto Item.

## Map / OTB notes

- **OTBM maps** do not store DAT category ids. They store **server item ids**. Opening an old map does not rewrite tiles.
- **items.otb** may store `ITEM_ATTR_DATCATEGORY` (`0x2E`). Leaves 68–73 were appended, so ids 0–67 from a 68-section catalog keep their meaning. RME does **not** invent empty OTB rows for unused leaves.

## Materials

Python generators filter by **server item ID**, not DAT section. New empty leaves do not rewrite tilesets or move mapped items. C++ `populateItemFamilyTilesets()` only adds OTB items that already carry an item-family `datCategory`. The RAW/Item palette tree lists the same CategoryNode folders so mappers pick a leaf.
