#!/usr/bin/env python3
"""Build the connected-route tilesets from Mauville's artwork and map scripts."""

import json
import re
import struct
import subprocess
import tempfile
import zlib
from pathlib import Path

TILESET_ROOT = Path("data/tilesets")
STOCK = TILESET_ROOT / "secondary/mauville"
CITY = TILESET_ROOT / "secondary/mauville_fire_station"
PRIMARY = TILESET_ROOT / "primary/general"
ROUTES = (110, 111, 117, 118)
PADDING = 7
TILE_BYTES = 32
TILE_COUNT = 512
METATILE_MASK = 0x3FF
CITY_PALETTE_SLOTS = {6, 9, 11, 12}


def halfwords(path):
    data = Path(path).read_bytes()
    return struct.unpack(f"<{len(data) // 2}H", data)


def graphics(folder, temp):
    output = temp / f"{folder.name}.4bpp"
    subprocess.run(["tools/gbagfx/gbagfx", str(folder / "tiles.png"), str(output)], check=True)
    return output.read_bytes().ljust(TILE_COUNT * TILE_BYTES, b"\0")


def tile_orientations(pixels):
    horizontal = bytes(
        ((value << 4) & 0xF0) | (value >> 4)
        for row in range(0, TILE_BYTES, 4)
        for value in pixels[row:row + 4][::-1]
    )
    for data, flags in ((pixels, 0), (horizontal, 0x400)):
        yield data, flags
        yield b"".join(data[row:row + 4] for row in range(TILE_BYTES - 4, -1, -4)), flags | 0x800


def palette(folder, index):
    if folder == CITY and index in CITY_PALETTE_SLOTS:
        path = {
            6: CITY / "storefronts.pal",
            9: STOCK / "palettes/06.pal",
            11: CITY / "flames.pal",
            12: CITY / "facade.pal",
        }[index]
    else:
        path = STOCK / f"palettes/{index:02}.pal"
    return [tuple(map(int, line.split())) for line in path.read_text().splitlines()[3:]]


def write_graphics(path, tiles):
    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data))

    rows = [bytearray(64) for _ in range(256)]
    for tile, pixels in enumerate(tiles):
        for y in range(8):
            x = tile % 16 * 4
            rows[tile // 16 * 8 + y][x:x + 4] = bytes(
                ((value << 4) & 0xF0) | (value >> 4) for value in pixels[y * 4:y * 4 + 4]
            )
    path.write_bytes(
        b"\x89PNG\r\n\x1a\n"
        + chunk(b"IHDR", struct.pack(">IIBBBBB", 128, 256, 4, 3, 0, 0, 0))
        + chunk(b"PLTE", bytes(range(16)) * 3)
        + chunk(b"IDAT", zlib.compress(b"".join(b"\0" + row for row in rows)))
        + chunk(b"IEND", b"")
    )


def city_tiles(layout, labels):
    clean = list(halfwords(layout["blockdata_filepath"]))
    burning = clean.copy()
    script = Path("data/maps/MauvilleCity/scripts.inc").read_text()
    width = layout["width"]

    def apply(target, x, y, metatile, blocked, elevation=None):
        address = y * width + x
        expression = metatile.split("|")
        value = labels[expression[0].strip()] if expression[0].strip() in labels else int(expression[0], 0)
        for flag in expression[1:]:
            value |= int(flag, 0)
        target[address] = value | (0xC00 if blocked == "TRUE" else 0) | (
            (target[address] & 0xF000) if elevation is None else elevation << 12
        )

    for line in script.split("MauvilleCity_LightTownFires:", 1)[0].splitlines():
        match = re.fullmatch(r"\s*setmetatile (\d+), (\d+), (.+), (TRUE|FALSE)", line)
        area = re.fullmatch(r"\s*setmetatileinrange (\d+), (\d+), (\d+), (\d+), (.+), (TRUE|FALSE), (\d+)", line)
        if match:
            x, y, tile, blocked = match.groups()
            apply(clean, int(x), int(y), tile, blocked)
        elif area:
            x, y, end_x, end_y, tile, blocked, elevation = area.groups()
            assert (x, y) == (end_x, end_y)
            apply(clean, int(x), int(y), tile, blocked, int(elevation))
    burning[:] = clean
    fire_script = script.split("MauvilleCity_LightTownFires:", 1)[1].split("\treturn", 1)[0]
    for x, y, tile, blocked in re.findall(r"setmetatile (\d+), (\d+), (.+), (TRUE|FALSE)", fire_script):
        apply(burning, int(x), int(y), tile, blocked)
    return clean, burning


def map_cells(layout, direction=None):
    cells = halfwords(layout["blockdata_filepath"])
    width, height = layout["width"], layout["height"]
    bounds = {
        "up": (0, width, max(0, height - PADDING), height),
        "down": (0, width, 0, min(height, PADDING)),
        "left": (max(0, width - PADDING), width, 0, height),
        "right": (0, min(width, PADDING + 1), 0, height),
    }
    x_min, x_max, y_min, y_max = bounds.get(direction, (0, width, 0, height))
    return (y * width + x for y in range(y_min, y_max) for x in range(x_min, x_max)), cells


def build_route(number, layouts, maps, labels, clean, burning, stock_gfx, city_gfx):
    map_name = f"MAP_ROUTE{number}"
    route = maps[map_name]
    layout = layouts[route["layout"]]
    city_layout = layouts["LAYOUT_MAUVILLE_CITY"]
    stock_meta = halfwords(STOCK / "metatiles.bin")
    city_meta = halfwords(CITY / "metatiles.bin")
    primary_meta = halfwords(PRIMARY / "metatiles.bin")
    city_attrs = halfwords(CITY / "metatile_attributes.bin")
    stock_attrs = list(halfwords(STOCK / "metatile_attributes.bin"))
    tiles = [stock_gfx[i:i + TILE_BYTES] for i in range(0, len(stock_gfx), TILE_BYTES)]

    used_metatiles = {value & METATILE_MASK for value in map_cells(layout)[1]}
    used_metatiles.update(value & METATILE_MASK for value in halfwords(layout["border_filepath"]))
    if number == 111:
        used_metatiles.update(value & METATILE_MASK for value in map_cells(layouts["LAYOUT_ROUTE111_NO_MIRAGE_TOWER"])[1])
        used_metatiles.update(value for name, value in labels.items() if name.startswith("METATILE_Mauville_MirageTower_"))

    patches = []
    for connection in route["connections"]:
        if connection["map"] not in maps:
            continue
        connected_layout = layouts[maps[connection["map"]]["layout"]]
        indices, values = map_cells(connected_layout, connection["direction"])
        for index in indices:
            value = values[index]
            if connected_layout is city_layout and (clean[index] != value or burning[index] != value):
                patches.append((index, clean[index], burning[index]))
            else:
                used_metatiles.add(value & METATILE_MASK)

    refs = set()
    for metatile in used_metatiles:
        base = primary_meta if metatile < TILE_COUNT else stock_meta
        offset = (metatile % TILE_COUNT) * 8
        refs.update(base[offset:offset + 8])
    reserved_tiles = set(range(496, TILE_COUNT))
    reserved_tiles.update((value & METATILE_MASK) - TILE_COUNT for value in refs if value & TILE_COUNT)
    flower_groups = {(tile - 96) // 4 for tile in reserved_tiles if 96 <= tile < 160}
    flower_tiles = {96 + group * 4 + i for group in flower_groups for i in range(4)}
    reserved_tiles.update(flower_tiles)
    used_palettes = {value >> 12 for value in refs}
    palettes = [palette(STOCK, i) for i in range(16)]
    palette_slots = list(range(16))

    custom_ids = {v & METATILE_MASK for _, base, fire in patches for v in (base, fire) if v & TILE_COUNT}
    city_refs = {entry for metatile in custom_ids for entry in city_meta[(metatile - TILE_COUNT) * 8:(metatile - TILE_COUNT) * 8 + 8]}
    city_palettes = {value >> 12 for value in city_refs}
    used_palettes.update(city_palettes - CITY_PALETTE_SLOTS)
    if 9 in city_palettes:
        palette_slots[9] = 6
        used_palettes.add(6)
    for index in sorted(city_palettes & (CITY_PALETTE_SLOTS - {9})):
        slot = index if index not in used_palettes else next(i for i in range(6, 13) if i not in used_palettes)
        palettes[slot] = palette(CITY, index)
        palette_slots[index] = slot
        used_palettes.add(slot)

    tile_slots = {}
    animation_slots = []
    for first in (488, 484):
        slot = next(i for i in range(492, -1, -4) if not reserved_tiles.intersection(range(i, i + 4)))
        animation_slots.append(slot)
        for index in range(4):
            reserved_tiles.add(slot + index)
            tile_slots[first + index] = (slot + index, 0)
            offset = (first + index) * TILE_BYTES
            tiles[slot + index] = city_gfx[offset:offset + TILE_BYTES]

    free_tiles = iter(i for i in range(TILE_COUNT) if i not in reserved_tiles)
    free_metatiles = iter(i for i in range(TILE_COUNT, 1022) if i not in used_metatiles)
    route_meta = list(stock_meta)
    translations = {}
    animated_tiles = flower_tiles.copy()
    for slot in animation_slots:
        animated_tiles.update(range(slot, slot + 4))
    tile_cache = {}

    def cache_tile(index):
        for pixels, flip in tile_orientations(tiles[index]):
            tile_cache.setdefault(pixels, (index, flip))

    for index in sorted(reserved_tiles - animated_tiles):
        if index < 496:
            cache_tile(index)

    def translate_entry(value):
        index = value & METATILE_MASK
        flip = value & 0xC00
        if index & TILE_COUNT:
            source = index - TILE_COUNT
            if source not in tile_slots:
                offset = source * TILE_BYTES
                pixels = city_gfx[offset:offset + TILE_BYTES]
                if pixels not in tile_cache:
                    slot = next(free_tiles)
                    tiles[slot] = pixels
                    cache_tile(slot)
                tile_slots[source] = tile_cache[pixels]
            slot, slot_flip = tile_slots[source]
            index = TILE_COUNT + slot
            flip ^= slot_flip
        return index | flip | (palette_slots[value >> 12] << 12)

    def translate(value):
        index = value & METATILE_MASK
        if index < TILE_COUNT:
            return value
        if index not in translations:
            new = translations[index] = next(free_metatiles)
            old_offset = (index - TILE_COUNT) * 8
            new_offset = (new - TILE_COUNT) * 8
            route_meta[new_offset:new_offset + 8] = [translate_entry(tile) for tile in city_meta[old_offset:old_offset + 8]]
            stock_attrs[new - TILE_COUNT] = city_attrs[index - TILE_COUNT]
        return translations[index] | (value & ~METATILE_MASK)

    records = [(index, translate(base), translate(fire)) for index, base, fire in patches]
    output = TILESET_ROOT / f"secondary/mauville_route_{number}"
    output.mkdir(exist_ok=True)
    write_graphics(output / "tiles.png", tiles)
    (output / "metatiles.bin").write_bytes(struct.pack(f"<{len(route_meta)}H", *route_meta))
    (output / "metatile_attributes.bin").write_bytes(struct.pack(f"<{len(stock_attrs)}H", *stock_attrs))
    colors = [r >> 3 | (g >> 3) << 5 | (b >> 3) << 10 for colors in palettes for r, g, b in colors]
    (output / "palettes.bin").write_bytes(struct.pack("<256H", *colors))
    (output / "city_border.bin").write_bytes(b"".join(struct.pack("<3H", *record) for record in records + [(65535, 0, 0)]))
    return (*animation_slots, sum(1 << group for group in flower_groups))


def main():
    layouts = {l["id"]: l for l in json.loads(Path("data/layouts/layouts.json").read_text())["layouts"]}
    maps = {}
    for path in Path("data/maps").glob("*/map.json"):
        data = json.loads(path.read_text())
        if data["layout"] in layouts:
            maps[data["id"]] = data
    labels = {name: int(value, 16) for name, value in re.findall(
        r"#define (METATILE_\w+)\s+(0x[0-9A-Fa-f]+)", Path("include/constants/metatile_labels.h").read_text()
    )}
    clean, burning = city_tiles(layouts["LAYOUT_MAUVILLE_CITY"], labels)
    with tempfile.TemporaryDirectory() as directory:
        temp = Path(directory)
        stock_gfx, city_gfx = graphics(STOCK, temp), graphics(CITY, temp)
        animation_defines = []
        for route in ROUTES:
            slots = build_route(route, layouts, maps, labels, clean, burning, stock_gfx, city_gfx)
            animation_defines.append(f"#define MAUVILLE_ROUTE_{route}_FLAME_TILE {slots[0]}\n")
            animation_defines.append(f"#define MAUVILLE_ROUTE_{route}_SMOKE_TILE {slots[1]}\n")
            animation_defines.append(f"#define MAUVILLE_ROUTE_{route}_FLOWER_GROUPS 0x{slots[2]:04X}\n")
        Path("src/data/tilesets/mauville_route_animation.h").write_text(
            "// Generated by tools/build_mauville_route_tilesets.py.\n" + "".join(animation_defines)
        )


if __name__ == "__main__":
    main()
