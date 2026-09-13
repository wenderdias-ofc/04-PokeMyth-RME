#!/usr/bin/env python3
"""Shared PokeMyth item catalog helpers for RME material generators.

Sources (any combination):
  * items.lua  — named server IDs (canonical PokeMyth item list)
  * items.otb  — existence + ITEM_GROUP_GROUND (group == 1)
  * tileset XML already generated from items.lua (fallback allowlist)
"""

from __future__ import annotations

import re
import struct
from dataclasses import dataclass, field
from pathlib import Path

ITEM_GROUP_NONE = 0
ITEM_GROUP_GROUND = 1
ITEM_GROUP_DEPRECATED = 14

ITEM_ATTR_SERVERID = 0x10
# OTB ThingCategory wire id (same 0–35 as DAT / CategoryNode hierarchy v1.1).
ITEM_ATTR_DATCATEGORY = 0x2E

NODE_START = 0xFE
NODE_END = 0xFF
ESCAPE = 0xFD

GROUND_NAME_RE = re.compile(
    r"\b(grass|floor|tile|sand|dirt|earth|mud|snow|ice|water|sea|swamp|"
    r"lava|cave|ground|soil|gravel|cobble|marble|wood|plank|carpet|"
    r"void|mountain|beach|desert|jungle|path|road|stone tile)\b",
    re.I,
)
NON_GROUND_NAME_RE = re.compile(
    r"\b(wall|door|roof|border|edge|arch|window|statue|tree|bush|flower|"
    r"decoration|sign|banner|torch|ladder|stair|railing|fence)\b",
    re.I,
)


def parse_items_lua(path: Path) -> dict[str, dict[int, str]]:
    """Return {category: {id: name}} using top-level items.lua keys."""
    text = path.read_text(encoding="utf-8", errors="replace")

    cat_starts: list[tuple[str, int]] = []
    for m in re.finditer(r"(?m)^\t(\w+)\s*=\s*\{", text):
        cat_starts.append((m.group(1), m.start()))

    categories: dict[str, dict[int, str]] = {}
    for i, (name, start) in enumerate(cat_starts):
        end = cat_starts[i + 1][1] if i + 1 < len(cat_starts) else len(text)
        block = text[start:end]
        id_names: dict[int, str] = {}
        pos = 0
        markers = ("{ id =", "{id =", "{ fromId =", "{fromId =")
        while True:
            found = -1
            for marker in markers:
                idx = block.find(marker, pos)
                if idx != -1 and (found == -1 or idx < found):
                    found = idx
            if found == -1:
                break
            depth = 0
            j = found
            while j < len(block):
                ch = block[j]
                if ch == "{":
                    depth += 1
                elif ch == "}":
                    depth -= 1
                    if depth == 0:
                        j += 1
                        break
                j += 1
            entry = block[found:j]
            pos = j

            name_m = re.search(r'name\s*=\s*"((?:\\.|[^"\\])*)"', entry)
            item_name = name_m.group(1) if name_m else ""

            id_m = re.search(r"\bid\s*=\s*(\d+)", entry)
            from_m = re.search(r"fromId\s*=\s*(\d+)", entry)
            to_m = re.search(r"toId\s*=\s*(\d+)", entry)

            if id_m:
                iid = int(id_m.group(1))
                if iid > 0:
                    id_names[iid] = item_name
            elif from_m:
                a = int(from_m.group(1))
                b = int(to_m.group(1)) if to_m else a
                if b < a:
                    b = a
                if b - a > 50000:
                    continue
                for iid in range(a, b + 1):
                    if iid > 0:
                        id_names[iid] = item_name

        categories[name] = id_names
    return categories


def _unescape_otb(data: bytes) -> bytes:
    out = bytearray()
    i = 0
    n = len(data)
    while i < n:
        if data[i] == ESCAPE and i + 1 < n:
            out.append(data[i + 1])
            i += 2
            continue
        out.append(data[i])
        i += 1
    return bytes(out)


def parse_items_otb(path: Path, dat_categories: dict[int, int] | None = None) -> dict[int, int]:
    """Return {server_id: otb_group} for non-deprecated items.

    OTB on-disk format matches RME DiskNodeFileReadHandle ('OTBI' ident).
    When dat_categories is given, also record ITEM_ATTR_DATCATEGORY wire ids
    (0–35 are CategoryNode hierarchy v1.1; unknown ids are kept as-is).
    """
    raw = path.read_bytes()
    if len(raw) < 8:
        raise ValueError(f"items.otb too small: {path}")
    body = raw[4:] if raw[:4] in (b"OTBI", b"OTB\0", b"OTBM") else raw
    if not body or body[0] != NODE_START:
        raise ValueError(f"items.otb does not start with a node: {path}")

    depth = 1
    i = 1
    while i < len(body) and depth:
        b = body[i]
        if b == ESCAPE:
            i += 2
            continue
        if b == NODE_START:
            depth += 1
        elif b == NODE_END:
            depth -= 1
            if depth == 0:
                break
        i += 1
    if depth != 0:
        raise ValueError("items.otb truncated root node")

    items: dict[int, int] = {}
    for child in _collect_top_level_nodes(body[1:i]):
        payload = _unescape_otb(child)
        if not payload:
            continue
        group = payload[0]
        if group == ITEM_GROUP_DEPRECATED:
            continue
        server_id, dat_category = _read_otb_item_attrs(payload[1:])
        if server_id:
            items[server_id] = group
            if dat_categories is not None and dat_category is not None:
                dat_categories[server_id] = dat_category
    return items


def _collect_top_level_nodes(escaped_interior: bytes) -> list[bytes]:
    """Return escaped payloads (without surrounding FE/FF) of top-level child nodes."""
    children: list[bytes] = []
    i = 0
    n = len(escaped_interior)
    while i < n:
        b = escaped_interior[i]
        if b == ESCAPE:
            i += 2
            continue
        if b != NODE_START:
            i += 1
            continue
        i += 1
        start = i
        depth = 1
        while i < n and depth:
            b = escaped_interior[i]
            if b == ESCAPE:
                i += 2
                continue
            if b == NODE_START:
                depth += 1
            elif b == NODE_END:
                depth -= 1
                if depth == 0:
                    children.append(escaped_interior[start:i])
                    i += 1
                    break
            i += 1
    return children


def _read_otb_item_attrs(after_group_flags: bytes) -> tuple[int, int | None]:
    """Parse attributes after the 1-byte group. Flags are 4 bytes then attr stream.

    Returns (server_id, dat_category). dat_category is the CategoryNode wire id
    when ITEM_ATTR_DATCATEGORY (0x2E) is present; unknown ids are still returned
    so callers can keep them without remapping onto item (0).
    """
    if len(after_group_flags) < 4:
        return 0, None
    data = after_group_flags[4:]  # skip flags u32
    i = 0
    n = len(data)
    server_id = 0
    dat_category: int | None = None
    while i + 3 <= n:
        attr = data[i]
        datalen = struct.unpack_from("<H", data, i + 1)[0]
        i += 3
        if i + datalen > n:
            break
        chunk = data[i : i + datalen]
        i += datalen
        if attr == ITEM_ATTR_SERVERID and datalen == 2:
            server_id = struct.unpack_from("<H", chunk)[0]
        elif attr == ITEM_ATTR_DATCATEGORY and datalen >= 1:
            dat_category = chunk[0]
    return server_id, dat_category


def collect_ids_from_tilesets(tilesets_dir: Path) -> set[int]:
    ids: set[int] = set()
    if not tilesets_dir.is_dir():
        return ids
    for path in tilesets_dir.glob("*.xml"):
        text = path.read_text(encoding="utf-8", errors="replace")
        for m in re.finditer(r'\bid="(\d+)"', text):
            ids.add(int(m.group(1)))
        for m in re.finditer(r'fromid="(\d+)"\s+toid="(\d+)"', text):
            a, b = int(m.group(1)), int(m.group(2))
            if 0 < a <= b and b - a <= 50000:
                ids.update(range(a, b + 1))
    return ids


@dataclass
class ItemCatalog:
    """Resolved PokeMyth item universe used to filter materials."""

    id_to_name: dict[int, str] = field(default_factory=dict)
    otb_group: dict[int, int] = field(default_factory=dict)
    otb_dat_category: dict[int, int] = field(default_factory=dict)
    named_ids: set[int] = field(default_factory=set)
    source: str = ""
    categories: dict[str, dict[int, str]] = field(default_factory=dict)

    def exists(self, item_id: int) -> bool:
        if item_id <= 0:
            return False
        if self.otb_group:
            return item_id in self.otb_group
        return item_id in self.named_ids

    def is_ground(self, item_id: int) -> bool:
        if not self.exists(item_id):
            return False
        if self.otb_group:
            return self.otb_group.get(item_id) == ITEM_GROUP_GROUND
        name = self.id_to_name.get(item_id, "")
        if not name:
            # Without OTB or a name, do not claim ground; C++ will skip if wrong.
            return True
        if NON_GROUND_NAME_RE.search(name) and not GROUND_NAME_RE.search(name):
            return False
        if GROUND_NAME_RE.search(name):
            return True
        # Named but ambiguous: keep and let the editor skip if OTB says otherwise.
        return True

    def name(self, item_id: int) -> str:
        return self.id_to_name.get(item_id, "")


def load_catalog(
    items_lua: Path | None,
    items_otb: Path | None = None,
    tilesets_dir: Path | None = None,
) -> ItemCatalog:
    cat = ItemCatalog()
    sources: list[str] = []

    if items_lua and items_lua.is_file():
        cat.categories = parse_items_lua(items_lua)
        for mapping in cat.categories.values():
            cat.id_to_name.update(mapping)
        cat.named_ids = set(cat.id_to_name)
        sources.append(f"items.lua ({len(cat.named_ids)} named ids)")

    if items_otb and items_otb.is_file():
        cat.otb_group = parse_items_otb(items_otb, cat.otb_dat_category)
        sources.append(f"items.otb ({len(cat.otb_group)} ids, "
                       f"{sum(1 for g in cat.otb_group.values() if g == ITEM_GROUP_GROUND)} ground)")

    if not cat.named_ids and tilesets_dir:
        fallback = collect_ids_from_tilesets(tilesets_dir)
        cat.named_ids = fallback
        sources.append(f"tilesets fallback ({len(fallback)} ids)")

    if not cat.named_ids and not cat.otb_group:
        raise SystemExit(
            "No item catalog: provide --items-lua, --items-otb, or generate tilesets first."
        )

    cat.source = ", ".join(sources)
    return cat
