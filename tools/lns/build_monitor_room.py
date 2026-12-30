#!/usr/bin/env python3
"""Build Rustboro's monitor room from the user's transparent asset sheets.

Normal ROM builds use the checked-in outputs, not the Desktop originals.
"""
import argparse
import hashlib
import json
import struct
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
W, H = 20, 30
PREFIX = "Gemini_Generated_Image_f5cc0986622e46d7"
DEFAULT_SOURCE = Path.home() / "Desktop/Pokemon Late Night Soul/References/Monitor"


def entrance_mat():
    """Reuse the native Emerald house exit-rug pattern, recolored neutral gray."""
    folder = ROOT / "data/tilesets/secondary/generic_building"
    sheet = Image.open(folder / "tiles.png")
    palette = np.array([list(map(int, line.split())) for line in
                        (folder / "palettes/06.pal").read_text().splitlines()[3:19]])
    gray = ((palette[:, 0] * 299 + palette[:, 1] * 587 + palette[:, 2] * 114) // 1000)
    palette = np.repeat(gray[:, None], 3, axis=1).astype(np.uint8)
    metatiles = (folder / "metatiles.bin").read_bytes()
    mat = Image.new("RGBA", (32, 16))
    for side, index in enumerate((0x34C, 0x34D)):
        refs = struct.unpack_from("<8H", metatiles, (index - 512) * 16)
        for i, ref in enumerate(refs[:4]):
            assert ref >> 12 == 6
            tile = (ref & 1023) - 512
            assert tile >= 0
            x, y = tile % 16 * 8, tile // 16 * 8
            image = Image.fromarray(palette[np.asarray(sheet.crop((x, y, x + 8, y + 8)))])
            if ref & 0x400:
                image = image.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
            if ref & 0x800:
                image = image.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
            mat.paste(image, (side * 16 + i % 2 * 8, i // 2 * 8))
    return mat


def build(source, preview_path=None):
    sheets = {}
    for n in range(5):
        suffix = f" ({n})" if n else ""
        sheets[n] = Image.open(source / f"{PREFIX}{suffix}.png").convert("RGBA")

    def sprite(n, box, size):
        im = sheets[n].crop(box)
        bounds = im.getchannel("A").point(lambda a: 255 if a >= 128 else 0).getbbox()
        assert bounds, (n, box)
        im = im.crop(bounds).resize(size, Image.Resampling.LANCZOS)
        im.putalpha(im.getchannel("A").point(lambda a: 255 if a >= 128 else 0))
        return im

    floor = sprite(0, (80, 80, 690, 690), (32, 32))
    wall = sprite(1, (480, 80, 940, 550), (48, 48))
    pillar = sprite(1, (1000, 80, 1250, 550), (16, 48))
    rail = sprite(1, (480, 640, 940, 920), (48, 32))
    gate = sprite(1, (480, 940, 940, 1180), (48, 24))
    mat = entrance_mat()
    camera = sprite(1, (480, 1760, 670, 1960), (16, 16))
    stairs = sprite(0, (740, 750, 1310, 1140), (64, 32))
    vent = sprite(0, (850, 220, 1180, 550), (16, 16))
    hazard = sprite(0, (100, 1250, 660, 1550), (32, 16))
    wire_v = sprite(0, (870, 1650, 1040, 1960), (8, 16))
    wire_h = sprite(0, (100, 1730, 660, 1960), (32, 8))
    wire_corner = sprite(0, (1130, 1630, 1430, 1960), (16, 16))
    rack = sprite(2, (230, 230, 540, 1050), (16, 48))
    terminal = sprite(2, (480, 1240, 800, 1820), (16, 32))
    panel = sprite(2, (1260, 1340, 1550, 1640), (16, 16))
    world = sprite(3, (480, 350, 1560, 1050), (80, 48))
    cctv = sprite(3, (580, 1100, 960, 1460), (24, 24))
    diagnostics = sprite(3, (1090, 1100, 1470, 1460), (24, 24))
    console = sprite(4, (70, 170, 1980, 900), (128, 48))
    desk = sprite(4, (520, 860, 1520, 1310), (64, 32))
    chair = sprite(4, (850, 1380, 1190, 1820), (16, 24))
    drum = sprite(4, (240, 1400, 530, 1820), (16, 24))
    generator = sprite(4, (1370, 1480, 1960, 2048), (32, 40))

    canvas = Image.new("RGBA", (W * 16, H * 16), (0, 0, 0, 255))
    collision = np.ones((H, W), dtype=bool)
    collision[3:H - 1, 1:W - 1] = False
    for y in range(48, H * 16 - 16, 32):
        for x in range(16, W * 16 - 16, 32):
            canvas.alpha_composite(floor, (x, y))
    # Rear wall, inset support pillars, continuous steel perimeter.
    for x in range(16, W * 16 - 16, 48):
        canvas.alpha_composite(wall, (x, 0))
    for x in (16, 288):
        canvas.alpha_composite(pillar, (x, 0))
    draw = ImageDraw.Draw(canvas)
    for x in (0, 312):
        draw.rectangle((x, 0, x + 7, 479), fill=(57, 74, 82))
        draw.line((x + 2, 2, x + 2, 478), fill=(123, 140, 148), width=2)
    draw.rectangle((0, 0, 319, 5), fill=(98, 115, 123))
    draw.rectangle((8, 472, 311, 479), fill=(65, 82, 90))

    placements = []

    def place(name, image, xy, footprint=None):
        canvas.alpha_composite(image, xy)
        if footprint:
            x1, y1, x2, y2 = footprint
            collision[y1:y2, x1:x2] = True
        placements.append({"name": name, "bounds": [*xy, xy[0] + image.width, xy[1] + image.height],
                           "collision": footprint})

    # Screen wall and elevated command deck follow monitor-ref's composition.
    place("world monitor", world, (120, 8))
    for x, screen in ((64, cctv), (88, diagnostics), (208, cctv), (232, diagnostics)):
        for y in (4, 28):
            place("surveillance monitor", screen, (x, y))
    place("left camera", camera, (24, 16))
    place("right camera", camera.transpose(Image.Transpose.FLIP_LEFT_RIGHT), (280, 16))
    place("command console", console, (96, 56), (6, 3, 14, 6))
    # Chair removed so a trainer can stand directly in front of the screens at (9, 6).
    place("command desk", desk, (128, 112), (8, 7, 12, 9))
    for x in (16, 64, 112, 192, 240, 256):
        # A short final section closes the old one-tile gap to the left post.
        if x == 112:
            place("deck railing", rail.crop((32, 0, 48, 32)), (x, 160), (7, 10, 8, 12))
        else:
            place("deck railing", rail, (x, 160), (x // 16, 10, min(x // 16 + 3, 19), 12))
    place("central stairs", stairs, (128, 160))
    collision[10:12, 8:12] = False
    place("power coils", generator, (64, 184), (4, 12, 6, 14))
    for x in (16, 288):
        place("drum", drum, (x, 192), (x // 16, 12, x // 16 + 1, 14))

    # Cable routes lie flat on the floor, not invisible walls.
    for x, y1, y2 in ((48, 13, 27), (112, 12, 24), (208, 12, 25), (272, 16, 28)):
        for y in range(y1, y2):
            place("floor cable", wire_v, (x + 4, y * 16))
    for x, y in ((112, 224), (144, 224), (176, 224), (80, 352), (112, 352), (144, 352)):
        place("floor cable", wire_h, (x, y))
    place("cable elbow", wire_corner, (192, 224))

    rack_banks = [
        (1, 14, 2), (16, 14, 2),
        (5, 14, 3), (11, 14, 3),
        (3, 19, 2), (7, 19, 2), (12, 19, 2), (16, 19, 2),
        (1, 23, 1), (6, 24, 6), (18, 23, 1),
    ]
    for x, y, count in rack_banks:
        for i in range(count):
            place("server rack", rack, ((x + i) * 16, y * 16),
                  (x + i, y, x + i + 1, y + 3))
            place("hazard marking", hazard.crop((0, 12, 16, 16)),
                  ((x + i) * 16, (y + 3) * 16))
    for x in (2, 17):
        place("terminal", terminal, (x * 16, 20 * 16), (x, 20, x + 1, 22))
    for x, y in ((2, 12), (17, 12), (3, 17), (16, 17), (2, 27), (17, 27)):
        place("floor vent", vent, (x * 16, y * 16))
    for x in (1, 18):
        for y in (26, 29):
            place("wall control", panel, (x * 16, y * 16), (x, y, x + 1, y + 1))
    place("left entry gate", gate, (32, 424), (2, 26, 5, 27))
    place("right entry gate", gate, (240, 424), (15, 26, 18, 27))
    # Standard flat exit carpet, not a vertical door drawn into the floor.
    # Both existing exit-warp slots stay on the same walkable bottom row.
    place("gray entrance carpet", mat, (144, 464))
    collision[28:30, 9:11] = False

    # Separate color families preserve cyan screens and small orange/green LEDs.
    groups = [[floor, wall, pillar, rail, stairs, desk, chair, drum, camera, vent, gate],
              [world, cctv, diagnostics, console, terminal, panel],
              [rack], [wire_v, wire_h, wire_corner, generator, hazard]]
    palettes = []
    for group in groups:
        rgba = np.concatenate([np.asarray(im).reshape(-1, 4) for im in group])
        rgb = rgba[rgba[:, 3] >= 128, :3]
        quantized = Image.fromarray(rgb.reshape(1, -1, 3)).quantize(colors=15, dither=Image.Dither.NONE)
        colors = np.array(quantized.getpalette()[:45]).reshape(15, 3)
        palettes.append(((colors >> 3) * 255 // 31).astype(np.uint8))
    palettes.append(np.zeros((15, 3), dtype=np.uint8))
    # Keep the native rug neutral gray rather than mapping it onto blue steel.
    rgb = np.asarray(mat)[:, :, :3].reshape(1, -1, 3)
    quantized = Image.fromarray(rgb).quantize(colors=15, dither=Image.Dither.NONE)
    raw_pal = np.array(quantized.getpalette(), dtype=np.uint8).reshape(-1, 3)
    colors = np.zeros((15, 3), dtype=np.uint8)
    count = min(15, len(raw_pal))
    colors[:count] = raw_pal[:count]
    palettes.append(((colors >> 3) * 255 // 31).astype(np.uint8))
    tiles = [bytes(64), bytes([1] * 64)]
    tile_lookup = {raw: i for i, raw in enumerate(tiles)}
    metas = [(0x4001,) * 4 + (0,) * 4]
    attrs = [0]
    meta_lookup = {}
    grid = []
    pixels = np.asarray(canvas.convert("RGB")).astype(np.int32)
    preview = Image.new("RGB", canvas.size)
    for my in range(H):
        for mx in range(W):
            refs = []
            for dx, dy in ((0, 0), (8, 0), (0, 8), (8, 8)):
                x, y = mx * 16 + dx, my * 16 + dy
                sample = pixels[y:y + 8, x:x + 8].reshape(64, 3)
                choices = []
                for bank, palette in enumerate(palettes):
                    distances = (((sample[:, None, :] - palette.astype(np.int32)) ** 2)
                                 * np.array([3, 4, 2])).sum(axis=2)
                    indices = distances.argmin(axis=1)
                    choices.append((int(distances[np.arange(64), indices].sum()), bank, indices))
                _, bank, indices = min(choices, key=lambda choice: choice[0])
                raw = (indices + 1).astype(np.uint8).tobytes()
                if raw not in tile_lookup:
                    tile_lookup[raw] = len(tiles)
                    tiles.append(raw)
                refs.append((bank << 12) | tile_lookup[raw])
                preview.paste(Image.fromarray(palettes[bank][indices].reshape(8, 8, 3)), (x, y))
            behavior = 0x65 if my == H - 1 and mx in (9, 10) else 0
            key = (*refs, behavior)
            if key not in meta_lookup:
                meta_lookup[key] = len(metas)
                metas.append((*refs, 0, 0, 0, 0))
                attrs.append(behavior)
            grid.append(meta_lookup[key] | 0x3000 | (0xC00 if collision[my, mx] else 0))
    assert len(tiles) <= 1024, f"Tile budget exceeded: {len(tiles)}"
    assert len(metas) <= 512, f"Primary metatile budget exceeded: {len(metas)}"
    for kind, start in (("primary", 0), ("secondary", 512)):
        dest = ROOT / f"data/tilesets/{kind}/monitor_room"
        dest.mkdir(parents=True, exist_ok=True)
        sheet = Image.new("P", (128, 256), 0)
        sheet.putpalette([255, 0, 255] + palettes[0].reshape(-1).tolist() + [0] * 720)
        for i, raw in enumerate(tiles[start:start + 512]):
            sheet.paste(Image.frombytes("P", (8, 8), raw), ((i % 16) * 8, (i // 16) * 8))
        sheet.save(dest / "tiles.png")
        mt, at = (metas, attrs) if kind == "primary" else ([(0,) * 8], [0])
        (dest / "metatiles.bin").write_bytes(b"".join(struct.pack("<8H", *m) for m in mt))
        (dest / "metatile_attributes.bin").write_bytes(struct.pack(f"<{len(at)}H", *at))
        if kind == "primary":
            for i, palette in enumerate(palettes):
                (dest / f"{i:02}.pal").write_text(
                    "JASC-PAL\n0100\n16\n255 0 255\n"
                    + "".join(f"{r} {g} {b}\n" for r, g, b in palette), encoding="ascii")
    layout = ROOT / "data/layouts/RustboroCity_Gym"
    (layout / "map.bin").write_bytes(struct.pack(f"<{len(grid)}H", *grid))
    (layout / "border.bin").write_bytes(struct.pack("<4H", *([0x3C00] * 4)))
    manifest = {"width": W, "height": H, "tile_count": len(tiles), "metatile_count": len(metas),
                "palette_count": len(palettes),
                "entrance_carpet": {"bounds": [144, 464, 176, 480],
                                    "source": "data/tilesets/secondary/generic_building",
                                    "source_metatiles": [0x34C, 0x34D], "recolor": "neutral gray"},
                "entry": [9, 28], "stairs": [8, 10, 12, 12], "rack_banks": rack_banks,
                "placements": placements, "source": "References/Monitor/monitor-ref.jpeg",
                "source_hashes": {p.name: hashlib.sha256(p.read_bytes()).hexdigest()
                                  for p in sorted(source.iterdir()) if p.suffix in (".png", ".jpeg")}}
    (layout / "monitor-assets.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    build_actors(source)
    if preview_path:
        # Approximate normal object anchoring, using the actual indexed sprites.
        # This is an offline asset preview, not an emulator screenshot.
        staging = preview.convert("RGBA")
        room = json.loads((ROOT / "data/maps/RustboroCity_Gym/map.json").read_text(encoding="utf-8"))
        for i, actor in enumerate(room["object_events"]):
            name = "operator" if i == 0 else "guard"
            image = Image.open(ROOT / f"graphics/object_events/pics/people/monitor_{name}.png").convert("RGBA")
            staging.alpha_composite(image, (actor["x"] * 16 + 8 - image.width // 2,
                                           actor["y"] * 16 + 16 - image.height))
        staging.convert("RGB").save(preview_path)
    print(f"Monitor room: {W}x{H}, {len(tiles)} tiles, {len(metas)} metatiles")


def build_actors(source):
    """Static reference staging, with no invented facing/walking frames."""
    reference = Image.open(source / "monitor-ref.jpeg").convert("RGBA")
    specs = [
        ("guard", (926, 371, 972, 458), (14, 26), (16, 32),
         [(930, 379), (937, 374), (957, 374), (967, 378), (970, 387),
          (967, 396), (968, 404), (970, 415), (967, 430), (963, 434),
          (965, 447), (967, 452), (963, 455), (956, 453), (951, 443),
          (946, 443), (941, 454), (933, 455), (930, 452), (933, 446),
          (934, 433), (930, 427), (927, 418), (929, 406), (933, 398),
          (928, 391)]),
        ("operator", (1118, 355, 1183, 460), (20, 32), (32, 32),
         [(1124, 378), (1133, 362), (1150, 358), (1168, 364), (1177, 378),
          (1178, 393), (1171, 406), (1177, 418), (1176, 435),
          (1181, 451), (1181, 457), (1120, 457), (1120, 450),
          (1125, 435), (1123, 418), (1129, 405), (1122, 391)]),
    ]
    frames = []
    for name, box, size, frame_size, polygon in specs:
        im = reference.crop(box)
        mask = Image.new("L", im.size)
        ImageDraw.Draw(mask).polygon([(x - box[0], y - box[1]) for x, y in polygon], fill=255)
        im.putalpha(mask)
        im = im.resize(size, Image.Resampling.LANCZOS)
        im.putalpha(im.getchannel("A").point(lambda a: 255 if a >= 128 else 0))
        frame = Image.new("RGBA", frame_size)
        frame.alpha_composite(im, ((frame.width - im.width) // 2, frame.height - im.height))
        frames.append((name, frame))
    visible = np.concatenate([np.asarray(im).reshape(-1, 4) for _, im in frames])
    rgb = visible[visible[:, 3] >= 128, :3]
    q = Image.fromarray(rgb.reshape(1, -1, 3)).quantize(colors=15, dither=Image.Dither.NONE)
    palette = ((np.array(q.getpalette()[:45]).reshape(15, 3) >> 3) * 255 // 31).astype(np.uint8)
    dest = ROOT / "graphics/object_events/pics/people"
    for name, im in frames:
        rgba = np.asarray(im)
        distances = ((rgba[:, :, None, :3].astype(int) - palette.astype(int)) ** 2).sum(axis=3)
        indices = (distances.argmin(axis=2) + 1).astype(np.uint8)
        indices[rgba[:, :, 3] < 128] = 0
        indexed = Image.fromarray(indices).convert("P")
        indexed.putpalette([255, 0, 255] + palette.reshape(-1).tolist() + [0] * 720)
        indexed.save(dest / f"monitor_{name}.png", transparency=0)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, default=DEFAULT_SOURCE)
    parser.add_argument("--preview", type=Path)
    args = parser.parse_args()
    build(args.source, args.preview)


if __name__ == "__main__":
    main()
