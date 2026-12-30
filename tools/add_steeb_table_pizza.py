#!/usr/bin/env python3
"""Append a half-eaten pizza variant of Steeb's table to the pizzeria tileset."""
from pathlib import Path
import struct
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
TILES = ROOT / "data/tilesets/secondary/teerth_pizza"
MAP = ROOT / "data/layouts/TeerthPizza/map.bin"


def main():
    sheet = Image.open(TILES / "tiles.png")
    metas = bytearray((TILES / "metatiles.bin").read_bytes())
    attrs = bytearray((TILES / "metatile_attributes.bin").read_bytes())
    if len(metas) // 16 != 119:
        raise ValueError("Expected the unmodified pizzeria draft tileset")
    mapdata = MAP.read_bytes()
    tile_id = struct.unpack_from("<H", mapdata, (8 * 17 + 2) * 2)[0] & 0x3FF
    entries = struct.unpack_from("<8H", metas, (tile_id - 0x200) * 16)
    next_tile = sheet.height // 8 * 16
    expanded = Image.new("P", (128, sheet.height + 8))
    expanded.putpalette(sheet.getpalette())
    expanded.paste(sheet, (0, 0))
    refs = []
    for q, entry in enumerate(entries[:4]):
        source = (entry & 0x3FF) - 0x200
        tile = sheet.crop(((source % 16) * 8, (source // 16) * 8,
                           (source % 16) * 8 + 8, (source // 16) * 8 + 8))
        palette = [tuple(map(int, line.split())) for line in
                   (TILES / f"pizza_{entry >> 12:02}.pal").read_text().splitlines()[3:19]]
        def nearest(rgb):
            return min(range(1, 16), key=lambda i: sum((palette[i][j] - rgb[j]) ** 2 for j in range(3)))
        crust, cheese, topping, plate = map(nearest, ((166, 88, 39), (244, 191, 70), (174, 52, 34), (224, 222, 205)))
        for yy in range(8):
            for xx in range(8):
                x, y = (q % 2) * 8 + xx, (q // 2) * 8 + yy
                # A little pizza with a bite missing, on a pale plate.
                if 3 <= x <= 13 and 5 <= y <= 12 and ((x - 8) / 5.5) ** 2 + ((y - 8.5) / 4) ** 2 <= 1:
                    if x >= 10 and y <= 7:
                        tile.putpixel((xx, yy), plate)
                    elif x in (3, 13) or y in (5, 12):
                        tile.putpixel((xx, yy), crust)
                    elif (x, y) in ((6, 8), (8, 10), (10, 9)):
                        tile.putpixel((xx, yy), topping)
                    else:
                        tile.putpixel((xx, yy), cheese)
        expanded.paste(tile, (((next_tile + q) % 16) * 8, ((next_tile + q) // 16) * 8))
        refs.append((entry & 0xFC00) | (0x200 + next_tile + q))
    meta_id = len(metas) // 16 + 0x200
    metas.extend(struct.pack("<8H", *refs, *entries[4:]))
    attrs.extend(attrs[(tile_id - 0x200) * 2:(tile_id - 0x200) * 2 + 2])
    expanded.save(TILES / "tiles.png")
    (TILES / "metatiles.bin").write_bytes(metas)
    (TILES / "metatile_attributes.bin").write_bytes(attrs)
    print(f"Pizza table metatile {meta_id:#x}; tile count {next_tile + 4}")


if __name__ == "__main__":
    main()
