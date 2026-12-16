#!/usr/bin/env python3
"""Install supplied parking-lot light and tree graphics and a sidewalk."""
from pathlib import Path
import struct

import numpy as np
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[1]
SRC = Path.home() / "Desktop/Pokemon Late Night Soul"
TILES = ROOT / "data/tilesets/secondary/teerth_parking"
MAP = ROOT / "data/layouts/TeerthParking/map.bin"


def cutout(name, polygons, bbox, size):
    img = Image.open(SRC / name).convert("RGBA")
    mask = Image.new("L", img.size)
    draw = ImageDraw.Draw(mask)
    for polygon in polygons:
        draw.polygon(polygon, fill=255)
    img.putalpha(mask)
    return img.crop(bbox).resize(size, Image.Resampling.NEAREST)


def quantize(images):
    data = []
    for image in images:
        data.extend((r, g, b) for r, g, b, a in image.getdata() if a >= 128)
    sample = Image.new("RGB", (len(data), 1))
    sample.putdata(data)
    return np.array(sample.quantize(colors=15, method=Image.Quantize.MEDIANCUT,
                                    dither=Image.Dither.NONE).getpalette()[:45],
                    dtype=np.int32).reshape(15, 3)


def write_palette(path, pal):
    path.write_text("JASC-PAL\n0100\n16\n255 0 255\n"
                    + "".join(f"{r} {g} {b}\n" for r, g, b in pal), encoding="ascii")


def main():
    lamp = cutout("lightpole.png", [
        [(645, 230), (1350, 230), (1350, 410), (645, 410)],
        [(950, 180), (1045, 180), (1045, 1580), (950, 1580)],
        [(860, 1490), (1140, 1490), (1140, 1800), (860, 1800)],
    ], (640, 175, 1355, 1800), (16, 32))
    tree = cutout("treeisland.png", [
        [(805, 250), (1190, 250), (1190, 490), (805, 490)],
        [(805, 400), (1190, 400), (1190, 1735), (805, 1735)],
        [(820, 420), (1180, 420), (1260, 530), (1300, 700),
         (1250, 860), (1160, 980), (820, 980), (730, 860),
         (690, 700), (730, 530)],
    ], (680, 245, 1310, 1750), (16, 48))
    road = (78, 85, 94, 255)
    lamp_bg = Image.new("RGBA", lamp.size, road)
    lamp_bg.alpha_composite(lamp)
    tree_bg = Image.new("RGBA", tree.size, road)
    tree_bg.alpha_composite(tree)
    sidewalk = Image.new("RGBA", (16, 16), (172, 174, 167, 255))
    d = ImageDraw.Draw(sidewalk)
    d.line((0, 0, 15, 0), fill=(222, 222, 210, 255))
    d.line((0, 15, 15, 15), fill=(113, 119, 120, 255))
    d.line((15, 0, 15, 15), fill=(135, 139, 137, 255))
    pal_lamp = quantize([lamp_bg, sidewalk])
    pal_tree = quantize([tree_bg])
    write_palette(TILES / "detail_07.pal", pal_lamp)
    write_palette(TILES / "detail_08.pal", pal_tree)
    sheet = Image.open(TILES / "tiles.png")
    metas = bytearray((TILES / "metatiles.bin").read_bytes())
    attrs = bytearray((TILES / "metatile_attributes.bin").read_bytes())
    if len(metas) // 16 != 105:
        raise ValueError("Expected original parking metatiles; details may already be installed")
    tile_index = 400

    def make_meta(image, y, bank, pal):
        nonlocal tile_index
        refs = []
        for q in range(4):
            x0, y0 = (q % 2) * 8, y + (q // 2) * 8
            part = np.asarray(image.crop((x0, y0, x0 + 8, y0 + 8)).convert("RGB"), dtype=np.int32).reshape(64, 3)
            delta = part[:, None, :] - pal[None, :, :]
            indexes = ((delta * delta).sum(axis=2).argmin(axis=1) + 1).astype(np.uint8)
            sheet.paste(Image.frombytes("P", (8, 8), indexes.tobytes()),
                        ((tile_index % 16) * 8, (tile_index // 16) * 8))
            refs.append((bank << 12) | (0x200 + tile_index))
            tile_index += 1
        return struct.pack("<8H", *refs, *([0x6200] * 4))

    for meta, y in ((0x15, 0), (0x16, 16)):
        metas[meta * 16:meta * 16 + 16] = make_meta(lamp_bg, y, 7, pal_lamp)
    for meta, y in ((0x1D, 0), (0x1E, 16), (0x1F, 32)):
        metas[meta * 16:meta * 16 + 16] = make_meta(tree_bg, y, 8, pal_tree)
    sidewalk_id = 0x200 + len(metas) // 16
    metas.extend(make_meta(sidewalk, 0, 7, pal_lamp))
    attrs.extend(attrs[:2])
    sheet.save(TILES / "tiles.png")
    (TILES / "metatiles.bin").write_bytes(metas)
    (TILES / "metatile_attributes.bin").write_bytes(attrs)

    data = bytearray(MAP.read_bytes())
    def get(x, y):
        return struct.unpack_from("<H", data, (y * 20 + x) * 2)[0]
    def put(x, y, v):
        struct.pack_into("<H", data, (y * 20 + x) * 2, v)
    # A walkable sidewalk separates the storefronts from the first parking row.
    for y in (2,):
        for x in range(1, 19):
            put(x, y, 0x3000 | sidewalk_id)
    # Shift the background car in the middle of the lot down with the others.
    middle = [[get(x, y) for x in (9, 10)] for y in (8, 9, 10)]
    for y in (8, 9, 10):
        for x in (9, 10):
            put(x, y, 0x3200)
    for row, y in zip(middle, (10, 11, 12)):
        for value, x in zip(row, (9, 10)):
            put(x, y, value)
    # Move the stall dividers along with the cars, rather than through them.
    for columns in ((2, 3, 4, 5, 6), (13, 14, 15, 16, 17)):
        for x in columns:
            for y in (4, 7, 10, 13, 16):
                if get(x, y) & 0x3FF == 0x205:
                    put(x, y, (get(x, y) & ~0x3FF) | 0x200)
            for y in (6, 9, 12, 15, 18):
                put(x, y, (get(x, y) & ~0x3FF) | 0x205)
    # The vehicle graphics are objects, but their three-tile footprints are map collision.
    for columns, rows in (((3, 4, 5), (2, 5, 8, 11)),
                          ((14, 15, 16), (2, 5, 8, 14))):
        for x in columns:
            for y in rows:
                put(x, y, get(x, y) & ~0x0C00)
        for x in columns:
            for y in rows:
                put(x, y + 2, (get(x, y + 2) & ~0x0C00) | 0x0400)
    MAP.write_bytes(data)
    print(f"sidewalk metatile={sidewalk_id:#x}, tile count={tile_index}")


if __name__ == "__main__":
    main()
