#!/usr/bin/env python3
"""Match the decorative mirrored parking cars to the accessible parking rows."""
from pathlib import Path
import struct
import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
TILES = ROOT / "data/tilesets/secondary/teerth_parking"
MAP = ROOT / "data/layouts/TeerthParking/map.bin"


def main():
    sheet = Image.open(TILES / "tiles.png")
    metas = bytearray((TILES / "metatiles.bin").read_bytes())
    attrs = bytearray((TILES / "metatile_attributes.bin").read_bytes())
    data = bytearray(MAP.read_bytes())
    if len(data) != 32 * 26 * 2 or len(metas) // 16 != 127:
        raise ValueError("Expected the single-column mirrored parking layout")
    images = []
    for name in ("teerth_car.png", "teerth_van.png", "teerth_minivan.png"):
        sprite = Image.open(ROOT / "graphics/object_events/pics/misc" / name).convert("RGBA")
        sprite = sprite.crop(sprite.getchannel("A").getbbox()).resize((40, 30), Image.Resampling.NEAREST)
        image = Image.new("RGBA", (48, 32), (78, 85, 94, 255))
        image.alpha_composite(sprite, (4, 1))
        images.append(image.convert("RGB"))
    samples = Image.new("RGB", (48, 96))
    for i, image in enumerate(images):
        samples.paste(image, (0, i * 32))
    quant = samples.quantize(colors=15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    colors = quant.getpalette()[:45]
    colors += [0] * (45 - len(colors))
    pal = np.array(colors, dtype=np.int32).reshape(15, 3)
    (TILES / "detail_09.pal").write_text(
        "JASC-PAL\n0100\n16\n255 0 255\n" + "".join(f"{r} {g} {b}\n" for r, g, b in pal),
        encoding="ascii")
    tile_cursor = 452
    variants = []
    for variant, image in enumerate(images):
        arr = np.asarray(image, dtype=np.int32)
        ids = []
        for my in range(2):
            row = []
            for mx in range(3):
                meta_index = 0x6A + my * 3 + mx if variant == 0 else len(metas) // 16
                refs = []
                for q in range(4):
                    x, y = mx * 16 + (q % 2) * 8, my * 16 + (q // 2) * 8
                    pixels = arr[y:y+8, x:x+8].reshape(64, 3)
                    diff = pixels[:, None, :] - pal[None, :, :]
                    indexes = ((diff * diff).sum(axis=2).argmin(axis=1) + 1).astype(np.uint8)
                    tile = 424 + my * 12 + mx * 4 + q if variant == 0 else tile_cursor
                    if variant:
                        tile_cursor += 1
                    sheet.paste(Image.frombytes("P", (8, 8), indexes.tobytes()),
                                ((tile % 16) * 8, (tile // 16) * 8))
                    refs.append(0x9000 | (0x200 + tile))
                entry = struct.pack("<8H", *refs, *([0x6200] * 4))
                if variant == 0:
                    metas[meta_index * 16:meta_index * 16 + 16] = entry
                else:
                    metas.extend(entry)
                    attrs.extend(attrs[:2])
                row.append(0x200 + meta_index)
            ids.append(row)
        variants.append(ids)
    def flip(meta_id):
        index = meta_id - 0x200
        entries = struct.unpack_from("<8H", metas, index * 16)
        flipped = [entries[i] ^ 0x400 for i in (1, 0, 3, 2, 5, 4, 7, 6)]
        result = 0x200 + len(metas) // 16
        metas.extend(struct.pack("<8H", *flipped))
        attrs.extend(attrs[index * 2:index * 2 + 2])
        return result
    mirrored = [[[flip(row[2 - x]) for x in range(3)] for row in item] for item in variants]
    def put(x, y, value):
        struct.pack_into("<H", data, 2 * (y * 32 + x), value)
    # Left side mirrors white, red, teal, red; right mirrors teal, red, white,
    # with the last car beside the truck's row.
    for y, variant in ((9, 0), (12, 1), (15, 2), (18, 1)):
        for dy in range(2):
            for dx in range(3):
                put(2 + dx, y + dy, 0x3400 | mirrored[variant][dy][dx])
    for y in (18, 19):
        for x in range(26, 29):
            put(x, y, 0x3600)
    for y, variant in ((9, 2), (12, 1), (15, 0), (21, 0)):
        for dy in range(2):
            for dx in range(3):
                put(26 + dx, y + dy, 0x3400 | variants[variant][dy][dx])
    if tile_cursor > 512 or len(metas) // 16 > 512:
        raise ValueError("Parking tileset budget exceeded")
    sheet.save(TILES / "tiles.png")
    (TILES / "metatiles.bin").write_bytes(metas)
    (TILES / "metatile_attributes.bin").write_bytes(attrs)
    MAP.write_bytes(data)
    print(f"Matched three vehicle colors; {tile_cursor} of 512 tiles")


if __name__ == "__main__":
    main()
