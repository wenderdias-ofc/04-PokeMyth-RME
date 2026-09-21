# CategoryNode K-full (PokeMyth DAT)

RME wire contract for native 3.33 DAT/OTB. Same leaf ids as ObjectBuilder CategoryNode K-full ([PR #14](https://github.com/wenderdias-ofc/PokeMyth-ObjectBuilder/pull/14) / `docs/DAT_WIRE.md`).

**UI groups are not DAT sections.** Items / Outfits / Pokémon / Effects / Missiles are folders. Only leaves occupy header slots 0–67.

Map OTBM files store **server item IDs only**. This hierarchy is DAT header + OTB `datCategory` metadata. Existing map items are not rematerialized or moved.

## Signature

Accepted signature is **`0x504D4433` only**. Any other DAT magic is rejected (including v1.1 `0x504D2433` 36-section and classic 65-section `4133`).

| Constant (`rme_wire`) | Value | Meaning |
| --- | --- | --- |
| `DatSignature` | `0x504D4433` | 68-section DAT (`'PM'` + `0x44` = 68 + `0x33` client 3.33) |
| `SprSignature` | `0x504D5350` | SPR (`'PMSP'`) |
| `ItemAttrDatCategory` | `0x2E` | OTB attribute for the wire id below |

DAT header: `U32 signature` then **68** little-endian `U16` section maxima, in id order. Count `0` means an empty leaf (no body). RME loads populated leaves the same way as other packed sections.

## Wire ids (leaves only)

Id **0** is `item` (Uncategorized). Missing OTB `datCategory` stays here.

| Id | Key | UI path |
| ---: | --- | --- |
| 0 | `item` | Items/Uncategorized |
| 1 | `heldX` | Items/Held/X |
| 2 | `heldY` | Items/Held/Y |
| 3 | `heldZ` | Items/Held/Z |
| 4 | `corpseBase` | Items/Corpses/Base |
| 5 | `corpseShiny` | Items/Corpses/Shiny |
| 6 | `corpseOriginal` | Items/Corpses/Original |
| 7 | `corpseAlolan` | Items/Corpses/Alolan |
| 8 | `corpseGalarian` | Items/Corpses/Galarian |
| 9 | `corpseHisuian` | Items/Corpses/Hisuian |
| 10 | `corpsePaldean` | Items/Corpses/Paldean |
| 11 | `corpseMega` | Items/Corpses/Mega |
| 12–19 | `pokemonIconAlive…` ×8 | Items/Icons/Alive/* |
| 20–27 | `pokemonIconFainted…` ×8 | Items/Icons/Fainted/* |
| 28–34 | nature* | Items/World/Nature/* |
| 35–43 | floor…fence | Items/World/Architecture/* |
| 44–46 | food / potion / berry | Items/World/Food/* |
| 47 | `pokeball` | Items/Poké Balls |
| 48–50 | evolve / shiny / mega stones | Items/Stones/* |
| 51 | `outfit` | Outfits/Trainers |
| 52 | `outfitAddon` | Outfits/Trainers/Addon |
| 53 | `npc` | Outfits/NPC |
| 54 | `pokemon` | Pokémon/Sprites |
| 55 | `pokemonAddon` | Pokémon/Addons |
| 56 | `pokemonAbility` | Pokémon/Ability |
| 57 | `pokemonFly` | Pokémon/Fly |
| 58 | `pokemonSurf` | Pokémon/Surf |
| 59 | `pokemonRide` | Pokémon/Ride |
| 60 | `pokemonCombat` | Pokémon/Combat |
| 61 | `visualEffect` | Effects/General |
| 62 | `effectPokeball` | Effects/Poké Balls |
| 63 | `effectMove` | Effects/Move |
| 64 | `effectStatus` | Effects/Status |
| 65 | `missile` | Missiles/General |
| 66 | `missileMove` | Missiles/Move |
| 67 | `missilePokeball` | Missiles/Poké Balls |

`ThingCategory::Last` / `Invalid` = 68 (not a DAT section).

Unknown `datCategory` values **> 67** still warn and default to `item` (0). Ids **1–67** are first-class: load/save does not remap them onto Item.

## Map / OTB migrate notes

- **OTBM maps** do not store DAT category ids. They store **server item ids**. Opening an old map after this wire change does not rewrite tiles.
- **items.otb** may store `ITEM_ATTR_DATCATEGORY` (`0x2E`). K-full **renumbers** leaves versus hierarchy v1.1 (36-section). Numeric ids 1–35 from v1.1 are **not** the same leaves (except missing attr → `item` 0). Rebuild `items.otb` from ObjectBuilder against the K-full DAT. RME does **not** invent empty OTB rows for unused leaves.
- Lua `datCategory = "held"` still resolves to `heldX` by name alias. Prefer `heldX` / `heldY` / `heldZ` in new catalogs.
- DAT `0x504D2433` (36-section) is rejected. Use ObjectBuilder K-full output (`0x504D4433`).

## Materials

Python generators filter by **server item ID**, not DAT section. New empty leaves do not rewrite tilesets or move mapped items. C++ `populateItemFamilyTilesets()` only adds OTB items that already carry an item-family `datCategory`. The RAW/Item palette tree lists the same CategoryNode folders so mappers pick a leaf.
