# CategoryNode hierarchy v1 (PokeMyth DAT)

RME wire contract for native 3.33 DAT/OTB. Same ids as Server / OTClient / ObjectBuilder.

Map OTBM files store **server item IDs only**. This hierarchy is DAT header + OTB `datCategory` metadata. Existing map items are not rematerialized or moved.

## Signature

| Constant (`rme_wire`) | Value | Meaning |
| --- | --- | --- |
| `DatSignature` | `0x504D2633` | Current 38-section DAT (`'PM'` + `0x26` = 38 + `0x33` client 3.33) |
| `DatSignatureV17` | `0x504D1333` | Previous 17-section DAT — **rejected** |
| `DatSignatureLegacy` | `0x504D0333` | Old 8-section DAT — **rejected** |
| `SprSignature` | `0x504D5350` | SPR (`'PMSP'`) — unchanged |
| `ItemAttrDatCategory` | `0x2E` | OTB attribute for the wire id below |

DAT header: `U32 signature` then **38** little-endian `U16` section maxima, in id order. Count `0` means an empty leaf (no body). RME loads populated 17–37 sections the same way as other packed leaves.

## Wire ids

Keep **0–16** stable. Append empty leaves **17–37**.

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
| 17 | `corpseMega` | empty leaf |
| 18 | `corpseAlolan` | empty leaf |
| 19 | `corpseGalarian` | empty leaf |
| 20 | `corpseHisuian` | empty leaf |
| 21 | `corpsePaldean` | empty leaf |
| 22 | `evolveStoneShiny` | empty leaf |
| 23 | `natureVegetation` | empty leaf |
| 24 | `natureWater` | empty leaf |
| 25 | `natureTerrain` | empty leaf |
| 26 | `floor` | empty leaf |
| 27 | `wall` | empty leaf |
| 28 | `door` | empty leaf |
| 29 | `window` | empty leaf |
| 30 | `decoration` | empty leaf |
| 31 | `container` | empty leaf |
| 32 | `food` | empty leaf |
| 33 | `potion` | empty leaf |
| 34 | `held` | empty leaf |
| 35 | `effectPokeball` | empty leaf |
| 36 | `missileMove` | empty leaf |
| 37 | `missilePokeball` | empty leaf |

`ThingCategory::Last` / `Invalid` = 38 (not a DAT section).

Unknown `datCategory` values **> 37** still warn and default to `item` (0). Ids **17–37** are first-class: load/save does not remap them onto Item.

## Materials

Python generators (`tools/generate_pokemyth_materials.py`, `tools/generate_pokemyth_tilesets.py`) filter by **server item ID**, not DAT section. New empty leaves do not rewrite tilesets or move mapped items. C++ `populateItemFamilyTilesets()` only adds OTB items that already carry an item-family `datCategory`.
