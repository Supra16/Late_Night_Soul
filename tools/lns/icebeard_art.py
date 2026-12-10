#!/usr/bin/env python3
"""Late Night Soul: build ICEBEARD's icon (32x64, icon palette 3) and overworld sheet (192x32:
down, down bobbed 1 px, up, up, left, left) from the Gemini art in art/gen/raw. Needs Pillow.
usage: icebeard_art.py art/gen/raw/icebeard_icon.png art/gen/raw/icebeard_overworld.png . OUTDIR
Figure x-ranges in the overworld art are hand-picked (#2 and #3 are smeared and skipped).
tools/lns/glaciarr_art.py imports the helpers below."""
import sys
from collections import deque
from PIL import Image

def haze_amount(p):
    """How much magenta is mixed into a pixel, assuming the bear under it is white/blue (r ~ 0.9 g)."""
    r, g, b = p
    return max(0.0, min(0.95, (r - 0.9 * g) / 255))

def is_bg(p):
    r, g, b = p
    return (g < 45 and r > 150 and b > 180) or haze_amount(p) > 0.62

def unmix(p):
    """Undo the magenta haze over the bear: solve p = a*magenta + (1-a)*bear for the bear color."""
    r, g, b = p
    a = haze_amount(p)
    if r <= g + 10 or a <= 0:
        return p
    G = min(255, round(g / (1 - a)))
    B = min(255, max(0, round((b - 255 * a) / (1 - a))))
    return (min(255, round(0.9 * G)), G, max(B, G))

def figure(im, box):
    """Crop, key out the background, keep the biggest blob, neutralize haze tint inside it."""
    c = im.crop(box)
    w, h = c.size
    px = c.load()
    bg = [[is_bg(px[x, y]) for x in range(w)] for y in range(h)]
    # Outside = background reachable from the crop border.
    out = [[False] * w for _ in range(h)]
    q = deque((x, y) for x in range(w) for y in (0, h - 1)) 
    q.extend((x, y) for y in range(h) for x in (0, w - 1))
    while q:
        x, y = q.popleft()
        if 0 <= x < w and 0 <= y < h and not out[y][x] and bg[y][x]:
            out[y][x] = True
            q.extend(((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
    # Biggest connected figure blob.
    seen = [[False] * w for _ in range(h)]
    best = []
    for sy in range(h):
        for sx in range(w):
            if out[sy][sx] or seen[sy][sx]:
                continue
            blob = []; q = deque([(sx, sy)]); seen[sy][sx] = True
            while q:
                x, y = q.popleft(); blob.append((x, y))
                for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if 0 <= nx < w and 0 <= ny < h and not out[ny][nx] and not seen[ny][nx]:
                        seen[ny][nx] = True; q.append((nx, ny))
            if len(blob) > len(best):
                best = blob
    rgba = Image.new('RGBA', (w, h), (0, 0, 0, 0)); rp = rgba.load()
    for x, y in best:
        rp[x, y] = unmix(px[x, y]) + (255,)
    return rgba.crop(rgba.getbbox())

def shrink(fig, scale):
    w, h = fig.size
    nw, nh = max(1, round(w * scale)), max(1, round(h * scale))
    # Premultiplied box filter so the transparent background never bleeds into colors.
    pre = Image.new('RGBA', fig.size); pp = pre.load(); fp = fig.load()
    for y in range(h):
        for x in range(w):
            r, g, b, a = fp[x, y]
            pp[x, y] = (r * a // 255, g * a // 255, b * a // 255, a)
    small = pre.resize((nw, nh), Image.BOX)
    sp = small.load()
    for y in range(nh):
        for x in range(nw):
            r, g, b, a = sp[x, y]
            sp[x, y] = (r * 255 // a, g * 255 // a, b * 255 // a, 255) if a >= 128 else (0, 0, 0, 0)
    return small

def place(small, bottom, size=32):
    cell = Image.new('RGBA', (size, size), (0, 0, 0, 0))
    w, h = small.size
    cell.alpha_composite(small, ((size - w) // 2, bottom - h))
    return cell

def outline(cell, dark):
    """Darken the figure's edge pixels so the silhouette reads at GBA scale."""
    p = cell.load(); w, h = cell.size
    edge = []
    for y in range(h):
        for x in range(w):
            if p[x, y][3] == 0:
                continue
            for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if not (0 <= nx < w and 0 <= ny < h) or p[nx, ny][3] == 0:
                    edge.append((x, y)); break
    for x, y in edge:
        p[x, y] = dark + (255,)
    return cell

def nearest(c, pal):
    return min(range(len(pal)), key=lambda i: sum((c[k] - pal[i][k]) ** 2 for k in range(3)))

def read_pal(path):
    lines = open(path).read().split('\n')[3:19]
    return [tuple(int(v) for v in ln.split()[:3]) for ln in lines]

def write_pal(path, cols):
    open(path, 'w', newline='').write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in cols))

def by_lum(bands):
    """Index chooser that maps a pixel by brightness alone: [(min_luma, index), ...] brightest first."""
    def pick(c):
        L = 0.3 * c[0] + 0.59 * c[1] + 0.11 * c[2]
        for lo, i in bands:
            if L >= lo:
                return i
        return bands[-1][1]
    return pick

def to_indexed(cells, pal, allowed, transparent_index=0, chooser=None):
    """Stack RGBA cells horizontally into one indexed image using the given palette slots."""
    w = sum(c.size[0] for c in cells); h = cells[0].size[1]
    out = Image.new('P', (w, h), transparent_index)
    flat = []
    for c in pal: flat += list(c)
    out.putpalette(flat[:48])
    op = out.load(); x0 = 0
    for c in cells:
        cp = c.load()
        for y in range(c.size[1]):
            for x in range(c.size[0]):
                r, g, b, a = cp[x, y]
                if a and (r, g, b) in pal[1:]:
                    op[x0 + x, y] = pal.index((r, g, b), 1)   # exact palette color (the outline)
                elif a and chooser:
                    op[x0 + x, y] = chooser((r, g, b))
                elif a:
                    op[x0 + x, y] = allowed[nearest((r, g, b), [pal[i] for i in allowed])]
        x0 += c.size[0]
    return out

def preview(img, path, k=8):
    img.convert('RGBA').resize((img.size[0] * k, img.size[1] * k), Image.NEAREST).save(path)

def main():
    ICON_SRC, OW_SRC, REPO, OUT = sys.argv[1:5]
    # ---------------------------------------------------------------- icon
    icon_src = Image.open(ICON_SRC).convert('RGB')
    icon_figs = [figure(icon_src, (60, 0, 1456, icon_src.size[1])), figure(icon_src, (1456, 0, icon_src.size[0], icon_src.size[1]))]
    s = min(28 / max(f.size[1] for f in icon_figs), 30 / max(f.size[0] for f in icon_figs))
    pal3 = read_pal(f'{REPO}/graphics/pokemon/icon_palettes/pal3.pal')
    ICON_OK = [3, 4, 5, 6]   # white and the three blues inside; index 15 (dark) only on the outline
    icon_cells = [outline(place(shrink(f, s), 31), pal3[15]) for f in icon_figs]
    icon_strip = to_indexed(icon_cells, pal3, ICON_OK, chooser=by_lum([(200, 3), (150, 6), (100, 5), (0, 4)]))          # 64x32, two frames side by side
    icon = Image.new('P', (32, 64), 0); icon.putpalette(icon_strip.getpalette()[:48])
    icon.paste(icon_strip.crop((0, 0, 32, 32)), (0, 0)); icon.paste(icon_strip.crop((32, 0, 64, 32)), (0, 32))
    icon.save(f'{OUT}/icon.png', bits=4)
    print('icon scale', s, [c.getbbox() for c in icon_cells])

    # ---------------------------------------------------------------- overworld
    ow = Image.open(OW_SRC).convert('RGB')
    H = ow.size[1]
    boxes = {1: (20, 0, 672, H), 4: (1985, 0, 2690, H), 5: (2752, 0, 3600, H), 6: (3800, 0, 4420, H), 7: (4500, 0, ow.size[0], H)}
    figs = {k: figure(ow, b) for k, b in boxes.items()}
    print({k: f.size for k, f in figs.items()})
    s = min(26 / max(f.size[1] for f in figs.values()), 28 / max(f.size[0] for f in figs.values()))
    sm = {k: shrink(f, s) for k, f in figs.items()}
    sm[6] = sm[6].transpose(Image.FLIP_LEFT_RIGHT); sm[7] = sm[7].transpose(Image.FLIP_LEFT_RIGHT)
    BASE = 30
    frames = [place(sm[1], BASE), place(sm[1], BASE - 1), place(sm[4], BASE), place(sm[5], BASE), place(sm[6], BASE), place(sm[7], BASE)]
    # Shared 15-color palette (slot 0 = transparent, Beartic's key green).
    allpix = Image.new('RGB', (192, 32), (0, 0, 0)); mask = []
    x0 = 0
    for f in frames:
        allpix.paste(f.convert('RGB'), (x0, 0), f); x0 += 32
    opaque = [allpix.getpixel((x, y)) for x in range(192) for y in range(32) if frames[x // 32].getpixel((x % 32, y))[3]]
    sample = Image.new('RGB', (len(opaque), 1)); sample.putdata(opaque)
    q = sample.quantize(colors=14, method=Image.MEDIANCUT)
    qp = q.getpalette()[:14 * 3]
    cols = sorted({tuple(qp[i:i + 3]) for i in range(0, len(qp), 3)}, key=lambda c: sum(c))
    dark = (24, 32, 64)
    pal = [(153, 210, 164), dark] + cols
    pal += [(0, 0, 0)] * (16 - len(pal))
    frames = [outline(f, dark) for f in frames]
    sheet = to_indexed(frames, pal, list(range(1, 2 + len(cols))))
    sheet.save(f'{OUT}/overworld.png', bits=4)
    write_pal(f'{OUT}/overworld_normal.pal', pal)
    write_pal(f'{OUT}/overworld_shiny.pal', pal)
    print('ow scale', s, [sheet.crop((i * 32, 0, i * 32 + 32, 32)).point(lambda v: 255 if v else 0).getbbox() for i in range(6)])
    preview(sheet, f'{OUT}/preview_overworld.png')
    preview(icon, f'{OUT}/preview_icon.png')


if __name__ == '__main__':
    main()
