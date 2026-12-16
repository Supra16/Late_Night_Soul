#!/usr/bin/env python3
"""Extend parking scenery beyond the original, unchanged walkable bounds."""
from pathlib import Path
import json
import struct

import numpy as np
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[1]
TILES = ROOT / "data/tilesets/secondary/teerth_parking"
MAP = ROOT / "data/layouts/TeerthParking/map.bin"
LAYOUTS = ROOT / "data/layouts/layouts.json"
EVENTS = ROOT / "data/maps/TeerthParking/map.json"
XOFF, YOFF = 8, 6
WIDTH, HEIGHT = 36, 26


def main():
    layouts = json.loads(LAYOUTS.read_text(encoding="utf-8"))
    layout = next(x for x in layouts["layouts"] if x["id"] == "LAYOUT_TEERTH_PARKING")
    if layout["width"] != 20 or layout["height"] != 20:
        raise ValueError("Expected the original 20x20 parking map")
    tiles = Image.open(TILES / "tiles.png")
    metas = bytearray((TILES / "metatiles.bin").read_bytes())
    attrs = bytearray((TILES / "metatile_attributes.bin").read_bytes())
    if len(metas) // 16 != 106:
        raise ValueError("Expected the sidewalk parking tileset")
    # Remove the little green pixels beyond the island's rounded curb.
    tree_pal = [tuple(map(int, line.split())) for line in
                (TILES / "detail_08.pal").read_text().splitlines()[3:19]]
    road = min(range(1, 16), key=lambda i: sum((tree_pal[i][j] - (78, 85, 94)[j]) ** 2 for j in range(3)))
    for row in range(3):
        entries = struct.unpack_from("<4H", metas, (0x1D + row) * 16)
        for q, entry in enumerate(entries):
            tile = (entry & 0x3FF) - 0x200
            tx, ty = (tile % 16) * 8, (tile // 16) * 8
            for py in range(8):
                for px in range(8):
                    x = (q % 2) * 8 + px
                    y = row * 16 + (q // 2) * 8 + py
                    if y < 5:
                        left, right = 3, 12
                    elif y < 10:
                        left, right = 2, 13
                    elif y < 24:
                        left, right = 0, 15
                    elif y < 44:
                        left, right = 3, 12
                    else:
                        left, right = 4, 11
                    if x < left or x > right:
                        tiles.putpixel((tx + px, ty + py), road)

    # A parking-space car, baked into the inaccessible continuation scenery.
    sprite = Image.open(ROOT / "graphics/object_events/pics/misc/teerth_car.png").convert("RGBA")
    sprite = sprite.crop(sprite.getchannel("A").getbbox()).resize((40, 30), Image.Resampling.NEAREST)
    car = Image.new("RGBA", (48, 32), (78, 85, 94, 255))
    car.alpha_composite(sprite, (4, 1))
    quant = car.convert("RGB").quantize(colors=15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    colors = quant.getpalette()[:45]
    colors += [0] * (45 - len(colors))
    pal = np.array(colors, dtype=np.int32).reshape(15, 3)
    (TILES / "detail_09.pal").write_text(
        "JASC-PAL\n0100\n16\n255 0 255\n" + "".join(f"{r} {g} {b}\n" for r, g, b in pal),
        encoding="ascii")
    next_tile = 424
    def append_meta(image, bank, palette):
        nonlocal next_tile
        image = np.asarray(image.convert("RGB"), dtype=np.int32)
        refs = []
        for q in range(4):
            x, y = (q % 2) * 8, (q // 2) * 8
            part = image[y:y+8, x:x+8].reshape(64, 3)
            diff = part[:, None, :] - palette[None, :, :]
            pixels = ((diff * diff).sum(axis=2).argmin(axis=1) + 1).astype(np.uint8)
            tiles.paste(Image.frombytes("P", (8, 8), pixels.tobytes()),
                        ((next_tile % 16) * 8, (next_tile // 16) * 8))
            refs.append((bank << 12) | (0x200 + next_tile))
            next_tile += 1
        metatile = 0x200 + len(metas) // 16
        metas.extend(struct.pack("<8H", *refs, *([0x6200] * 4)))
        attrs.extend(attrs[:2])
        return metatile

    cars = []
    for y in (0, 16):
        cars.append([append_meta(car.crop((x, y, x + 16, y + 16)), 9, pal)
                     for x in (0, 16, 32)])
    old_pal = np.array([tuple(map(int, line.split())) for line in
                        (TILES / "palette.pal").read_text().splitlines()[4:19]], dtype=np.int32)
    roof = Image.new("RGB", (16, 16), (48, 56, 63))
    draw = ImageDraw.Draw(roof)
    draw.line((0, 0, 15, 0), fill=(72, 79, 87))
    draw.line((0, 15, 15, 15), fill=(38, 44, 57))
    draw.line((7, 1, 7, 14), fill=(58, 66, 72))
    roof_id = append_meta(roof, 6, old_pal)
    if next_tile > 512:
        raise ValueError("Parking tileset overflow")
    tiles.save(TILES / "tiles.png")
    (TILES / "metatiles.bin").write_bytes(metas)
    (TILES / "metatile_attributes.bin").write_bytes(attrs)

    original = list(struct.unpack("<400H", MAP.read_bytes()))
    # Remove the vertical car in the travel lane; its dashed stripe continues.
    for y in (10, 11, 12):
        for x in (9, 10):
            original[y * 20 + x] = 0x3220 if x == 9 and y == 12 else 0x3200
    data = [0x3600] * (WIDTH * HEIGHT)
    for y in range(YOFF):
        for x in range(WIDTH):
            data[y * WIDTH + x] = 0x3400 | roof_id
    for y in range(20):
        for x in range(20):
            data[(y + YOFF) * WIDTH + x + XOFF] = original[y * 20 + x]
        # Repeat sections of the storefront, sidewalk and painted parking bays.
        for x in list(range(XOFF)) + list(range(XOFF + 20, WIDTH)):
            if y == 0:
                source_x = 1 if x < XOFF else 15
            elif y == 1:
                source_x = 2 if x < XOFF else 16
            elif y == 2:
                source_x = 8
            else:
                source_x = 2 + (x % 5) if x < XOFF else 13 + (x % 5)
            data[(y + YOFF) * WIDTH + x] = (original[y * 20 + source_x] & ~0x0C00) | 0x0400
    # Fill the original solid map-edge columns with facade graphics too.
    for x, source_x in ((XOFF, 1), (XOFF + 19, 15)):
        for y in (0, 1):
            use_x = source_x if y == 0 else source_x + 1
            data[(y + YOFF) * WIDTH + x] = (original[y * 20 + use_x] & ~0x0C00) | 0x0400
    for x0 in (0, 4, 28, 32):
        for y0 in (9, 15, 21):
            for dy in range(2):
                for dx in range(3):
                    data[(y0 + dy) * WIDTH + x0 + dx] = 0x3400 | cars[dy][dx]
    MAP.write_bytes(struct.pack(f"<{len(data)}H", *data))
    layout["width"], layout["height"] = WIDTH, HEIGHT
    # Keep unrelated layout JSON formatting intact.
    text = LAYOUTS.read_text(encoding="utf-8")
    old = '"id": "LAYOUT_TEERTH_PARKING",\n      "name": "TeerthParking_Layout",\n      "width": 20,\n      "height": 20,'
    new = f'"id": "LAYOUT_TEERTH_PARKING",\n      "name": "TeerthParking_Layout",\n      "width": {WIDTH},\n      "height": {HEIGHT},'
    if text.count(old) != 1:
        raise ValueError("Could not locate parking layout declaration")
    LAYOUTS.write_text(text.replace(old, new), encoding="utf-8")
    events = json.loads(EVENTS.read_text(encoding="utf-8"))
    for kind in ("object_events", "warp_events", "coord_events", "bg_events"):
        for event in events[kind]:
            event["x"] += XOFF
            event["y"] += YOFF
    EVENTS.write_text(json.dumps(events, indent=2) + "\n", encoding="utf-8")
    print(f"Expanded scenery to {WIDTH}x{HEIGHT}; original playable area offset by {XOFF},{YOFF}")


if __name__ == "__main__":
    main()
