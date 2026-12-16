#!/usr/bin/env python3
"""Convert the approved parking background into two Emerald tilesets."""
from collections import Counter
from pathlib import Path
import json
import struct

import numpy as np
from PIL import Image

HOME = Path.home()
OUT = HOME / "AppData/Local/Temp/opencode/parking-redesign-game-draft"
SOURCE = HOME / "AppData/Local/Temp/opencode/parking-redesign-background.png"
PREVIEW = HOME / "Desktop/Pokemon Late Night Soul/parking-game-palette-preview.png"
REGIONS = [
    [(0, 0, 576, 104)],
    [(0, 104, 576, 144)],
    [(0, 144, 576, 176)],
    [(0, 176, 576, 528)],
    [(192, 210, 244, 304), (328, 210, 380, 304), (192, 384, 244, 478), (328, 384, 380, 478)],
    [(120, 202, 208, 470), (356, 202, 448, 470)],
    [(0, 528, 576, 608)],
]


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    rgb = np.asarray(Image.open(SOURCE).convert("RGB"), dtype=np.uint8)
    palettes = []
    for region_id, regions in enumerate(REGIONS):
        pixels = np.concatenate([rgb[y:Y, x:X].reshape(-1, 3) for x, y, X, Y in regions])
        if region_id == 5:
            # Do not let the large gray roadway crowd out the vehicle colors.
            vivid = pixels.max(axis=1).astype(np.int16) - pixels.min(axis=1).astype(np.int16) > 30
            pixels = pixels[vivid]
        sample = Image.fromarray(pixels.reshape(1, len(pixels), 3))
        pal = sample.quantize(colors=15, method=Image.Quantize.MEDIANCUT,
                              dither=Image.Dither.NONE).getpalette()[:45]
        pal += [0] * (45 - len(pal))
        palettes.append(np.array(pal, dtype=np.int32).reshape(15, 3))

    tiles = []
    counts = Counter()
    importance = Counter()
    for y in range(0, 608, 8):
        for x in range(0, 576, 8):
            sample = rgb[y:y+8, x:x+8].reshape(64, 3).astype(np.int32)
            best = None
            for bank, pal in enumerate(palettes):
                delta = sample[:, None, :] - pal[None, :, :]
                distances = (delta * delta * np.array([3, 4, 2])).sum(axis=2)
                indices = distances.argmin(axis=1)
                error = distances[np.arange(64), indices].sum()
                if best is None or error < best[0]:
                    best = error, bank, indices
            _, bank, indices = best
            tile = (indices + 1).astype(np.uint8).reshape(8, 8)
            orientations = (tile, tile[:, ::-1], tile[::-1, :], tile[::-1, ::-1])
            key = min(value.tobytes() for value in orientations)
            flip = next(i for i, value in enumerate(orientations) if value.tobytes() == key)
            counts[key] += 1
            if (0 <= y < 150 or
                (200 <= y < 480 and (x < 32 or x >= 520 or 120 <= x < 240 or 328 <= x < 440)) or
                (520 <= y < 570 and (200 <= x < 240 or 344 <= x < 384))):
                importance[key] += 4
            if (296 <= x < 320 and 248 <= y < 280) or (248 <= x < 272 and 448 <= y < 480):
                importance[key] += 100
            tiles.append((key, bank, flip))

    # Most tiles are exact. Reuse visually closest tiles if the hardware's
    # 1024-tile limit is reached; do not silently overflow VRAM.
    kept = sorted(counts, key=lambda key: counts[key] + importance[key], reverse=True)[:1023]
    lookup = {key: i + 1 for i, key in enumerate(kept)}
    matrix = np.stack([np.frombuffer(key, dtype=np.uint8) for key in kept])
    missing = {}
    for key, bank, _ in tiles:
        if key in lookup or (key, bank) in missing:
            continue
        src = np.frombuffer(key, dtype=np.uint8)
        # Compare actual palette colors, rather than arbitrary palette indices.
        pal = np.vstack((np.zeros((1, 3), dtype=np.int32), palettes[bank]))
        delta = pal[matrix] - pal[src][None, :, :]
        dist = (delta * delta * np.array([3, 4, 2])).sum(axis=(1, 2))
        missing[key, bank] = int(dist.argmin()) + 1
    raw_tiles = [bytes(64)] + kept
    while len(raw_tiles) < 1024:
        raw_tiles.append(bytes(64))

    refs = []
    preview = Image.new("RGB", (576, 608))
    for i, (key, bank, flip) in enumerate(tiles):
        tile_id = lookup.get(key, missing.get((key, bank)))
        flags = ((flip & 1) << 10) | ((flip & 2) << 10)
        refs.append(((bank + 6) << 12) | flags | tile_id)
        values = np.frombuffer(raw_tiles[tile_id], dtype=np.uint8).reshape(8, 8)
        if flip & 1:
            values = values[:, ::-1]
        if flip & 2:
            values = values[::-1, :]
        pal = np.vstack((np.zeros((1, 3), dtype=np.int32), palettes[bank]))
        rgb_tile = pal[values].astype(np.uint8)
        preview.paste(Image.fromarray(rgb_tile), ((i % 72) * 8, (i // 72) * 8))
    preview.resize((1152, 1216), Image.Resampling.NEAREST).save(PREVIEW)

    metas, meta_lookup, map_indices = [], {}, []
    for my in range(38):
        for mx in range(36):
            base = my * 2 * 72 + mx * 2
            key = (refs[base], refs[base + 1], refs[base + 72], refs[base + 73])
            if key not in meta_lookup:
                meta_lookup[key] = len(metas)
                metas.append(key)
            map_indices.append(meta_lookup[key])
    if len(metas) > 512:
        raise ValueError(f"Primary metatile budget exceeded: {len(metas)}")
    for section in range(2):
        sheet = Image.new("P", (128, 256))
        sheet.putpalette([255, 0, 255] + list(palettes[0].flatten()) + [0] * 720)
        for i in range(512):
            sheet.paste(Image.frombytes("P", (8, 8), raw_tiles[section * 512 + i]),
                        ((i % 16) * 8, (i // 16) * 8))
        sheet.save(OUT / f"tiles_{section}.png")
    for bank, palette in enumerate(palettes, 6):
        colors = [(255, 0, 255)] + [tuple(map(int, color)) for color in palette]
        (OUT / f"parking_{bank:02}.pal").write_text(
            "JASC-PAL\n0100\n16\n" + "".join(f"{r} {g} {b}\n" for r, g, b in colors), encoding="ascii")
    (OUT / "metatiles.bin").write_bytes(b"".join(
        struct.pack("<8H", *meta, *([0] * 4)) for meta in metas))
    (OUT / "metatile_attributes.bin").write_bytes(bytes(len(metas) * 2))
    (OUT / "map-indices.json").write_text(json.dumps(map_indices), encoding="utf-8")
    print(f"{len(counts)} unique tiles, {len(missing)} approximated tile/palette pairs, {len(metas)} metatiles")
    print(PREVIEW)


if __name__ == "__main__":
    main()
