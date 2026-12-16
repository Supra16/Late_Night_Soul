#!/usr/bin/env python3
"""Convert the supplied Mauville reference to a GBA-budget visual draft.

This is a static draft, not an installed map. Door and collision data remain
to be adapted and verified before this can be used as a playable tileset.
"""
from collections import Counter
from pathlib import Path
import json
import struct

import numpy as np
from PIL import Image

HOME = Path.home() / "Desktop" / "Pokemon Late Night Soul"
OUT = Path.home() / "AppData" / "Local" / "Temp" / "opencode" / "mauville-gba-draft"
WIDTH, HEIGHT = 640, 320


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    image = Image.open(HOME / "mauville-assembled-draft.png").convert("RGB")
    if image.size != (WIDTH, HEIGHT):
        raise ValueError(f"Unexpected assembled draft size: {image.size}")
    rgb = np.asarray(image, dtype=np.int32)
    # Several independently optimized banks simulate the GBA's 15-color
    # palettes. Every 8x8 tile chooses exactly one bank.
    regions = [
        (0, 0, 320, 160), (320, 0, 640, 160),
        (0, 160, 320, 320), (320, 160, 640, 320),
        (0, 105, 640, 170), (180, 0, 460, 320),
        (0, 0, 640, 320),
    ]
    palettes = []
    for x, y, x2, y2 in regions:
        sample = image.crop((x, y, x2, y2)).quantize(
            colors=15, method=Image.Quantize.MEDIANCUT,
            dither=Image.Dither.NONE)
        palette = np.array(sample.getpalette()[:45], dtype=np.int32).reshape(15, 3)
        # GBA RGB555 palette precision.
        palettes.append((palette >> 3) * 255 // 31)

    tiles, counts = [], Counter()
    for y in range(0, HEIGHT, 8):
        for x in range(0, WIDTH, 8):
            sample = rgb[y:y + 8, x:x + 8].reshape(64, 3)
            best = None
            for bank, palette in enumerate(palettes):
                delta = sample[:, None, :] - palette[None, :, :]
                distances = (delta * delta * [3, 4, 2]).sum(axis=2)
                indices = distances.argmin(axis=1)
                error = distances[np.arange(64), indices].sum()
                if best is None or error < best[0]:
                    best = (error, bank, indices)
            _, bank, indices = best
            key = (indices + 1).astype(np.uint8).tobytes()
            counts[key] += 1
            tiles.append((key, bank))

    # 1024 character tiles total across the two background tilesets. Reserve
    # tile zero for transparency and approximate excess tiles.
    # Keep representative patterns across the *whole* city. Frequency alone
    # discards one-off storefront signs, doors and vehicles late in scan order.
    keys = list(counts)
    if len(keys) <= 1023:
        kept = keys
    else:
        vectors = np.array([np.frombuffer(k, np.uint8) for k in keys])
        mean_palette = np.mean(palettes, axis=0).astype(np.float32)
        features = mean_palette[vectors - 1].reshape(len(keys), -1)
        nearest = np.full(len(keys), np.inf)
        weight = np.sqrt([counts[k] for k in keys])
        index = int(np.argmax(weight))
        kept = []
        for _ in range(1023):
            kept.append(keys[index])
            delta = features - features[index]
            nearest = np.minimum(nearest, np.einsum("ij,ij->i", delta, delta))
            nearest[index] = -1
            index = int(np.argmax(nearest * weight))
    lookup = {key: index + 1 for index, key in enumerate(kept)}
    matrix = np.stack([np.frombuffer(key, dtype=np.uint8) for key in kept])
    missing = {}
    for key, bank in tiles:
        if key in lookup or (key, bank) in missing:
            continue
        source = np.frombuffer(key, dtype=np.uint8)
        palette = np.vstack((np.zeros((1, 3), dtype=np.int32), palettes[bank]))
        delta = palette[matrix] - palette[source][None, :, :]
        missing[key, bank] = int((delta * delta * [3, 4, 2]).sum(axis=(1, 2)).argmin()) + 1

    raw = [bytes(64)] + kept
    raw += [bytes(64)] * (1024 - len(raw))
    refs = [(bank << 12) | lookup.get(key, missing.get((key, bank)))
            for key, bank in tiles]
    # Encode 16x16 metatiles; different original cells may share a metatile.
    metas, positions = [], []
    for y in range(20):
        for x in range(40):
            i = y * 2 * 80 + x * 2
            meta = (refs[i], refs[i + 1], refs[i + 80], refs[i + 81])
            metas.append(meta)
    freq = Counter(metas)
    selected = list(freq)
    if len(selected) > 1024:
        raise ValueError("Map exceeds both 512-metatile banks")

    def render(meta):
        result = np.empty((16, 16, 3), dtype=np.uint8)
        for i, ref in enumerate(meta):
            bank, tile = ref >> 12, ref & 0x3ff
            palette = np.vstack((np.zeros((1, 3), dtype=np.int32), palettes[bank]))
            block = palette[np.frombuffer(raw[tile], dtype=np.uint8)].reshape(8, 8, 3)
            result[(i // 2) * 8:(i // 2 + 1) * 8,
                   (i % 2) * 8:(i % 2 + 1) * 8] = block
        return result

    rendered = np.stack([render(m).reshape(-1).astype(np.int32) for m in selected])
    meta_lookup = {m: i for i, m in enumerate(selected)}
    approximated = 0
    for meta in metas:
        if meta in meta_lookup:
            positions.append(meta_lookup[meta])
            continue
        source = render(meta).reshape(-1).astype(np.int32)
        delta = rendered - source
        nearest = int((delta * delta).sum(axis=1).argmin())
        positions.append(nearest)
        approximated += 1
    preview = Image.new("RGB", (WIDTH, HEIGHT))
    for index, selected_index in enumerate(positions):
        preview.paste(Image.fromarray(render(selected[selected_index])),
                      ((index % 40) * 16, (index // 40) * 16))
    preview.resize((1280, 640), Image.Resampling.NEAREST).save(
        HOME / "mauville-gba-conversion-preview.png")
    for section in range(2):
        sheet = Image.new("P", (128, 256))
        sheet.putpalette([255, 0, 255] + palettes[0].flatten().tolist() + [0] * 720)
        for i in range(512):
            sheet.paste(Image.frombytes("P", (8, 8), raw[section * 512 + i]),
                        ((i % 16) * 8, (i // 16) * 8))
        sheet.save(OUT / f"tiles_{section}.png")
    for i, palette in enumerate(palettes):
        colors = [(255, 0, 255)] + [tuple(map(int, color)) for color in palette]
        (OUT / f"palette_{i}.pal").write_text(
            "JASC-PAL\n0100\n16\n" + "".join(f"{r} {g} {b}\n" for r, g, b in colors),
            encoding="ascii")
    (OUT / "metatiles.bin").write_bytes(b"".join(
        struct.pack("<8H", *meta, 0, 0, 0, 0) for meta in selected))
    (OUT / "map-indices.json").write_text(json.dumps(positions), encoding="utf-8")
    print(f"{len(counts)} unique 8x8 tiles; {len(freq)} unique metatiles; "
          f"{approximated} map cells approximated to fit 512 metatiles")
    print(OUT)


if __name__ == "__main__":
    main()
