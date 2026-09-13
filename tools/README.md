# PokeMyth RME material generators

Stock Remere materials (`borders.xml`, `brushs/*.xml`) still use classic Tibia
server IDs. PokeMyth `items.lua` / `items.otb` only define a subset, and
ground-ness is an OTB group (`ITEM_GROUP_GROUND`). Loading the stock files as-is
prints hundreds of:

- `Invalid item ID N for border X`
- `There is no itemtype with id N`
- `Item N is not ground item`
- `Errors while loading brush "..."`

Tileset palettes were already generated from `items.lua`. Borders and brushes
are produced by the materials generator below.

## Canonical sources

- Server items: [PokeMyth-Server `data/items/items.lua`](https://github.com/wenderdias-ofc/PokeMyth-Server)
- Ground / existence: the same tree’s `data/items/items.otb` (optional but preferred)
- Immutable Tibia input kept in this repo: `tools/stock_materials/`

## Regenerate after `items.lua` changes

From the RME repo root (both `data/materials` and `bin/data/materials` are written):

```bash
python tools/generate_pokemyth_materials.py \
  --items-lua /path/to/PokeMyth-Server/data/items/items.lua \
  --items-otb /path/to/PokeMyth-Server/data/items/items.otb
```

`items.otb` is optional. When present it is the authority for “does this ID
exist” and “is this a ground tile”. When omitted, named `items.lua` IDs are the
allowlist; the editor still skips leftover wrong-typed ground members at load.

Tilesets-only (palette categories, no border/brush filter):

```bash
python tools/generate_pokemyth_tilesets.py \
  --items-lua /path/to/PokeMyth-Server/data/items/items.lua
```

Running the materials script with `--items-lua` also regenerates tilesets so
wall-brush links stay in sync. Pass `--skip-tilesets` to filter borders/brushes
only.

If `items.lua` is not on disk, the materials script can still run using the
already-generated `data/materials/tilesets/*.xml` ID set as a fallback:

```bash
python tools/generate_pokemyth_materials.py --skip-tilesets
```

Delete `data/materials/materials.db` and `bin/data/materials/materials.db`
(the generators do this) so RME rebuilds its SQLite cache on next open.

## What the filter keeps

- Autoborder definitions whose remaining sprites exist in the catalog
- Ground / wall / doodad / carpet / table brushes that still have at least one
  valid member, with friend / `to=` / border-id refs scrubbed
- Empty leftover files are omitted from `brushs.xml`

Map files store item IDs, not brush names, so existing PokeMyth maps keep
loading. RAW / tileset palettes still expose every named item.

## DAT / OTB category hierarchy

Native PokeMyth DAT is **36 sections**, signature **`0x504D2433`** only
(0x504D2533 / 0x504D1333 / 0x504D0333 are rejected). Ids 0–9 are frozen;
10 is `corpsePokeMyth` … 35 is `missilePokeball`. Empty leaves are 16–35
(`corpseAlolan` … `missilePokeball`). There is no `corpseRegional` or
`corpseMega` id. See [docs/category-hierarchy-v1.md](../docs/category-hierarchy-v1.md).

Generators filter by **server ID** (and optional OTB group). They do not move
items between DAT categories. `tools/pokemyth_items.py` recognizes OTB
`ITEM_ATTR_DATCATEGORY` (`0x2E`) but does not remap unknown ids onto `item`.
