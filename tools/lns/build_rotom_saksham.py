#!/usr/bin/env python3
"""Convert the user's Rotom Saksham art to native battle, back and menu-icon assets.

Source: ``Desktop/Pokemon Late Night Soul/rotom_saksham.webp`` (single RGBA image).
Outputs (all indexed PNGs in ``graphics/pokemon/rotom/saksham``):
  anim_front.png  64x128, two stacked 64x64 idle frames (1 px hover bob)
  back.png        64x64, back view derived from the same art
  normal.pal      JASC-PAL 16-entry shared palette (index 0 transparent)
  icon.png        32x64, two stacked 32x32 menu-icon frames for icon palette 0
"""
from pathlib import Path
import hashlib
import json
import os
import numpy as np
from PIL import Image, ImageFilter

ROOT = Path(__file__).resolve().parents[2]
DEFAULT_SOURCE = Path.home() / "Desktop/Pokemon Late Night Soul" / "rotom_saksham.webp"
TARGET = ROOT / "graphics" / "pokemon" / "rotom" / "saksham"
MANIFEST = ROOT / "docs" / "rotom-saksham-assets.json"

FRAME = 64
FRONT_HEIGHT = 62
ALPHA_THRESHOLD = 112

# Shared 16-color native palette for the front, back and palette file.
# Index 0 stays transparent; every channel is a GBA 5-bit value.
PALETTE = [
    (0, 0, 0),          # 0 transparent
    (16, 16, 24),       # 1 outline
    (48, 32, 32),       # 2 deep brown shadow
    (88, 40, 32),       # 3 dark brown
    (136, 72, 48),      # 4 helmet brown
    (176, 112, 72),     # 5 light brown
    (208, 64, 24),      # 6 dark orange
    (248, 104, 48),     # 7 orange hair / plasma plume
    (248, 152, 72),     # 8 light orange
    (248, 208, 144),    # 9 skin
    (216, 168, 112),    # 10 skin shadow
    (16, 96, 160),      # 11 dark cyan
    (40, 144, 192),     # 12 mid cyan
    (88, 232, 232),     # 13 bright cyan
    (184, 200, 208),    # 14 light grey / shine
    (240, 248, 248),    # 15 white
]

# graphics/pokemon/icon_palettes/pal0.pal (iconPalIndex 0, shared with Rotom).
ICON_PALETTE = [
    (98, 156, 131), (131, 131, 115), (189, 189, 189), (255, 255, 255),
    (189, 164, 65), (246, 246, 41), (213, 98, 65), (246, 148, 41),
    (139, 123, 255), (98, 74, 205), (238, 115, 156), (255, 180, 164),
    (164, 197, 255), (106, 172, 156), (98, 98, 90), (65, 65, 65),
]

# Role palette index (1..15) -> icon palette 0 index (1..15).
ICON_ROLE_MAP = [15, 14, 14, 4, 4, 6, 7, 7, 11, 7, 9, 8, 3, 2, 3]

ICON_SIZE = (26, 30)
ICON_FRAME = 32

# Back-view construction: replace the face with helmet texture reflected
# across the dome's equator, so the back reads as Saksham's helmet from behind.
BACK_ELLIPSE = (363.0, 575.0, 252.0, 178.0)  # cx, cy, rx, ry in source crop
BACK_REFLECT_Y = 880.0
BACK_SAMPLE_Y = (250, 420)
BACK_RING_PIXELS = 12.0


def source_bounds(path):
    alpha = np.asarray(Image.open(path).convert("RGBA").getchannel("A"))
    ys, xs = np.where(alpha > 128)
    return [int(xs.min()), int(ys.min()), int(xs.max()) + 1, int(ys.max()) + 1]


def crop_source(source):
    image = Image.open(source).convert("RGBA")
    left, top, right, bottom = source_bounds(source)
    return image.crop((left, top, right, bottom))


def downscale(art, size):
    reduced = art.resize(size, Image.Resampling.LANCZOS)
    rgb = reduced.convert("RGB").filter(
        ImageFilter.UnsharpMask(radius=0.6, percent=90, threshold=2))
    alpha = np.asarray(reduced.getchannel("A"))
    rgba = np.asarray(rgb.convert("RGBA")).copy()
    rgba[:, :, 3] = np.where(alpha >= ALPHA_THRESHOLD, 255, 0)
    return rgba


def quantize(rgba, palette=PALETTE):
    colors = np.array(palette[1:], dtype=np.int32)
    rgb = rgba[:, :, :3].astype(np.int32)
    distances = ((rgb[:, :, None, :] - colors[None, None, :, :]) ** 2).sum(3)
    indices = (distances.argmin(2) + 1).astype(np.uint8)
    indices[rgba[:, :, 3] == 0] = 0
    return indices


def fit_frame(art, target_h=FRONT_HEIGHT, canvas=FRAME, bottom=FRAME - 1):
    scale = min(canvas / art.width, target_h / art.height)
    size = (max(1, round(art.width * scale)), max(1, round(art.height * scale)))
    indices = quantize(downscale(art, size))
    frame = np.zeros((canvas, canvas), dtype=np.uint8)
    x = (canvas - size[0]) // 2
    y = bottom - size[1]
    frame[y:y + size[1], x:x + size[0]] = indices
    return frame


def bounce(frame, dy):
    if dy == 0:
        return frame
    out = np.zeros_like(frame)
    if dy < 0:
        out[:dy] = frame[-dy:]
    else:
        out[dy:] = frame[:-dy]
    return out


def make_back_source(crop):
    rgba = np.asarray(crop).copy()
    height, width = rgba.shape[:2]
    cx, cy, rx, ry = BACK_ELLIPSE
    yy, xx = np.mgrid[0:height, 0:width]
    norm = ((xx - cx) / rx) ** 2 + ((yy - cy) / ry) ** 2
    inside = norm <= 1.0
    ysrc = np.clip(BACK_REFLECT_Y - yy, *BACK_SAMPLE_Y).astype(np.int32)
    fill = rgba[ysrc, xx]
    fill[..., 3] = 255
    rgba[inside] = fill[inside]
    ring = inside & (norm >= (1.0 - BACK_RING_PIXELS / rx) ** 2)
    rgba[ring] = (24, 24, 24, 255)
    rgba[:, :, 3] = np.asarray(crop)[:, :, 3]
    return Image.fromarray(rgba)


def build_icon(crop):
    reduced = crop.resize(ICON_SIZE, Image.Resampling.LANCZOS)
    rgb = reduced.convert("RGB").filter(
        ImageFilter.UnsharpMask(radius=0.5, percent=80, threshold=2))
    alpha = np.asarray(reduced.getchannel("A"))
    rgba = np.asarray(rgb.convert("RGBA")).copy()
    rgba[:, :, 3] = np.where(alpha >= ALPHA_THRESHOLD, 255, 0)
    roles = quantize(rgba)
    mapped = np.zeros_like(roles)
    for role in range(1, 16):
        mapped[roles == role] = ICON_ROLE_MAP[role - 1]
    frames = []
    for bottom in (31, 30):  # two-frame 1 px hover bob
        tile = np.zeros((ICON_FRAME, ICON_FRAME), dtype=np.uint8)
        x = (ICON_FRAME - ICON_SIZE[0]) // 2
        y = bottom - ICON_SIZE[1]
        tile[y:y + ICON_SIZE[1], x:x + ICON_SIZE[0]] = mapped
        frames.append(tile)
    return np.concatenate(frames, axis=0)


def indexed_image(indices, palette):
    image = Image.fromarray(indices)
    flat = [channel for color in palette for channel in color]
    image.putpalette(flat + [0] * (768 - len(flat)))
    return image


def write_pal(path, palette):
    path.write_text(
        "JASC-PAL\n0100\n16\n"
        + "\n".join(" ".join(map(str, color)) for color in palette)
        + "\n",
        encoding="ascii",
    )


def build(source=DEFAULT_SOURCE):
    source = Path(source)
    crop = crop_source(source)
    front = fit_frame(crop)
    front_frames = np.concatenate([front, bounce(front, -1)], axis=0)
    back = fit_frame(make_back_source(crop))
    icon = build_icon(crop)

    TARGET.mkdir(parents=True, exist_ok=True)
    for name, indices, palette, transparency in (
        ("anim_front.png", front_frames, PALETTE, 0),
        ("back.png", back, PALETTE, 0),
        ("icon.png", icon, ICON_PALETTE, None),
    ):
        image = indexed_image(indices, palette)
        if transparency is not None:
            image.info["transparency"] = transparency
        image.save(TARGET / name, transparency=transparency)
    write_pal(TARGET / "normal.pal", PALETTE)

    ys, xs = np.where(front != 0)
    bys, bxs = np.where(back != 0)
    manifest = {
        "source": str(source),
        "sources": {source.name: hashlib.sha256(source.read_bytes()).hexdigest()},
        "size": [FRAME, FRAME],
        "palette_entries": len(PALETTE),
        "transparent_index": 0,
        "palette": PALETTE,
        "icon": {
            "file": "icon.png",
            "size": [ICON_FRAME, ICON_FRAME * 2],
            "icon_pal_index": 0,
            "icon_palette": ICON_PALETTE,
            "role_map": ICON_ROLE_MAP,
            "frames": 2,
            "hover_pixels": 1,
        },
        "front_framing": {
            "source_opaque_bbox": source_bounds(source),
            "front_height": FRONT_HEIGHT,
            "bbox": [int(xs.min()), int(ys.min()), int(xs.max()) + 1, int(ys.max()) + 1],
            "frames": 2,
            "hover_pixels": 1,
        },
        "back_framing": {
            "derived_from_front": True,
            "ellipse": list(BACK_ELLIPSE),
            "reflect_y": BACK_REFLECT_Y,
            "sample_y": list(BACK_SAMPLE_Y),
            "ring_pixels": BACK_RING_PIXELS,
            "bbox": [int(bxs.min()), int(bys.min()), int(bxs.max()) + 1, int(bys.max()) + 1],
        },
        "conversion": {
            "resize": "lanczos",
            "edge_sharpen_percent": 90,
            "alpha_threshold": ALPHA_THRESHOLD,
            "palette": "role-based-brown-orange-cyan-skin-white",
            "dither": False,
        },
        "outputs": {
            name: hashlib.sha256((TARGET / name).read_bytes()).hexdigest()
            for name in ("anim_front.png", "back.png", "normal.pal", "icon.png")
        },
    }
    MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return manifest


def main():
    source = Path(os.environ.get("ROTOM_SAKSHAM_SOURCE", DEFAULT_SOURCE))
    build(source)
    print("Rotom Saksham: 64x128 front (2 frames), 64x64 back, 32x64 icon, shared 16-color palette.")


if __name__ == "__main__":
    main()
