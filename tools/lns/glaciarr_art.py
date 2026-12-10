#!/usr/bin/env python3
"""Late Night Soul: build GLACIARR's battle sprites, icon and overworld sheet. Needs Pillow.
usage: glaciarr_art.py REPO OUTDIR   (OUTDIR is normally graphics/pokemon/glaciarr)

Inputs (art/gen/):
  gba/glaciarr_b.png, gba/glaciarr_b_back.png  64x64 front and back, re-quantized together
      to one shared 15-color palette (normal.pal = shiny.pal for now).
  raw/glaciarr_icon.jpg  two icon frames side by side -> 32x64 icon in the best-fitting
      global icon palette (printed).
  raw/glaciarr_ow.jpg    2x6 grid on magenta; the top row is used: frames 1-2 down, 3-4 up,
      5-6 left -> 192x32 sheet in Beartic's overworld layout, with its own palette.
Helpers (shrink, place, outline, write_pal, ...) come from icebeard_art.py."""
import os
import sys
from collections import deque
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from icebeard_art import shrink, place, outline, nearest, read_pal, write_pal, to_indexed, preview  # noqa: E402

MAGENTA = (255, 0, 255)


def is_bg(p):
    r, g, b = p[:3]
    return (r > 150 and b > 150 and g < 110) or (r > 100 and b > 100 and g < 50)


def figure(im, box):
    """Crop, drop the magenta reachable from the crop border, keep the biggest blob."""
    c = im.crop(box)
    w, h = c.size
    px = c.load()
    out = [[False] * w for _ in range(h)]
    q = deque((x, y) for x in range(w) for y in (0, h - 1))
    q.extend((x, y) for y in range(h) for x in (0, w - 1))
    while q:
        x, y = q.popleft()
        if 0 <= x < w and 0 <= y < h and not out[y][x] and is_bg(px[x, y]):
            out[y][x] = True
            q.extend(((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
    seen = [[False] * w for _ in range(h)]
    best = []
    for sy in range(h):
        for sx in range(w):
            if out[sy][sx] or seen[sy][sx]:
                continue
            blob = []
            q = deque([(sx, sy)])
            seen[sy][sx] = True
            while q:
                x, y = q.popleft()
                blob.append((x, y))
                for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if 0 <= nx < w and 0 <= ny < h and not out[ny][nx] and not seen[ny][nx]:
                        seen[ny][nx] = True
                        q.append((nx, ny))
            if len(blob) > len(best):
                best = blob
    rgba = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    rp = rgba.load()
    for x, y in best:
        r, g, b = px[x, y][:3]
        rp[x, y] = (r, g, b, 0 if is_bg((r, g, b)) else 255)   # enclosed pure-magenta gaps
    return rgba.crop(rgba.getbbox())


def snap(c):
    return tuple((v >> 3) << 3 for v in c)


def battle_pics(repo, out):
    """Front and back share one palette: quantize every opaque pixel of both together."""
    ims = [Image.open(f'{repo}/art/gen/gba/{n}.png') for n in ('glaciarr_b', 'glaciarr_b_back')]
    rgbs = [im.convert('RGB') for im in ims]
    opaque = [rgb.getpixel((x, y)) for im, rgb in zip(ims, rgbs)
              for y in range(64) for x in range(64) if im.getpixel((x, y)) != 0]
    sample = Image.new('RGB', (len(opaque), 1))
    sample.putdata(opaque)
    qp = sample.quantize(colors=15, method=Image.MEDIANCUT).getpalette()[:45]
    cols = sorted({snap(tuple(qp[i:i + 3])) for i in range(0, 45, 3)}, key=sum)
    pal = [MAGENTA] + cols + [(0, 0, 0)] * (15 - len(cols))
    flat = [v for c in pal for v in c]
    pics = []
    for im, rgb in zip(ims, rgbs):
        o = Image.new('P', (64, 64), 0)
        o.putpalette(flat)
        for y in range(64):
            for x in range(64):
                if im.getpixel((x, y)):
                    o.putpixel((x, y), 1 + nearest(rgb.getpixel((x, y)), cols))
        pics.append(o)
    front, back = pics
    # Two-frame anim_front: the second frame sits 1 px lower (or higher if already at the floor).
    bb = front.point(lambda v: 255 if v else 0).getbbox()
    dy = 1 if bb[3] < 64 else -1
    anim = Image.new('P', (64, 128), 0)
    anim.putpalette(flat)
    anim.paste(front, (0, 0))
    anim.paste(front.crop((0, max(0, -dy), 64, 64 - max(0, dy))), (0, 64 + max(0, dy)))
    anim.save(f'{out}/anim_front.png', bits=4)
    back.save(f'{out}/back.png', bits=4)
    write_pal(f'{out}/normal.pal', pal)
    write_pal(f'{out}/shiny.pal', pal)
    print('battle pics:', len(cols), 'colors; front bbox', bb,
          'back bbox', back.point(lambda v: 255 if v else 0).getbbox())
    preview(anim, f'{out}/preview_front.png', 4)
    preview(back, f'{out}/preview_back.png', 4)


def icon(repo, out):
    src = Image.open(f'{repo}/art/gen/raw/glaciarr_icon.jpg').convert('RGB')
    w, h = src.size
    figs = [figure(src, (0, 0, w // 2, h)), figure(src, (w // 2, 0, w, h))]
    s = min(28 / max(f.size[1] for f in figs), 30 / max(f.size[0] for f in figs))
    small = [place(shrink(f, s), 31) for f in figs]
    best = None
    for k in range(6):
        pal = read_pal(f'{repo}/graphics/pokemon/icon_palettes/pal{k}.pal')
        err = 0
        for c in small:
            for p in c.getdata():
                if p[3]:
                    i = 1 + nearest(p[:3], pal[1:])
                    err += sum((p[j] - pal[i][j]) ** 2 for j in range(3))
        if best is None or err < best[0]:
            best = (err, k, pal)
    _, k, pal = best
    dark = min(pal[1:], key=sum)
    # Drop palette entries only a few stray pixels would use (JPEG noise mapping to pink or
    # yellow), so the icon keeps to the bear's blues, white and the belt's tan.
    allowed = list(range(1, 16))
    pix = [p[:3] for c in small for p in c.getdata() if p[3]]
    while True:
        use = {i: 0 for i in allowed}
        for p in pix:
            use[allowed[nearest(p, [pal[i] for i in allowed])]] += 1
        rare = [i for i in allowed if use[i] < 0.03 * len(pix)]
        if not rare:
            break
        allowed.remove(min(rare, key=lambda i: use[i]))
    cells = [outline(c, dark) for c in small]
    strip = to_indexed(cells, pal, allowed)
    ic = Image.new('P', (32, 64), 0)
    ic.putpalette(strip.getpalette()[:48])
    ic.paste(strip.crop((0, 0, 32, 32)), (0, 0))
    ic.paste(strip.crop((32, 0, 64, 32)), (0, 32))
    ic.save(f'{out}/icon.png', bits=4)
    print('icon: palette', k, 'indices', allowed, 'scale', round(s, 4))
    preview(ic, f'{out}/preview_icon.png')
    return k


def overworld(repo, out):
    src = Image.open(f'{repo}/art/gen/raw/glaciarr_ow.jpg').convert('RGB')
    w, h = src.size
    cw, ch = w // 6, h // 2
    figs = [figure(src, (i * cw, 0, (i + 1) * cw, ch)) for i in range(6)]   # top row
    s = min(26 / max(f.size[1] for f in figs), 28 / max(f.size[0] for f in figs))
    frames = [place(shrink(f, s), 30) for f in figs]
    allpix = Image.new('RGB', (192, 32))
    for i, f in enumerate(frames):
        allpix.paste(f.convert('RGB'), (i * 32, 0), f)
    opaque = [allpix.getpixel((x, y)) for x in range(192) for y in range(32)
              if frames[x // 32].getpixel((x % 32, y))[3]]
    sample = Image.new('RGB', (len(opaque), 1))
    sample.putdata(opaque)
    qp = sample.quantize(colors=14, method=Image.MEDIANCUT).getpalette()[:42]
    cols = sorted({snap(tuple(qp[i:i + 3])) for i in range(0, 42, 3)}, key=sum)
    dark = (24, 32, 64)
    pal = [(153, 210, 164), dark] + cols
    pal += [(0, 0, 0)] * (16 - len(pal))
    frames = [outline(f, dark) for f in frames]
    sheet = to_indexed(frames, pal, list(range(1, 2 + len(cols))))
    sheet.save(f'{out}/overworld.png', bits=4)
    write_pal(f'{out}/overworld_normal.pal', pal)
    write_pal(f'{out}/overworld_shiny.pal', pal)
    print('overworld: scale', round(s, 4), [f.getbbox() for f in frames])
    preview(sheet, f'{out}/preview_overworld.png')


def main():
    repo, out = sys.argv[1:3]
    os.makedirs(out, exist_ok=True)
    battle_pics(repo, out)
    icon(repo, out)
    overworld(repo, out)


if __name__ == '__main__':
    main()
