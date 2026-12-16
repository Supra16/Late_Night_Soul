#!/usr/bin/env python3
"""Prepare manual Gemini prompts or pack reviewed PNGs into draft GBA tiles."""

import argparse
import json
from pathlib import Path
import sys

from PIL import Image

from theater_asset_pipeline import ASSETS, DEFAULT_REFERENCE, crop_reference


DEFAULT_WORK = Path.home() / "Desktop" / "Pokemon Late Night Soul" / "theater-manual-assets"
# Suggested final asset dimensions in pixels. They can be built from repeated
# metatiles later; these are not an automatic layout or collision specification.
SPECS = {
    "carpet": (16, 16, "A seamless, repeatable carpet tile. No border; every edge must join cleanly."),
    "concessions": (64, 32, "A modular pink concessions counter with popcorn, drinks and a checkerboard front."),
    "arcade": (32, 32, "Two distinct arcade cabinets beside each other, without people."),
    "tickets": (48, 32, "A ticket booth with a window and register, without a character."),
    "hallway": (32, 32, "A screen hallway entrance with a small simple sign, without any people."),
    "posters": (16, 16, "One framed movie poster; use simple abstract art, no tiny text."),
}


def prepare(reference, work):
    if not reference.is_file():
        raise ValueError(f"Reference not found: {reference}")
    work.mkdir(parents=True, exist_ok=True)
    inputs = work / "finished-pngs"
    inputs.mkdir(exist_ok=True)
    for name, (width, height, description) in SPECS.items():
        crop = work / f"{name}-reference.png"
        prompt = work / f"{name}-prompt.txt"
        if crop.exists() or prompt.exists():
            raise ValueError(f"{crop.name} or its prompt already exists; use a new --work folder to avoid overwriting.")
        crop_reference(reference, crop, name)
        prompt.write_text(
            f"Use my attached reference image for its design and colors. Create ONLY this "
            f"separate reusable game-map asset: {description}\n\n"
            f"Style: polished 2000s handheld monster-RPG pixel art, top-down overworld "
            f"perspective, clean crisp pixel edges, consistent lighting, deep burgundy "
            f"and navy carpet, rose-pink fixtures and warm cream highlights. "
            f"Design it to fit a {width} by {height} pixel rectangle aligned to an "
            f"8-by-8 pixel grid. Use a simple 16-color palette including transparency. "
            f"Transparent background, no people, no perspective scene, no text labels "
            f"outside the object, no shadows beyond the object, no smoothing. "
            f"Do not show the asset on a mockup or include a visible grid.\n\n"
            f"Return only this asset, not a full theater. Preserve the subject's "
            f"proportions; avoid invented readable lettering.\n",
            encoding="utf-8",
        )
    print(f"Prompts and reference crops: {work}")
    print(f"Save the generated images as PNGs in: {inputs}")
    print("Required file names: " + ", ".join(f"{name}.png" for name in SPECS))


def convert(work, output, resize):
    sources = work / "finished-pngs"
    paths = {name: sources / f"{name}.png" for name in SPECS}
    missing = [str(path) for path in paths.values() if not path.is_file()]
    if missing:
        raise ValueError("Missing PNGs:\n  " + "\n  ".join(missing))
    if output.exists():
        raise ValueError(f"Output already exists: {output}. Choose a new --output path.")

    images = {}
    samples = []
    warnings = []
    for name, path in paths.items():
        width, height, _ = SPECS[name]
        with Image.open(path) as src:
            img = src.convert("RGBA")
        if img.size != (width, height):
            if not resize:
                raise ValueError(
                    f"{path.name} is {img.width}x{img.height}, expected {width}x{height}. "
                    "Edit it to the target size, or pass --resize-nearest to make a rough preview."
                )
            warnings.append(f"{path.name}: resized from {img.width}x{img.height}; inspect pixel quality.")
            img = img.resize((width, height), Image.Resampling.NEAREST)
        alpha_range = img.getchannel("A").getextrema()
        if alpha_range == (255, 255) and name != "carpet":
            warnings.append(f"{path.name}: fully opaque; check for a painted background or fake transparency.")
        if any(0 < a < 255 for a in img.getchannel("A").getdata()):
            warnings.append(f"{path.name}: alpha thresholded at 128; partially transparent edges may change.")
        images[name] = img
        samples.extend((r, g, b) for r, g, b, a in img.getdata() if a >= 128)
    if not samples:
        raise ValueError("All images are transparent.")

    # Palette is learned from opaque pixels only; index 0 is reserved for
    # transparency. The result is shared across this entire draft sheet.
    sample = Image.new("RGB", (len(samples), 1))
    sample.putdata(samples)
    master = sample.quantize(colors=15, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    source_palette = master.getpalette()[:45]
    source_palette += source_palette[:3] * ((768 - len(source_palette)) // 3)
    source_palette = source_palette[:768]
    palette_image = Image.new("P", (1, 1))
    palette_image.putpalette(source_palette)
    gba_palette = [255, 0, 255] + source_palette[:45]
    gba_palette += [0] * (768 - len(gba_palette))

    blank = bytes(64)
    unique = [blank]
    index_by_tile = {blank: 0}
    entries = {}
    for name, img in images.items():
        quantized = img.convert("RGB").quantize(palette=palette_image, dither=Image.Dither.NONE)
        colors = list(quantized.getdata())
        alpha = list(img.getchannel("A").getdata())
        indexed = Image.new("P", img.size)
        indexed.putpalette(gba_palette)
        indexed.putdata([0 if a < 128 else min(c, 14) + 1 for c, a in zip(colors, alpha)])
        grid = []
        for y in range(0, img.height, 8):
            row = []
            for x in range(0, img.width, 8):
                tile = indexed.crop((x, y, x + 8, y + 8)).tobytes()
                if tile not in index_by_tile:
                    index_by_tile[tile] = len(unique)
                    unique.append(tile)
                row.append(index_by_tile[tile])
            grid.append(row)
        entries[name] = {"width": img.width, "height": img.height, "tile_grid": grid}
    if len(unique) > 512:
        raise ValueError(f"Tile sheet requires {len(unique)} tiles; the draft limit is 512. Simplify assets.")
    output.mkdir(parents=True)
    sheet = Image.new("P", (128, ((len(unique) + 15) // 16) * 8))
    sheet.putpalette(gba_palette)
    for i, data in enumerate(unique):
        tile = Image.frombytes("P", (8, 8), data)
        sheet.paste(tile, ((i % 16) * 8, (i // 16) * 8))
    sheet.save(output / "tiles.png", transparency=0)
    with (output / "palette.pal").open("w", encoding="ascii") as file:
        file.write("JASC-PAL\n0100\n16\n")
        for i in range(0, 48, 3):
            file.write(f"{gba_palette[i]} {gba_palette[i + 1]} {gba_palette[i + 2]}\n")
    report = {
        "status": "draft: not imported into the ROM",
        "unique_8x8_tiles": len(unique),
        "palette_colors_including_transparency": 16,
        "warnings": warnings,
        "assets": entries,
    }
    (output / "manifest.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    print(f"Draft tile sheet, palette and manifest: {output}")
    print(f"Unique 8x8 tiles: {len(unique)}/512. Review before map integration.")
    for warning in warnings:
        print("WARNING:", warning)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=("prepare", "convert"))
    parser.add_argument("--reference", type=Path, default=DEFAULT_REFERENCE)
    parser.add_argument("--work", type=Path, default=DEFAULT_WORK)
    parser.add_argument("--output", type=Path, help="New directory for draft tiles (convert only).")
    parser.add_argument("--resize-nearest", action="store_true", help="Roughly resize mismatched images; quality may suffer.")
    args = parser.parse_args()
    try:
        if args.action == "prepare":
            prepare(args.reference, args.work)
        else:
            convert(args.work, args.output or (args.work / "packed-draft"), args.resize_nearest)
    except (ValueError, OSError) as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
