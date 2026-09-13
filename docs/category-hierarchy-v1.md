# CategoryNode hierarchy v1 (PokeMyth DAT)

RME wire contract for native 3.33 DAT/OTB. Same ids as Server / OTClient / ObjectBuilder.

Map OTBM files store **server item IDs only**. This hierarchy is DAT header + OTB `datCategory` metadata. Existing map items are not rematerialized or moved.

There are no mega corpses in PokeMyth (`corpseMega` is not a wire id).

## Signature

| Constant (`rme_wire`) | Value | Meaning |
| --- | --- | --- |
| `DatSignature` | `0x504D2533` | Current 37-section DAT (`'PM'` + `0x25` = 37 + `0x33` client 3.33) |
| `DatSignatureV17` | `0x504D1333` | Previous 17-section DAT — **rejected** |
| `DatSignatureLegacy` | `0x504D0333` | Old 8-section DAT — **rejected** |
| `SprSignature` | `0x504D5350` | SPR (`'PMSP'`) — unchanged |
| `ItemAttrDatCategory` | `0x2E` | OTB attribute for the wire id below |

DAT header: `U32 signature` then **37** little-endian `U16` section maxima, in id order. Count `0` means an empty leaf (no body). RME loads populated 17–36 sections the same way as other packed leaves.

## Wire ids

Keep **0–16** stable. Append empty leaves **17–36**.

| Id | Key | Notes |
| ---: | --- | --- |
| 0 | `item` | Unpacked clientId; missing OTB `datCategory` stays here |
| 1 | `outfit` | |
| 2 | `npc` | |
| 3 | `pokemon` | |
| 4 | `pokemonAddon` | |
| 5 | `pokemonAbility` | |
| 6 | `visualEffect` | |
| 7 | `missile` | |
| 8 | `corpseBase` | |
| 9 | `corpseShiny` | |
| 10 | `corpseRegional` | |
| 11 | `corpsePokeMyth` | |
| 12 | `pokeball` | |
| 13 | `pokemonIconAlive` | |
| 14 | `pokemonIconFainted` | |
| 15 | `evolveStone` | |
| 16 | `megaStone` | |
| 17 | `corpseAlolan` | empty leaf |
| 18 | `corpseGalarian` | empty leaf |
| 19 | `corpseHisuian` | empty leaf |
| 20 | `corpsePaldean` | empty leaf |
| 21 | `evolveStoneShiny` | empty leaf |
| 22 | `natureVegetation` | empty leaf |
| 23 | `natureWater` | empty leaf |
| 24 | `natureTerrain` | empty leaf |
| 25 | `floor` | empty leaf |
| 26 | `wall` | empty leaf |
| 27 | `door` | empty leaf |
| 28 | `window` | empty leaf |
| 29 | `decoration` | empty leaf |
| 30 | `container` | empty leaf |
| 31 | `food` | empty leaf |
| 32 | `potion` | empty leaf |
| 33 | `held` | empty leaf |
| 34 | `effectPokeball` | empty leaf |
| 35 | `missileMove` | empty leaf |
| 36 | `missilePokeball` | empty leaf |

`ThingCategory::Last` / `Invalid` = 37 (not a DAT section).

Unknown `datCategory` values **> 36** still warn and default to `item` (0). Ids **17–36** are first-class: load/save does not remap them onto Item.

## Materials

Python generators (`tools/generate_pokemyth_materials.py`, `tools/generate_pokemyth_tilesets.py`) filter by **server item ID**, not DAT section. New empty leaves do not rewrite tilesets or move mapped items. C++ `populateItemFamilyTilesets()` only adds OTB items that already carry an item-family `datCategory`.
