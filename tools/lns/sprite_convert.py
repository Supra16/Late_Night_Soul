#!/usr/bin/env python3
"""Late Night Soul sprite converter (Python standard library only).

Turns image-generator art into GBA-ready indexed PNGs:
  front    -> 64x64 trainer front pic        (graphics/trainers/front_pics/)
  overworld-> 48x32 sheet of three 16x32 frames: down, up, left
              (graphics/object_events/pics/people/)
Both are 4-bit, max 16 colors, index 0 = magenta (transparent).

Usage:
  python3 tools/lns/sprite_convert.py front     IN.png OUT.png [--preview P.png]
  python3 tools/lns/sprite_convert.py overworld IN.png OUT.png [--preview P.png]
  python3 tools/lns/sprite_convert.py upscale   IN.png OUT.png --scale 8

Input: PNG (convert JPEG/WEBP first: `sips -s format png in.jpg --out in.png`).
The background must be a solid colour (magenta is best) or transparent.
For overworld input, the three poses must sit side by side, left to right.
If the side pose faces right, add --flip-side (the game wants it facing left).
"""
import argparse
import struct
import sys
import zlib

MAGENTA = (255, 0, 255)


# ------------------------------------------------------------------ PNG I/O

def read_png(path):
    """Returns (width, height, rows) with rows of (r, g, b, a) tuples."""
    data = open(path, 'rb').read()
    if data[:8] != b'\x89PNG\r\n\x1a\n':
        sys.exit(f'{path}: not a PNG (convert it with sips -s format png)')
    i, idat, plte, trns = 8, b'', None, None
    while i < len(data):
        n, kind = struct.unpack('>I4s', data[i:i + 8])
        chunk = data[i + 8:i + 8 + n]
        i += 12 + n
        if kind == b'IHDR':
            w, h, depth, ctype, _, _, interlace = struct.unpack('>IIBBBBB', chunk)
        elif kind == b'PLTE':
            plte = [tuple(chunk[j:j + 3]) for j in range(0, n, 3)]
        elif kind == b'tRNS':
            trns = chunk
        elif kind == b'IDAT':
            idat += chunk
    if interlace:
        sys.exit(f'{path}: interlaced PNGs are not supported; re-save without interlacing')
    channels = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[ctype]
    if depth == 16:
        sys.exit(f'{path}: 16-bit PNGs are not supported; re-save as 8-bit')
    bpp = max(1, channels * depth // 8)
    stride = (w * channels * depth + 7) // 8
    raw = zlib.decompress(idat)
    prev = bytearray(stride)
    rows, pos = [], 0
    for _ in range(h):
        f = raw[pos]
        cur = bytearray(raw[pos + 1:pos + 1 + stride])
        pos += 1 + stride
        for x in range(stride):
            a = cur[x - bpp] if x >= bpp else 0
            b = prev[x]
            c = prev[x - bpp] if x >= bpp else 0
            if f == 1:
                cur[x] = (cur[x] + a) & 255
            elif f == 2:
                cur[x] = (cur[x] + b) & 255
            elif f == 3:
                cur[x] = (cur[x] + (a + b) // 2) & 255
            elif f == 4:
                pa, pb, pc = abs(b - c), abs(a - c), abs(a + b - 2 * c)
                cur[x] = (cur[x] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        if depth < 8:
            per = 8 // depth
            mask = (1 << depth) - 1
            vals = [(byte >> (8 - depth * (k + 1))) & mask for byte in cur for k in range(per)][:w * channels]
        else:
            vals = list(cur)
        row = []
        for x in range(w):
            if ctype == 3:
                idx = vals[x]
                alpha = trns[idx] if trns and idx < len(trns) else 255
                row.append(plte[idx] + (alpha,))
            elif ctype == 0:
                v = vals[x]
                row.append((v, v, v, 255))
            elif ctype == 4:
                v, al = vals[2 * x], vals[2 * x + 1]
                row.append((v, v, v, al))
            elif ctype == 2:
                row.append(tuple(vals[3 * x:3 * x + 3]) + (255,))
            else:
                row.append(tuple(vals[4 * x:4 * x + 4]))
        rows.append(row)
        prev = cur
    return w, h, rows


def _chunk(kind, body):
    return struct.pack('>I', len(body)) + kind + body + struct.pack('>I', zlib.crc32(kind + body) & 0xffffffff)


def write_indexed4(path, pixels, palette):
    """pixels: rows of palette indices (0-15). palette: list of 16 RGB tuples."""
    h, w = len(pixels), len(pixels[0])
    raw = b''.join(b'\0' + bytes((r[x] << 4) | (r[x + 1] if x + 1 < w else 0) for x in range(0, w, 2)) for r in pixels)
    plte = b''.join(bytes(c) for c in palette)
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + _chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 4, 3, 0, 0, 0))
                           + _chunk(b'PLTE', plte) + _chunk(b'IDAT', zlib.compress(raw, 9)) + _chunk(b'IEND', b''))


def write_rgb(path, rows):
    h, w = len(rows), len(rows[0])
    raw = b''.join(b'\0' + bytes(v for px in r for v in px[:3]) for r in rows)
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + _chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0))
                           + _chunk(b'IDAT', zlib.compress(raw, 9)) + _chunk(b'IEND', b''))


# ------------------------------------------------------------------ background & cropping

def background_mask(w, h, rows):
    """True where the pixel is background: transparent, magenta-ish, or the corner colour."""
    corners = [rows[0][0], rows[0][w - 1], rows[h - 1][0], rows[h - 1][w - 1]]
    opaque_corners = [c for c in corners if c[3] >= 128]
    ref = max(set(opaque_corners), key=opaque_corners.count) if opaque_corners else None

    def is_bg(p):
        r, g, b, a = p
        if a < 128:
            return True
        if r > 170 and b > 170 and g < 110:  # magenta-ish
            return True
        if r > 100 and b > 100 and g < (50 if FLOOD else 90) and abs(r - b) < 70:  # darker magenta/purple, e.g. a drawn ground line
            return True
        if ref is not None and abs(r - ref[0]) + abs(g - ref[1]) + abs(b - ref[2]) < 60:
            return True
        return False
    mask = [[is_bg(p) for p in row] for row in rows]
    if FLOOD:
        mask = flood_from_edges(w, h, rows, mask)
    return mask


FLOOD = False  # set by --flood


def flood_from_edges(w, h, rows, mask):
    """Keep only background pixels connected to the image border, plus pure magenta
    anywhere (gaps between limbs). With --flood the darker-magenta rule also needs a
    green channel under 50. Both stop purple clothing from being keyed out."""
    out = [[False] * w for _ in range(h)]
    stack = [(x, y) for x in range(w) for y in (0, h - 1)] + [(x, y) for y in range(h) for x in (0, w - 1)]
    while stack:
        x, y = stack.pop()
        if out[y][x] or not mask[y][x]:
            continue
        out[y][x] = True
        for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= nx < w and 0 <= ny < h and not out[ny][nx] and mask[ny][nx]:
                stack.append((nx, ny))
    for y in range(h):
        for x in range(w):
            r, g, b, a = rows[y][x]
            if a < 128 or (r > 200 and b > 200 and g < 70):
                out[y][x] = True
    return out


def bbox(mask, x0=0, x1=None, density=0.08):
    """Bounding box of the drawing. Rows/columns with less than `density` of the busiest
    row/column are ignored, so stray specks from the generator don't stretch the box."""
    h = len(mask)
    x1 = len(mask[0]) if x1 is None else x1
    cols = [sum(1 for y in range(h) if not mask[y][x]) for x in range(x0, x1)]
    rows = [sum(1 for x in range(x0, x1) if not mask[y][x]) for y in range(h)]
    if not any(cols):
        sys.exit('no non-background pixels found; is the background a solid colour?')
    ckeep = [i for i, c in enumerate(cols) if c >= density * max(cols)]
    rkeep = [i for i, r in enumerate(rows) if r >= density * max(rows)]
    return x0 + ckeep[0], rkeep[0], x0 + ckeep[-1] + 1, rkeep[-1] + 1


def downscale(rows, mask, box, tw, th, scale=None):
    """Fit box into tw x th (keep aspect, bottom-aligned, centred). Returns rows of RGB or None (transparent).
    Pass scale to force the same source-pixels-per-target-pixel across several frames."""
    bx0, by0, bx1, by1 = box
    bw, bh = bx1 - bx0, by1 - by0
    if scale is None:
        scale = max(bw / tw, bh / th)
    ow, oh = max(1, round(bw / scale)), max(1, round(bh / scale))
    ox, oy = (tw - ow) // 2, th - oh
    out = [[None] * tw for _ in range(th)]
    for ty in range(oh):
        for tx in range(ow):
            sx0 = bx0 + int(tx * scale)
            sx1 = max(sx0 + 1, bx0 + int((tx + 1) * scale))
            sy0 = by0 + int(ty * scale)
            sy1 = max(sy0 + 1, by0 + int((ty + 1) * scale))
            fg, total = [], 0
            for y in range(sy0, min(sy1, by1)):
                for x in range(sx0, min(sx1, bx1)):
                    total += 1
                    if not mask[y][x]:
                        fg.append(rows[y][x])
            if total and len(fg) * 2 >= total:
                # Most common colour in the block (bucketed), not the mean: keeps outlines and eyes crisp.
                buckets = {}
                for p in fg:
                    buckets.setdefault((p[0] >> 4, p[1] >> 4, p[2] >> 4), []).append(p)
                best = max(buckets.values(), key=len)
                n = len(best)
                out[oy + ty][ox + tx] = (sum(p[0] for p in best) // n, sum(p[1] for p in best) // n, sum(p[2] for p in best) // n)
    return out


# ------------------------------------------------------------------ quantisation (median cut)

def median_cut(colors, k):
    boxes = [colors]
    while len(boxes) < k:
        boxes.sort(key=lambda b: max(max(c[i] for c in b) - min(c[i] for c in b) for i in range(3)) if len(b) > 1 else -1, reverse=True)
        b = boxes.pop(0)
        if len(b) < 2:
            boxes.append(b)
            break
        ch = max(range(3), key=lambda i: max(c[i] for c in b) - min(c[i] for c in b))
        b.sort(key=lambda c: c[ch])
        mid = len(b) // 2
        boxes += [b[:mid], b[mid:]]
    pal = []
    for b in boxes:
        n = len(b)
        pal.append((sum(c[0] for c in b) // n, sum(c[1] for c in b) // n, sum(c[2] for c in b) // n))
    return pal


def to_gba(c):
    """Snap to the GBA's 15-bit colour grid so the PNG shows what the console shows."""
    return tuple((v >> 3) << 3 for v in c)


def quantize(frames, max_colors=15):
    colors = [to_gba(p) for fr in frames for row in fr for p in row if p is not None]
    if not colors:
        sys.exit('nothing left after removing the background')
    counts = {}
    for c in colors:
        counts[c] = counts.get(c, 0) + 1
    # Median cut over distinct colours (so small details like eyes keep their own entry),
    # then a few weighted k-means passes to fit the palette to the actual pixels.
    pal = median_cut(list(counts), max_colors)
    for _ in range(6):
        sums = [[0, 0, 0, 0] for _ in pal]
        for c, n in counts.items():
            i = min(range(len(pal)), key=lambda k: sum((c[j] - pal[k][j]) ** 2 for j in range(3)))
            s_ = sums[i]
            s_[0] += c[0] * n; s_[1] += c[1] * n; s_[2] += c[2] * n; s_[3] += n
        pal = [(s_[0] // s_[3], s_[1] // s_[3], s_[2] // s_[3]) if s_[3] else pal[k] for k, s_ in enumerate(sums)]
    pal = sorted({to_gba(c) for c in pal}, key=lambda c: sum(c))
    palette = [MAGENTA] + pal + [(0, 0, 0)] * (15 - len(pal))

    def nearest(p):
        return 1 + min(range(len(pal)), key=lambda i: sum((p[j] - pal[i][j]) ** 2 for j in range(3)))
    cache = {}
    out = []
    for fr in frames:
        out.append([[0 if p is None else cache.setdefault(p, nearest(p)) for p in row] for row in fr])
    return out, palette


# ------------------------------------------------------------------ modes

def preview(path, pixels, palette, k=6):
    rows = [[palette[i] for i in row for _ in range(k)] for row in pixels for _ in range(k)]
    write_rgb(path, rows)


def convert_front(src, dst, prev):
    w, h, rows = read_png(src)
    mask = background_mask(w, h, rows)
    frame = downscale(rows, mask, bbox(mask), 64, 64)
    (pix,), palette = quantize([frame])
    write_indexed4(dst, pix, palette)
    if prev:
        preview(prev, pix, palette)
    return pix, palette


def pose_columns(mask, w, h, poses=3):
    """Column ranges of the poses, found by the empty gaps between them (not fixed thirds,
    since generators often pack poses unevenly). Falls back to thirds."""
    cols = [sum(1 for y in range(h) if not mask[y][x]) for x in range(w)]
    busy = max(cols) * 0.02
    runs, start = [], None
    for x, c in enumerate(cols + [0]):
        if c > busy and start is None:
            start = x
        elif c <= busy and start is not None:
            runs.append([start, x])
            start = None
    merged = []  # join runs split by hairline gaps (under 1% of the width)
    for r in runs:
        if merged and r[0] - merged[-1][1] < w * 0.01:
            merged[-1][1] = r[1]
        else:
            merged.append(r)
    big = sorted(sorted(merged, key=lambda r: r[1] - r[0], reverse=True)[:poses])
    if len(big) == poses:
        return [(a, b) for a, b in big]
    print(f'warning: found {len(merged)} poses, expected {poses}; splitting into equal thirds')
    return [(k * w // poses, (k + 1) * w // poses) for k in range(poses)]


def convert_overworld(src, dst, prev, flip_side=False):
    w, h, rows = read_png(src)
    mask = background_mask(w, h, rows)
    # Three poses side by side (down, up, left), all at one shared scale so they match in size.
    boxes = [bbox(mask, a, b) for a, b in pose_columns(mask, w, h)]
    scale = max(max((b[2] - b[0]) / 14, (b[3] - b[1]) / 31) for b in boxes)  # 1 px side margins, like stock NPCs
    frames = [downscale(rows, mask, b, 16, 32, scale) for b in boxes]
    if flip_side:  # the game expects the side pose facing left; it mirrors it for walking right
        frames[2] = [list(reversed(r)) for r in frames[2]]
    pix_frames, palette = quantize(frames)
    sheet = [sum((pf[y] for pf in pix_frames), []) for y in range(32)]
    write_indexed4(dst, sheet, palette)
    if prev:
        preview(prev, sheet, palette)
    return sheet, palette


def upscale(src, dst, k):
    w, h, rows = read_png(src)
    out = [[(MAGENTA if p[3] < 128 else p[:3]) for p in row for _ in range(k)] for row in rows for _ in range(k)]
    write_rgb(dst, out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mode', choices=['front', 'overworld', 'upscale'])
    ap.add_argument('src')
    ap.add_argument('dst')
    ap.add_argument('--preview')
    ap.add_argument('--scale', type=int, default=8)
    ap.add_argument('--flip-side', action='store_true', help='overworld: mirror the third pose (use when it faces right)')
    ap.add_argument('--flood', action='store_true',
                    help='only treat magenta-ish pixels as background when they touch the border '
                         '(use when the character wears purple or pink)')
    a = ap.parse_args()
    global FLOOD
    FLOOD = a.flood
    if a.mode == 'upscale':
        upscale(a.src, a.dst, a.scale)
        print(f'wrote {a.dst}')
        return
    if a.mode == 'front':
        pix, pal = convert_front(a.src, a.dst, a.preview)
    else:
        pix, pal = convert_overworld(a.src, a.dst, a.preview, a.flip_side)
    used = len({i for row in pix for i in row if i})
    print(f'wrote {a.dst}: {len(pix[0])}x{len(pix)}, {used} colours + transparent')


if __name__ == '__main__':
    main()
