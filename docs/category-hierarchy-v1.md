# CategoryNode hierarchy v1.1 (PokeMyth DAT)

RME wire contract for native 3.33 DAT/OTB. Same ids as Server / OTClient / ObjectBuilder.

Map OTBM files store **server item IDs only**. This hierarchy is DAT header + OTB `datCategory` metadata. Existing map items are not rematerialized or moved.

There is no `corpseRegional` wire id. There are no mega corpses in PokeMyth (`corpseMega` is not a wire id).

## Signature

Accepted signature is **`0x504D2433` only**.

| Constant (`rme_wire`) | Value | Meaning |
| --- | --- | --- |
| `DatSignature` | `0x504D2433` | Current 36-section DAT (`'PM'` + `0x24` = 36 + `0x33` client 3.33) |
| `DatSignatureV37` | `0x504D2533` | Previous 37-section DAT — **rejected** |
| `DatSignatureV17` | `0x504D1333` | Previous 17-section DAT — **rejected** |
| `DatSignatureLegacy` | `0x504D0333` | Old 8-section DAT — **rejected** |
| `SprSignature` | `0x504D5350` | SPR (`'PMSP'`) — unchanged |
| `ItemAttrDatCategory` | `0x2E` | OTB attribute for the wire id below |

DAT header: `U32 signature` then **36** little-endian `U16` section maxima, in id order. Count `0` means an empty leaf (no body). RME loads populated 16–35 sections the same way as other packed leaves.

## Wire ids

Keep **0–9** stable. Id **10** is `corpsePokeMyth`. Empty leaves are **16–35**.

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
| 10 | `corpsePokeMyth` | |
| 11 | `pokeball` | |
| 12 | `pokemonIconAlive` | |
| 13 | `pokemonIconFainted` | |
| 14 | `evolveStone` | |
| 15 | `megaStone` | |
| 16 | `corpseAlolan` | empty leaf |
| 17 | `corpseGalarian` | empty leaf |
| 18 | `corpseHisuian` | empty leaf |
| 19 | `corpsePaldean` | empty leaf |
| 20 | `evolveStoneShiny` | empty leaf |
| 21 | `natureVegetation` | empty leaf |
| 22 | `natureWater` | empty leaf |
| 23 | `natureTerrain` | empty leaf |
| 24 | `floor` | empty leaf |
| 25 | `wall` | empty leaf |
| 26 | `door` | empty leaf |
| 27 | `window` | empty leaf |
| 28 | `decoration` | empty leaf |
| 29 | `container` | empty leaf |
| 30 | `food` | empty leaf |
| 31 | `potion` | empty leaf |
| 32 | `held` | empty leaf |
| 33 | `effectPokeball` | empty leaf |
| 34 | `missileMove` | empty leaf |
| 35 | `missilePokeball` | empty leaf |

`ThingCategory::Last` / `Invalid` = 36 (not a DAT section).

Unknown `datCategory` values **> 35** still warn and default to `item` (0). Ids **16–35** are first-class: load/save does not remap them onto Item.

## Materials

Python generators (`tools/generate_pokemyth_materials.py`, `tools/generate_pokemyth_tilesets.py`) filter by **server item ID**, not DAT section. New empty leaves do not rewrite tilesets or move mapped items. C++ `populateItemFamilyTilesets()` only adds OTB items that already carry an item-family `datCategory`.
