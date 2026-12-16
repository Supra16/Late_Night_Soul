#!/usr/bin/env python3
"""Render Steeb's half-eaten pizza using the supplied pizzeria reference."""
from pathlib import Path
import struct
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
TILES = ROOT / "data/tilesets/secondary/teerth_pizza"
MAP = ROOT / "data/layouts/TeerthPizza/map.bin"
REFERENCE = Path.home() / "Desktop/Pokemon Late Night Soul/pizzashop.jpeg"


def palette(bank):
    return [tuple(map(int, line.split())) for line in
            (TILES / f"pizza_{bank:02}.pal").read_text().splitlines()[3:19]]


def main():
    sheet = Image.open(TILES / "tiles.png")
    metas = bytearray((TILES / "metatiles.bin").read_bytes())
    table_id = struct.unpack_from("<H", MAP.read_bytes(), (9 * 17 + 2) * 2)[0] & 0x3FF
    base = struct.unpack_from("<8H", metas, (table_id - 0x200) * 16)
    cooked = list(struct.unpack_from("<8H", metas, 0x77 * 16))
    out_palette = palette(12)
    # The provided reference contains a plated pizza on the middle table.
    pizza = Image.open(REFERENCE).convert("RGB").crop((535, 925, 620, 1000))
    pizza = pizza.resize((11, 9), Image.Resampling.LANCZOS)
    for q in range(4):
        entry = base[q]
        source = (entry & 0x3FF) - 0x200
        source_pal = palette(entry >> 12)
        original = sheet.crop(((source % 16) * 8, (source // 16) * 8,
                               (source % 16) * 8 + 8, (source // 16) * 8 + 8))
        tile = Image.new("P", (8, 8))
        for yy in range(8):
            for xx in range(8):
                x, y = (q % 2) * 8 + xx, (q // 2) * 8 + yy
                rgb = source_pal[original.getpixel((xx, yy))]
                # Plate and pizza; the missing upper-right wedge has been eaten.
                if 2 <= x <= 13 and 4 <= y <= 13 and ((x - 7.5) / 6) ** 2 + ((y - 8.5) / 5) ** 2 <= 1:
                    rgb = (232, 214, 174)
                    if 3 <= x <= 13 and 5 <= y <= 13 and ((x - 8) / 5.3) ** 2 + ((y - 9) / 4.2) ** 2 <= 1:
                        if not (x >= 9 and y <= 8):
                            sample = pizza.getpixel((x - 3, y - 5))
                            if (x, y) in ((5, 8), (7, 10), (10, 10), (7, 7)):
                                rgb = (190, 74, 48)
                            elif x in (3, 13) or y in (5, 12, 13):
                                rgb = (198, 123, 49)
                            else:
                                rgb = (250, 196 + sample[0] // 16, 77)
                nearest = min(range(1, 16), key=lambda i: sum((out_palette[i][j] - rgb[j]) ** 2 for j in range(3)))
                tile.putpixel((xx, yy), nearest)
        target = (cooked[q] & 0x3FF) - 0x200
        sheet.paste(tile, ((target % 16) * 8, (target // 16) * 8))
        cooked[q] = (cooked[q] & 0x0FFF) | (12 << 12)
    struct.pack_into("<8H", metas, 0x77 * 16, *cooked)
    sheet.save(TILES / "tiles.png")
    (TILES / "metatiles.bin").write_bytes(metas)


if __name__ == "__main__":
    main()
