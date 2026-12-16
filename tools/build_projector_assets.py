#!/usr/bin/env python3
"""Build a multi-palette projector-room draft from the supplied local sprites."""

from pathlib import Path
import json
import struct

import numpy as np
from PIL import Image, ImageDraw

SOURCE = Path.home() / "Desktop" / "Pokemon Late Night Soul" / "projector-room-sprites"
OUT = Path.home() / "AppData" / "Local" / "Temp" / "opencode" / "projector-room-draft"
OBJECT_PREFIX = "Gemini_Generated_Image_xyqkv7xyqkv7xyqk"
FLOOR_PREFIX = "Gemini_Generated_Image_s35w3zs35w3zs35w"


def object_sprite(prefix, number, size):
    name = prefix + (f" ({number})" if number else "") + ".png"
    image = Image.open(SOURCE / name).convert("RGBA")
    bounds = image.getchannel("A").point(lambda a: 255 if a > 64 else 0).getbbox()
    if not bounds:
        raise ValueError(f"No opaque sprite in {name}")
    return image.crop(bounds).resize(size, Image.Resampling.NEAREST)


def emerald_exit_mat():
    """Render the actual two exit metatiles used in Brendan's house."""
    root = Path(__file__).resolve().parents[1] / "data" / "tilesets" / "secondary" / "brendans_mays_house"
    sheet = Image.open(root / "tiles.png")
    palette = [int(value) for line in (root / "palettes" / "07.pal").read_text().splitlines()[3:]
               for value in line.split()]
    sheet.putpalette(palette + [0] * (768 - len(palette)))
    definitions = (root / "metatiles.bin").read_bytes()
    result = Image.new("RGBA", (32, 16))
    for half, metatile in enumerate((2, 3)):
        for quadrant, entry in enumerate(struct.unpack_from("<4H", definitions, metatile * 16)):
            tile_id = (entry & 0x3FF) - 512
            tile = sheet.crop(((tile_id % 16) * 8, (tile_id // 16) * 8,
                               (tile_id % 16) * 8 + 8, (tile_id // 16) * 8 + 8))
            if entry & 0x400:
                tile = tile.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
            if entry & 0x800:
                tile = tile.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
            result.paste(tile.convert("RGBA"), (half * 16 + quadrant % 2 * 8, quadrant // 2 * 8))
    return result


def palette_for(images):
    samples = []
    for image in images:
        samples.extend((r, g, b) for r, g, b, a in image.getdata() if a >= 128)
    sample = Image.new("RGB", (len(samples), 1))
    sample.putdata(samples)
    p = sample.quantize(colors=15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    palette = p.getpalette()[:45]
    palette += palette[-3:] * ((45 - len(palette)) // 3)
    return np.array(palette[:45], dtype=np.int16).reshape(15, 3)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    assets = {
        "projector": object_sprite(OBJECT_PREFIX, 0, (80, 96)),
        "window": object_sprite(OBJECT_PREFIX, 1, (96, 40)),
        "desk": object_sprite(OBJECT_PREFIX, 2, (80, 32)),
        "cabinet": object_sprite(OBJECT_PREFIX, 3, (16, 56)),
        "shelf": object_sprite(OBJECT_PREFIX, 4, (40, 48)),
        "breaker": object_sprite(OBJECT_PREFIX, 5, (16, 64)),
        "cart": object_sprite(OBJECT_PREFIX, 6, (24, 24)),
        "exit_mat": emerald_exit_mat(),
        "hazard": object_sprite(FLOOR_PREFIX, 0, (112, 128)),
        "beam": object_sprite(FLOOR_PREFIX, 1, (48, 48)),
    }
    source_floor = Image.open(SOURCE / (FLOOR_PREFIX + ".jpeg")).convert("RGBA")
    floor = source_floor.resize((128, 128), Image.Resampling.NEAREST).crop((32, 32, 48, 48))
    wall = Image.new("RGBA", (16, 16), (170, 62, 87, 255))
    drawing = ImageDraw.Draw(wall)
    drawing.rectangle((0, 0, 15, 2), fill=(46, 45, 55, 255))
    drawing.line((0, 12, 15, 12), fill=(54, 50, 58, 255), width=2)
    drawing.line((0, 15, 15, 15), fill=(125, 145, 147, 255))
    switch = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
    drawing = ImageDraw.Draw(switch)
    drawing.rectangle((2, 2, 13, 13), fill=(56, 59, 65, 255), outline=(229, 202, 84, 255))
    drawing.rectangle((5, 5, 10, 10), fill=(191, 75, 77, 255))
    drawing.point((7, 6), fill=(255, 231, 160, 255))
    canvas = Image.new("RGBA", (320, 272), (18, 19, 24, 255))
    for y in range(64, 272, 16):
        for x in range(16, 304, 16):
            canvas.alpha_composite(floor, (x, y))
    for x in range(16, 304, 16):
        for y in (0, 16, 32, 48):
            canvas.alpha_composite(wall, (x, y))
    # Machine and window are on the right; the workbench and shelves are left.
    canvas.alpha_composite(assets["window"], (176, 16))
    canvas.alpha_composite(assets["breaker"], (48, 8))
    canvas.alpha_composite(assets["shelf"], (104, 24))
    canvas.alpha_composite(assets["cabinet"], (16, 112))
    canvas.alpha_composite(assets["desk"], (48, 112))
    canvas.alpha_composite(assets["cart"], (48, 208))
    canvas.alpha_composite(switch, (288, 80))
    canvas.alpha_composite(assets["exit_mat"], (80, 256))
    canvas.alpha_composite(assets["hazard"], (176, 88))
    canvas.alpha_composite(assets["beam"], (184, 40))
    canvas.alpha_composite(assets["projector"], (192, 96))

    groups = [
        [floor], [wall], [assets["projector"], assets["cabinet"]],
        [assets["desk"], assets["shelf"]], [assets["hazard"], assets["beam"], assets["exit_mat"]],
        [assets["window"]], [assets["breaker"], assets["cart"], switch],
    ]
    palettes = [palette_for(group) for group in groups]
    pixels = np.asarray(canvas.convert("RGB"), dtype=np.int16)
    tiles, tile_lookup = [bytes(64)], {bytes(64): 0}
    metas, meta_lookup, map_indices = [], {}, []
    reconstructed = Image.new("RGB", canvas.size)
    for my in range(17):
        for mx in range(20):
            refs = []
            for dy, dx in ((0, 0), (0, 8), (8, 0), (8, 8)):
                y, x = my*16+dy, mx*16+dx
                sample = pixels[y:y+8, x:x+8].reshape(64, 3).astype(np.int32)
                best = None
                for bank, palette in enumerate(palettes):
                    diff = sample[:, None, :] - palette[None, :, :].astype(np.int32)
                    dist = (diff * diff * np.array([3, 4, 2])).sum(axis=2)
                    indices = dist.argmin(axis=1)
                    error = dist[np.arange(64), indices].sum()
                    if best is None or error < best[0]:
                        best = error, bank, indices
                _, bank, indices = best
                raw = (indices + 1).astype(np.uint8).tobytes()
                if raw not in tile_lookup:
                    tile_lookup[raw] = len(tiles)
                    tiles.append(raw)
                refs.append(((6 + bank) << 12) | (0x200 + tile_lookup[raw]))
                reconstructed.paste(Image.fromarray(palettes[bank][indices].astype(np.uint8).reshape(8, 8, 3)), (x, y))
            key = tuple(refs)
            if key not in meta_lookup:
                meta_lookup[key] = len(metas)
                metas.append(key)
            map_indices.append(meta_lookup[key])
    if len(tiles) > 512 or len(metas) > 512:
        raise ValueError(f"Projector tile budget exceeded: {len(tiles)} tiles, {len(metas)} metatiles")
    sheet = Image.new("P", (128, ((len(tiles)+15)//16)*8))
    sheet.putpalette([255, 0, 255] + list(palettes[0].astype(int).flatten()) + [0]*720)
    for i, raw in enumerate(tiles):
        sheet.paste(Image.frombytes("P", (8, 8), raw), ((i % 16)*8, (i//16)*8))
    sheet.save(OUT / "tiles.png")
    for bank, palette in enumerate(palettes, 6):
        colors = [(255, 0, 255)] + [tuple(map(int, color)) for color in palette]
        (OUT / f"projector_{bank:02}.pal").write_text(
            "JASC-PAL\n0100\n16\n" + "".join(f"{r} {g} {b}\n" for r, g, b in colors), encoding="ascii")
    (OUT / "metatiles.bin").write_bytes(b"".join(
        struct.pack("<8H", *refs, *([0x1000]*4)) for refs in metas))
    (OUT / "metatile_attributes.bin").write_bytes(bytes(len(metas)*2))
    (OUT / "map-indices.json").write_text(json.dumps(map_indices), encoding="utf-8")
    (OUT / "metadata.json").write_text(json.dumps({"tile_count": len(tiles), "metatile_count": len(metas)}, indent=2))
    reconstructed.resize((640, 544), Image.Resampling.NEAREST).save(OUT / "palette-preview.png")
    print(f"Projector room: {len(tiles)} tiles / 512; {len(metas)} metatiles / 512")


if __name__ == "__main__":
    main()
