#!/usr/bin/env python3
"""Add Emerald's Trick House lever to the custom projector tileset."""
from pathlib import Path
import struct

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "data/tilesets/secondary/trick_house_puzzle"
DEST = ROOT / "data/tilesets/secondary/teerth_projector"
MAP = ROOT / "data/layouts/TeerthProjector/map.bin"


def read_palette(path):
    return [tuple(map(int, line.split())) for line in path.read_text().splitlines()[3:19]]


def main():
    # Render both layers, preserving transparency on the upper lever layer.
    source = Image.open(SOURCE / "tiles.png")
    entries = struct.unpack_from("<8H", (SOURCE / "metatiles.bin").read_bytes(), 0x3E * 16)
    rendered = Image.new("RGBA", (16, 16))
    for layer in range(2):
        for q in range(4):
            entry = entries[layer * 4 + q]
            index = (entry & 0x3FF) - 0x200
            tile = source.crop(((index % 16) * 8, (index // 16) * 8,
                                (index % 16) * 8 + 8, (index // 16) * 8 + 8))
            if entry & 0x400:
                tile = tile.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
            if entry & 0x800:
                tile = tile.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
            palette = read_palette(SOURCE / "palettes" / f"{entry >> 12:02}.pal")
            pixels = [(0, 0, 0, 0) if layer and value == 0 else (*palette[value], 255)
                      for value in tile.getdata()]
            tile_rgba = Image.new("RGBA", (8, 8))
            tile_rgba.putdata(pixels)
            rendered.alpha_composite(tile_rgba, ((q % 2) * 8, (q // 2) * 8))

    sheet = Image.open(DEST / "tiles.png")
    tiles = sheet.height // 8 * 16
    metas = bytearray((DEST / "metatiles.bin").read_bytes())
    attrs = bytearray((DEST / "metatile_attributes.bin").read_bytes())
    map_data = bytearray(MAP.read_bytes())
    old = struct.unpack_from("<H", map_data, (5 * 20 + 18) * 2)[0]
    if old & 0x3FF != 0x230:
        raise ValueError("Expected the original button; lever may already be installed")
    if len(metas) // 16 >= 512 or tiles + 4 > 512:
        raise ValueError("Projector tileset has no room for the lever")
    enlarged = Image.new("P", (128, sheet.height + 8))
    enlarged.putpalette(sheet.getpalette())
    enlarged.paste(sheet, (0, 0))
    palettes = [np.array(read_palette(DEST / f"projector_{bank:02}.pal")[1:], dtype=np.int32)
                for bank in range(6, 13)]
    refs = []
    for q in range(4):
        tile = rendered.crop(((q % 2) * 8, (q // 2) * 8,
                              (q % 2) * 8 + 8, (q // 2) * 8 + 8)).convert("RGB")
        pixels = np.asarray(tile, dtype=np.int32).reshape(64, 3)
        best = None
        for bank, palette in enumerate(palettes, 6):
            diff = pixels[:, None, :] - palette[None, :, :]
            dist = (diff * diff * np.array([3, 4, 2])).sum(axis=2)
            indices = dist.argmin(axis=1)
            error = dist[np.arange(64), indices].sum()
            if best is None or error < best[0]:
                best = error, bank, indices
        _, bank, indices = best
        indexed = Image.frombytes("P", (8, 8), (indices + 1).astype(np.uint8).tobytes())
        enlarged.paste(indexed, (((tiles + q) % 16) * 8, ((tiles + q) // 16) * 8))
        refs.append((bank << 12) | (0x200 + tiles + q))
    meta_id = len(metas) // 16
    metas.extend(struct.pack("<8H", *refs, *([0x1000] * 4)))
    old_meta = (old & 0x3FF) - 0x200
    attrs.extend(attrs[old_meta * 2:old_meta * 2 + 2])
    struct.pack_into("<H", map_data, (5 * 20 + 18) * 2, (old & ~0x3FF) | (0x200 + meta_id))
    enlarged.save(DEST / "tiles.png")
    (DEST / "metatiles.bin").write_bytes(metas)
    (DEST / "metatile_attributes.bin").write_bytes(attrs)
    MAP.write_bytes(map_data)
    print(f"Lever metatile: {0x200 + meta_id:#x}; tile count: {tiles + 4}")


if __name__ == "__main__":
    main()
