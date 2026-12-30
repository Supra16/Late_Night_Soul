#!/usr/bin/env python3
"""Make a GBA-sized Beniamino's interior from the supplied sprite sheets."""
from pathlib import Path
import json
import struct

import numpy as np
from PIL import Image

SOURCE = Path.home() / "Desktop/Pokemon Late Night Soul/Beniaminos-sprites"
OUT = Path.home() / "AppData/Local/Temp/opencode/pizzeria-draft"
OBJECTS = "Gemini_Generated_Image_2k4v972k4v972k4v"
ROOM = "Gemini_Generated_Image_ww3ouwww3ouwww3o"


def sprite(prefix, number, size, box=None):
    suffix = f" ({number})" if number else ""
    image = Image.open(SOURCE / f"{prefix}{suffix}.png").convert("RGBA")
    if box:
        image = image.crop(box)
    bounds = image.getchannel("A").point(lambda a: 255 if a > 128 else 0).getbbox()
    if not bounds:
        raise ValueError(f"Empty sprite: {prefix}{suffix}")
    return image.crop(bounds).resize(size, Image.Resampling.NEAREST)


def palette_for(images):
    colors = []
    for image in images:
        colors.extend((r, g, b) for r, g, b, a in image.getdata() if a >= 128)
    sample = Image.new("RGB", (len(colors), 1))
    sample.putdata(colors)
    quantized = sample.quantize(colors=15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    return np.array(quantized.getpalette()[:45], dtype=np.int16).reshape(15, 3)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    floor_source = Image.open(SOURCE / f"{ROOM}.jpeg").convert("RGB")
    floor = floor_source.resize((256, 256), Image.Resampling.NEAREST).crop((32, 32, 48, 48)).convert("RGBA")
    wall = sprite(ROOM, 0, (240, 64))
    table = sprite(OBJECTS, 1, (48, 48))
    display = sprite(OBJECTS, 2, (24, 64))
    counter = sprite(OBJECTS, 3, (48, 144))
    oven = sprite(OBJECTS, 4, (40, 80), (0, 0, 1150, 2048))
    soda = sprite(OBJECTS, 5, (24, 48))
    kitchen = sprite(OBJECTS, 6, (72, 40))
    decorations = sprite(OBJECTS, 7, (96, 24), (0, 450, 2048, 1024))
    plant = sprite(OBJECTS, 7, (16, 24), (500, 1000, 1450, 1800))
    benches = sprite(OBJECTS, 0, (16, 160))
    # Use the same recognizable Emerald exit mat as the projector room.
    from build_projector_assets import emerald_exit_mat
    mat = emerald_exit_mat()

    canvas = Image.new("RGBA", (272, 272), (28, 25, 24, 255))
    for y in range(64, 272, 16):
        for x in range(16, 256, 16):
            canvas.alpha_composite(floor, (x, y))
    canvas.alpha_composite(wall, (16, 0))
    canvas.alpha_composite(decorations, (40, 16))
    canvas.alpha_composite(benches, (16, 64))
    for y in (64, 128, 192):
        canvas.alpha_composite(table, (32, y))
    canvas.alpha_composite(soda, (176, 32))
    canvas.alpha_composite(oven, (200, 16))
    canvas.alpha_composite(kitchen, (176, 152))
    canvas.alpha_composite(counter, (144, 64))
    canvas.alpha_composite(display, (144, 104))
    # A visible staff opening in the counter, with the same floor as the aisle.
    canvas.alpha_composite(floor, (144, 80))
    # Extend the return of the L so the prep equipment sits inside it.
    counter_end = counter.crop((32, 128, 48, 144))
    for x in range(192, 256, 16):
        canvas.alpha_composite(counter_end, (x, 192))
    canvas.alpha_composite(plant, (16, 224))
    canvas.alpha_composite(mat, (128, 256))

    groups = [[floor], [wall, benches], [table], [counter, display],
              [oven], [soda, kitchen], [decorations, mat, plant]]
    palettes = [palette_for(group) for group in groups]
    pixels = np.asarray(canvas.convert("RGB"), dtype=np.int16)
    tiles, tile_lookup = [bytes(64)], {bytes(64): 0}
    metas, meta_lookup, map_indices = [], {}, []
    preview = Image.new("RGB", canvas.size)
    for my in range(17):
        for mx in range(17):
            refs = []
            for dy, dx in ((0, 0), (0, 8), (8, 0), (8, 8)):
                y, x = my * 16 + dy, mx * 16 + dx
                sample = pixels[y:y+8, x:x+8].reshape(64, 3).astype(np.int32)
                best = None
                for bank, palette in enumerate(palettes):
                    diff = sample[:, None, :] - palette[None, :, :].astype(np.int32)
                    distances = (diff * diff * np.array([3, 4, 2])).sum(axis=2)
                    indices = distances.argmin(axis=1)
                    error = distances[np.arange(64), indices].sum()
                    if best is None or error < best[0]:
                        best = error, bank, indices
                _, bank, indices = best
                raw = (indices + 1).astype(np.uint8).tobytes()
                if raw not in tile_lookup:
                    tile_lookup[raw] = len(tiles)
                    tiles.append(raw)
                refs.append(((6 + bank) << 12) | (0x200 + tile_lookup[raw]))
                preview.paste(Image.fromarray(palettes[bank][indices].astype(np.uint8).reshape(8, 8, 3)), (x, y))
            key = tuple(refs)
            if key not in meta_lookup:
                meta_lookup[key] = len(metas)
                metas.append(key)
            map_indices.append(meta_lookup[key])
    if len(tiles) > 512 or len(metas) > 512:
        raise ValueError(f"Too many tiles/metatiles: {len(tiles)}/{len(metas)}")
    sheet = Image.new("P", (128, ((len(tiles) + 15) // 16) * 8))
    sheet.putpalette([255, 0, 255] + list(palettes[0].astype(int).flatten()) + [0] * 720)
    for i, raw in enumerate(tiles):
        sheet.paste(Image.frombytes("P", (8, 8), raw), ((i % 16) * 8, (i // 16) * 8))
    sheet.save(OUT / "tiles.png")
    for bank, palette in enumerate(palettes, 6):
        colors = [(255, 0, 255)] + [tuple(map(int, color)) for color in palette]
        (OUT / f"pizza_{bank:02}.pal").write_text(
            "JASC-PAL\n0100\n16\n" + "".join(f"{r} {g} {b}\n" for r, g, b in colors), encoding="ascii")
    (OUT / "metatiles.bin").write_bytes(b"".join(struct.pack("<8H", *refs, *([0x1000] * 4)) for refs in metas))
    (OUT / "metatile_attributes.bin").write_bytes(bytes(len(metas) * 2))
    (OUT / "map-indices.json").write_text(json.dumps(map_indices), encoding="utf-8")
    (OUT / "metadata.json").write_text(json.dumps({"tile_count": len(tiles), "metatile_count": len(metas)}))
    preview.resize((544, 544), Image.Resampling.NEAREST).save(OUT / "preview.png")
    print(f"{len(tiles)} tiles, {len(metas)} metatiles")


if __name__ == "__main__":
    main()
