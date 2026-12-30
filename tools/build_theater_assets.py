#!/usr/bin/env python3
"""Assemble the supplied theater sprites into a draft Emerald tileset.

This is deliberately local: it makes no network requests and never modifies
the supplied originals. The outputs remain a draft until copied into the ROM.
"""
from pathlib import Path
import json
import struct

import numpy as np
from PIL import Image, ImageDraw

ROOT = Path.home() / "Desktop" / "Pokemon Late Night Soul" / "theater_assets"
PREFIX = "Gemini_Generated_Image_p4llklp4llklp4ll"
CONCESSIONS_ROOT = Path.home() / "Desktop" / "Pokemon Late Night Soul" / "updated-concessions_sprites"
CONCESSIONS_PREFIX = "Gemini_Generated_Image_xczm2dxczm2dxczm"
OUT = Path.home() / "AppData" / "Local" / "Temp" / "opencode" / "theater-multipalette"


def sprite(number, size):
    path = ROOT / (PREFIX + (f" ({number})" if number else "") + ".png")
    image = Image.open(path).convert("RGBA")
    bounds = image.getchannel("A").point(lambda a: 255 if a > 64 else 0).getbbox()
    if not bounds:
        raise ValueError(f"No opaque sprite in {path}")
    return image.crop(bounds).resize(size, Image.Resampling.NEAREST)


def texture(name, size, box):
    image = Image.open(ROOT / (PREFIX + name + ".jpeg")).convert("RGB")
    return image.resize(size, Image.Resampling.NEAREST).crop(box).convert("RGBA")


def concession_sprite(number, size):
    """Remove the connected white JPEG backdrop, retaining interior highlights."""
    path = CONCESSIONS_ROOT / (CONCESSIONS_PREFIX + f" ({number}).jpeg")
    image = Image.open(path).convert("RGB")
    image.thumbnail((512, 512), Image.Resampling.NEAREST)
    ImageDraw.floodfill(image, (0, 0), (255, 0, 255), thresh=30)
    pixels = np.asarray(image)
    background = ((pixels[:, :, 0] == 255) & (pixels[:, :, 1] == 0) & (pixels[:, :, 2] == 255))
    rgba = np.dstack((pixels, np.where(background, 0, 255).astype(np.uint8)))
    result = Image.fromarray(rgba)
    bounds = result.getchannel("A").getbbox()
    if not bounds:
        raise ValueError(f"No visible sprite in {path}")
    return result.crop(bounds).resize(size, Image.Resampling.NEAREST)


def counter_corner(right, size):
    """Extract one of the supplied corner pieces, without its white backdrop."""
    path = CONCESSIONS_ROOT / (CONCESSIONS_PREFIX + ".jpeg")
    image = Image.open(path).convert("RGB")
    box = (1280, 780, 1650, 1230) if right else (390, 780, 760, 1230)
    image = image.crop(box).resize((185, 225), Image.Resampling.NEAREST)
    ImageDraw.floodfill(image, (0, 0), (255, 0, 255), thresh=30)
    pixels = np.asarray(image)
    background = ((pixels[:, :, 0] == 255) & (pixels[:, :, 1] == 0) & (pixels[:, :, 2] == 255))
    rgba = np.dstack((pixels, np.where(background, 0, 255).astype(np.uint8)))
    result = Image.fromarray(rgba)
    bounds = result.getchannel("A").getbbox()
    if not bounds:
        raise ValueError(f"No counter corner in {path}")
    return result.crop(bounds).resize(size, Image.Resampling.NEAREST)


def make_palette(images):
    pixels = []
    for image in images:
        pixels.extend((r, g, b) for r, g, b, a in image.getdata() if a >= 128)
    if not pixels:
        raise ValueError("Empty palette group")
    sample = Image.new("RGB", (len(pixels), 1))
    sample.putdata(pixels)
    image = sample.quantize(colors=15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    return np.array(image.getpalette()[:45], dtype=np.int16).reshape(15, 3)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    # Repeating floor textures are taken from the source images, not redrawn.
    carpet = texture("", (176, 176), (32, 32, 48, 48))
    checker = texture(" (1)", (128, 128), (0, 0, 16, 16))
    pieces = {
        "wall": sprite(0, (96, 30)),
        "doors": sprite(1, (80, 32)),
        "counter": sprite(2, (64, 32)),
        "display": sprite(3, (32, 24)),
        "popcorn": sprite(4, (24, 32)),
        "booth": sprite(5, (64, 40)),
        "arcade": sprite(6, (16, 32)),
        "claw": sprite(7, (24, 32)),
        "poster": sprite(8, (16, 24)),
        "ropes": sprite(9, (32, 20)),
    }
    concessions = {
        "counter": concession_sprite(1, (240, 32)),
        "register": concession_sprite(2, (12, 12)),
        "snacks": concession_sprite(3, (24, 12)),
        "fridge": concession_sprite(4, (16, 32)),
        "warmer": concession_sprite(5, (32, 24)),
        "drinks": concession_sprite(6, (40, 24)),
        "menu": concession_sprite(7, (112, 24)),
        # The wall source fills its frame and has no white backdrop.
        "wall": Image.open(CONCESSIONS_ROOT / (CONCESSIONS_PREFIX + " (8).jpeg"))
                     .convert("RGBA").resize((96, 30), Image.Resampling.NEAREST),
    }

    # A shorter 31x17 lobby keeps both screen corridors and concessions,
    # with the entrance closer to the counter.
    canvas = Image.new("RGBA", (496, 272), (20, 18, 31, 255))
    draw = ImageDraw.Draw(canvas)

    def fill_carpet(rect):
        x0, y0, x1, y1 = rect
        for y in range(y0, y1, 16):
            for x in range(x0, x1, 16):
                canvas.alpha_composite(carpet.crop((0, 0, min(16, x1-x), min(16, y1-y))), (x, y))

    for rect in ((32, 64, 464, 240), (64, 0, 96, 80),
                 (400, 0, 432, 80), (208, 224, 288, 272)):
        fill_carpet(rect)

    # Matching modular wall strips, framing the central concessions area.
    for x in (96, 192, 288, 384):
        canvas.alpha_composite(concessions["wall"].crop((0, 0, min(96, 400-x), 30)), (x, 40))
    canvas.alpha_composite(concessions["menu"], (192, 43))
    for x in (112, 144, 336, 368):
        canvas.alpha_composite(pieces["poster"], (x, 44))
    # Signs are drawn cleanly in-game rather than relying on tiny model lettering.
    draw.rectangle((64, 32, 95, 43), fill=(30, 27, 42))
    draw.rectangle((400, 32, 431, 43), fill=(30, 27, 42))
    draw.text((67, 33), "1-2", fill=(245, 225, 160))
    draw.text((403, 33), "3-4", fill=(245, 225, 160))
    canvas.alpha_composite(pieces["ropes"].resize((32, 16), Image.Resampling.NEAREST), (64, 64))

    # Checkerboard begins immediately below the 40..69 back wall. The
    # machines are against that wall, followed by an open staff aisle.
    for y in range(70, 168, 16):
        for x in range(128, 368, 16):
            canvas.alpha_composite(checker.crop((0, 0, 16, min(16, 168-y))), (x, y))
    for x in (176, 200):
        canvas.alpha_composite(pieces["popcorn"], (x, 80))
    canvas.alpha_composite(concessions["fridge"], (228, 80))
    canvas.alpha_composite(concessions["warmer"], (248, 88))
    canvas.alpha_composite(concessions["drinks"], (284, 88))
    canvas.alpha_composite(concessions["counter"], (128, 136))
    for x in (185, 273):
        canvas.alpha_composite(concessions["register"], (x, 134))

    canvas.alpha_composite(pieces["doors"], (208, 240))

    palette_groups = [
        [carpet], [pieces["wall"], pieces["counter"], pieces["poster"]],
        [pieces["arcade"], pieces["claw"]], [pieces["popcorn"], pieces["display"]],
        [pieces["booth"], pieces["doors"], pieces["ropes"]], [checker],
        [concessions["fridge"], concessions["warmer"], concessions["drinks"],
         concessions["menu"], concessions["register"]],
    ]
    palettes = [make_palette(group) for group in palette_groups]
    arr = np.asarray(canvas.convert("RGB"), dtype=np.int16)
    tiles = [bytes(64)]
    lookup = {bytes(64): 0}
    meta_ids, metas, meta_lookup = [], [], {}
    reconstructed = Image.new("RGB", canvas.size)
    histogram = [0] * len(palettes)

    for my in range(17):
        for mx in range(31):
            refs = []
            for dy, dx in ((0, 0), (0, 8), (8, 0), (8, 8)):
                y, x = my * 16 + dy, mx * 16 + dx
                pix = arr[y:y+8, x:x+8].reshape(64, 3).astype(np.int32)
                best = None
                for j, palette in enumerate(palettes):
                    diff = pix[:, None, :] - palette[None, :, :].astype(np.int32)
                    dist = (diff * diff * np.array([3, 4, 2])).sum(axis=2)
                    index = dist.argmin(axis=1)
                    error = dist[np.arange(64), index].sum()
                    if best is None or error < best[0]:
                        best = (error, j, index)
                _, j, index = best
                histogram[j] += 1
                raw = (index + 1).astype(np.uint8).tobytes()
                if raw not in lookup:
                    lookup[raw] = len(tiles)
                    tiles.append(raw)
                refs.append(((6 + j) << 12) | (0x200 + lookup[raw]))
                rgb = palettes[j][index].astype(np.uint8).reshape(8, 8, 3)
                reconstructed.paste(Image.fromarray(rgb), (x, y))
            key = tuple(refs)
            if key not in meta_lookup:
                meta_lookup[key] = len(metas)
                metas.append(key)
            meta_ids.append(meta_lookup[key])

    print(f"Unique 8x8 tiles: {len(tiles)} / 512; metatiles: {len(metas)} / 512")
    print(f"Palette tile use: {histogram}")
    if len(tiles) > 512 or len(metas) > 512:
        raise ValueError("Tile budget exceeded; simplify the arrangement, not the palettes.")
    if len(metas) >= 512:
        raise ValueError("No spare secondary metatile available.")

    # Each 8x8 tile has one of six palette-bank numbers. The sheet is indexed
    # by pixel values; per-tile palette selection lives in the metatile entries.
    sheet = Image.new("P", (128, ((len(tiles)+15)//16)*8))
    sheet.putpalette([255, 0, 255] + list(palettes[0].astype(int).flatten()) + [0]*720)
    for i, raw in enumerate(tiles):
        sheet.paste(Image.frombytes("P", (8, 8), raw), ((i % 16)*8, (i//16)*8))
    sheet.save(OUT / "tiles.png")
    for i, palette in enumerate(palettes, 6):
        colors = [(255, 0, 255)] + [tuple(map(int, color)) for color in palette]
        (OUT / f"cinema_{i:02}.pal").write_text(
            "JASC-PAL\n0100\n16\n" + "".join(f"{r} {g} {b}\n" for r, g, b in colors), encoding="ascii")
    (OUT / "metatiles.bin").write_bytes(b"".join(
        struct.pack("<8H", *refs, *([0x1000]*4)) for refs in metas))
    (OUT / "metatile_attributes.bin").write_bytes(bytes(len(metas)*2))
    (OUT / "map-indices.json").write_text(json.dumps(meta_ids), encoding="utf-8")
    (OUT / "metadata.json").write_text(json.dumps({"tile_count": len(tiles), "metatile_count": len(metas)}, indent=2))
    reconstructed.resize((992, 544), Image.Resampling.NEAREST).save(OUT / "palette-preview.png")
    canvas.convert("RGB").resize((992, 544), Image.Resampling.NEAREST).save(OUT / "unreduced-preview.png")
    print(f"Draft files: {OUT}")


if __name__ == "__main__":
    main()
