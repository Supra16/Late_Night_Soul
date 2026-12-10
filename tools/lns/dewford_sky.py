#!/usr/bin/env python3
"""Late Night Soul: build Dewford Town as SID's floating sky-island town.

Writes the secondary tileset gTileset_DewfordSky (data/tilesets/secondary/dewford_sky) and
Dewford Town's map.bin + border.bin. Needs Pillow:
    ~/Projects/transcribe/.venv/bin/python tools/lns/dewford_sky.py

Inputs: the vanilla Dewford secondary tileset (left untouched), gTileset_General, the cloud-floor
tile from sid_gym, and the Gemini props cut art/gen/gba/dewford_sky_props.png.
The map comes from ORIG (vanilla Dewford) + MASK + PROPS below, so a rerun overwrites Porymap
edits to Dewford's map.bin: edit this file instead.

Connected maps draw with the current map's tileset, so Routes 105-107's secondary metatiles keep
their IDs, tiles and palette 8 here, and Routes 106/107 point at this tileset too. New metatiles
start at ID 0x200 + 379 (past vanilla Dewford's).
"""
import json, math, os, struct
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = f'{ROOT}/data/tilesets/secondary/dewford'
OUT = f'{ROOT}/data/tilesets/secondary/dewford_sky'
GEN = f'{ROOT}/data/tilesets/primary/general'
GYM = f'{ROOT}/data/tilesets/secondary/sid_gym'
PROPS = f'{ROOT}/art/gen/gba/dewford_sky_props.png'
LAYOUT = f'{ROOT}/data/layouts/DewfordTown'
W = H = 20
MAX_TILES = 504                    # secondary tiles 504-511 are the door animation's VRAM
MB_NORMAL, MB_OCEAN_WATER, MB_SAND = 0x00, 0x15, 0x21
NORMAL, COVERED = 0, 1             # metatile layer types

# ---------------------------------------------------------------- palettes (secondary slots)
def h(c): return (int(c[0:2], 16), int(c[2:4], 16), int(c[4:6], 16))
def read_pal(p):
    v = list(map(int, open(p).read().split()[3:51]))
    return [tuple(v[i * 3:i * 3 + 3]) for i in range(16)]
GENPAL = [read_pal(f'{GEN}/palettes/{i:02d}.pal') for i in range(6)]
SKY_PAL = 6     # cloud + sky. Indices 1-5 match sid_gym's palette 6, so its floor tile copies over.
ROOF_PAL = 7    # primary palette 0 with the blue roof ramp turned teal (+ weather vane greys)
KEEP_PAL = 8    # vanilla Dewford palette 8 (trees, rocks): Routes 105-107 still use it
GYM_PAL = 9     # primary palette 5 with the gym's straw roof ramp turned sky blue
PROP_PAL = 10   # birdhouse, binoculars, floating rock
T = '73c5a4'    # transparent slot
PALS = {
    SKY_PAL: [T, '84c6f0', 'a0d6f6', 'ffffff', 'e6f0f8', 'c4d6e6', 'a4b8d8', '8aa4cc', 'bfe4fa',
              '000000', '000000', '000000', '000000', '000000', '000000', '000000'],
    ROOF_PAL: [f'{r:02x}{g:02x}{b:02x}' for r, g, b in GENPAL[0][:9]] +
              ['94e8d4', '78d8c0', '94e8d4', '5ec4ac', '46a894', '348a7c', T],
    GYM_PAL: [f'{r:02x}{g:02x}{b:02x}' for r, g, b in GENPAL[5][:11]] +
             ['d2eefc', 'a2d4f6', '6cb0ea', '4a8cd2', T],
    PROP_PAL: [T, '463450', '64607a', '868496', 'b0b0bc', '2e7b71', '45a491', '6ec8b2',
               'eae1bd', 'c8b896', 'a67056', '7d4c54', 'f8f8fc', 'c4c8e2', 'a07a7a', 'c09a90'],
}
PALS = {k: [h(c) for c in v] for k, v in PALS.items()}

# ---------------------------------------------------------------- tileset IO
def load_tiles(png):
    im = Image.open(png); px = im.load(); n = (im.width // 8) * (im.height // 8)
    return [tuple(px[(t % (im.width // 8)) * 8 + x, (t // (im.width // 8)) * 8 + y]
                  for y in range(8) for x in range(8)) for t in range(n)]
def load_mts(d):
    mt = open(f'{d}/metatiles.bin', 'rb').read(); at = open(f'{d}/metatile_attributes.bin', 'rb').read()
    return ([list(struct.unpack_from('<8H', mt, i * 16)) for i in range(len(mt) // 16)],
            [struct.unpack_from('<H', at, i * 2)[0] for i in range(len(at) // 2)])
def E(tile, pal, hf=0, vf=0): return tile | hf << 10 | vf << 11 | pal << 12
def flip(t, hf, vf): return tuple(t[(7 - y if vf else y) * 8 + (7 - x if hf else x)] for y in range(8) for x in range(8))

PTILES = load_tiles(f'{GEN}/tiles.png')
STILES = load_tiles(f'{SRC}/tiles.png')
PMTS, PATTRS = load_mts(GEN)
SMTS, SATTRS = load_mts(SRC)
GYMTILES = load_tiles(f'{GYM}/tiles.png')
def mt_of(mid): return (PMTS[mid] if mid < 512 else SMTS[mid - 512]), (PATTRS[mid] if mid < 512 else SATTRS[mid - 512])
def tile_px(entry):
    t = entry & 0x3FF
    src = PTILES[t] if t < 512 else (STILES[t - 512] if t - 512 < len(STILES) else (0,) * 64)
    return flip(src, entry >> 10 & 1, entry >> 11 & 1)

# Secondary metatiles that maps sharing this tileset (or drawn beside it) still need, untouched.
def used_secondary(layout_id):
    L = {l['id']: l for l in json.load(open(f'{ROOT}/data/layouts/layouts.json'))['layouts'] if 'id' in l}
    b = open(f"{ROOT}/{L[layout_id]['blockdata_filepath']}", 'rb').read()
    b += open(f"{ROOT}/{L[layout_id]['border_filepath']}", 'rb').read()
    return {v & 0x3FF for v in struct.unpack(f'<{len(b) // 2}H', b) if v & 0x3FF >= 512}
KEEP_MTS = set()
for lid in ['LAYOUT_ROUTE105', 'LAYOUT_ROUTE106', 'LAYOUT_ROUTE107']:
    KEEP_MTS |= used_secondary(lid)
KEEP_MTS.add(0x225)   # METATILE_Dewford_Door: field_door.c animates it by ID

# ---------------------------------------------------------------- vanilla Dewford + new layout
# metatile id (3 hex), collision, elevation; straight from vanilla map.bin
ORIG = """
24310 21110 21210 20c03 20c03 20d03 12403 12403 12403 12403 12403 12501 17001 17a11 24310 24310 24310 23903 24310 23903
24310 21310 21410 21410 21410 21510 12403 12403 12403 12403 12403 12501 17001 17a11 24310 23a10 24310 24310 24310 24310
23a10 20e10 21f10 21d10 21e10 20f10 12403 12403 12403 12403 12403 12501 17001 17a11 24310 23903 24310 24310 23a10 24310
23903 21610 22710 22510 22610 21710 12403 12403 12403 12403 12403 12501 17001 17a13 24310 24310 23a10 24310 23903 23a10
24310 12403 00310 12403 12403 12403 12403 12403 12403 23903 23903 12501 17001 17a10 24310 24310 23903 24310 24310 23903
23a10 12403 12403 12403 12403 12403 12403 20b03 20c03 21210 21810 12501 17001 17a10 23a10 23a10 23a10 24310 24310 24310
12403 12403 12403 12403 12403 12403 12403 21310 21410 21410 21510 12501 17001 18211 07911 07911 08911 23a10 23a10 23a10
12403 20303 20403 20503 20603 12403 12403 20e10 21d10 21e10 20f10 12501 17001 17001 17001 17001 18211 07911 07911 07911
12403 05010 05110 05210 05310 12403 12403 21610 22510 22610 21710 12501 17001 17001 17001 17001 17001 17001 17001 17001
12403 05810 05910 05a10 05b10 12403 12403 12403 12403 12403 12403 22803 22903 22903 17001 17001 17001 17001 17001 17001
12403 20910 06110 06210 20a10 12403 12403 12403 12403 12403 00310 23010 23110 23110 11b01 11c03 11c03 11c03 11c03 11c03
12403 12403 12403 12403 12403 12403 12403 12403 12403 12403 12403 13e03 11c03 11c03 13d03 12403 20b03 20c03 20c03 20d03
12403 12403 12403 12403 12403 12403 12403 12403 12403 12403 12403 12403 12403 12403 12403 12403 21310 21410 21410 21510
12403 12403 12403 12403 12403 21a03 21b03 21b03 21b03 21b03 21c03 12403 12403 12403 12403 12403 20e10 21d10 21e10 20f10
23903 12403 12403 12403 12403 22210 22310 22310 22310 22310 22410 12403 12403 12403 12403 12403 21610 22510 22610 21710
24310 12403 12403 12403 12403 22b10 22c10 22d10 1b310 22e10 22f10 20803 12403 12403 12403 12403 12403 12403 0e210 23903
24310 12403 12403 12403 12403 23310 23410 23510 1c510 23610 23710 21010 12403 12403 12403 12403 12403 12403 12403 24310
23a10 23903 12403 12403 12403 23b03 23c03 23d10 1cd10 23e10 23f03 12403 12403 12403 12403 12403 23903 23903 23903 23a10
23903 24310 23903 12403 12403 12403 12403 12403 12403 12403 12403 12403 12403 0e213 23903 23903 23a10 24310 24310 0e210
24310 24310 24310 23903 23903 23903 23903 23903 23903 23903 23903 23903 23903 23903 24310 24310 23903 24310 24310 23903
"""
ORIG = [[(int(t[:3], 16), int(t[3], 16), int(t[4], 16)) for t in row.split()] for row in ORIG.split('\n') if row.strip()]
# The trees over house 2's roof are gone, so its roof's top row is plain roof again.
ORIG[5][9] = (0x20C, 0, 3); ORIG[5][10] = (0x20D, 0, 3)

# '#' cloud ground, '.' sky (surfable), 'K' vanilla building/sign/door cell (restyled copy),
# 'D' Briney's dock: vanilla planks over sky
MASK = """
.KKKKK#####.........
.KKKKK#####.........
.KKKKK#####.........
.KKKKK#####.........
.#K########.........
.######KKKK.........
.######KKKK.........
.KKKK##KKKK.........
.KKKK##KKKK.........
.KKKK######DDD......
.KKKK#####KDDD.#####
.###############KKKK
.###############KKKK
.####KKKKKK#####KKKK
.####KKKKKK#####KKKK
.####KKKKKKK#######.
..###KKKKKKK######..
...##KKKKKK######...
....##########......
....................
"""
MASK = [r for r in MASK.split('\n') if r.strip()]
assert len(MASK) == H and all(len(r) == W for r in MASK)

# Props: (kind, x, y). Two-tall props give the top cell; the pole/base sits on the cell below.
PROPS_AT = [('birdhouse', 6, 2), ('birdhouse', 1, 12), ('birdhouse', 14, 16), ('birdhouse', 12, 17),
            ('binoculars', 10, 2),
            ('vane', 4, 0), ('vane', 9, 4), ('vane', 18, 10),   # tip cell; base is the roof cell below
            ('rock', 16, 2)]                                    # 2x2 islet, top-left cell
WISPS = [(232, 12, 1), (298, 100, 1.4), (292, 300, 1.2), (22, 302, 1), (200, 70, .8)]   # sky clouds: x, y, size

HOUSE_MTS = set(range(0x20B, 0x21A)) | {0x21D, 0x21E, 0x21F}
GYM_MTS = set(range(0x21A, 0x225)) | set(range(0x22B, 0x240)) | {0x1B3, 0x1C5}
GYM_ROOF_TILES = {339, 340, 341, 355, 356, 357, 371, 372, 373, 374, 375}
SAND_TILES = {264, 280}

def cloud(x, y):
    return 0 <= x < W and 0 <= y < H and MASK[y][x] in '#K'

# ---------------------------------------------------------------- world art (palette 6 indices)
SKY, SKYL, WHITE, SPECK, SHADE, DEEP, RIM = 1, 2, 3, 4, 5, 6, 7
PUFF = [0, 2, 3, 4, 5, 5, 5, 5, 5, 5, 5, 5, 4, 3, 2, 0]   # one puff per 16 px of edge, in world coords
def bump(t, scale): return int(PUFF[t % 16] * scale + .5)
def floor_px(X, Y):                    # sid_gym's cloud floor metatile: tile 3, 3h, 3v, 3
    q = (X % 16 >= 8) + 2 * (Y % 16 >= 8)
    hf, vf = [(0, 0), (1, 0), (0, 1), (0, 0)][q]
    x, y = X % 8, Y % 8
    return GYMTILES[3][(7 - y if vf else y) * 8 + (7 - x if hf else x)]

def lip(X, Y):
    """Is pixel (X, Y) of a sky cell covered by a neighbouring cloud's rim?"""
    cx, cy, px, py = X // 16, Y // 16, X % 16, Y % 16
    n, s, w, e = cloud(cx, cy - 1), cloud(cx, cy + 1), cloud(cx - 1, cy), cloud(cx + 1, cy)
    dn, ds, dw = 3 + bump(X, 1), 2 + bump(X + 8, .6), 2 + bump(Y + 4, .6)
    if (n and py < dn) or (s and 15 - py < ds) or (w and px < dw) or (e and 15 - px < dw):
        return True
    def ell(ax, ay, rx, ry): return (ax / rx) ** 2 + (ay / ry) ** 2 < 1
    if cloud(cx - 1, cy - 1) and not n and not w and ell(px + .5, py + .5, 5.5, 8.5): return True
    if cloud(cx + 1, cy - 1) and not n and not e and ell(15.5 - px, py + .5, 5.5, 8.5): return True
    if cloud(cx - 1, cy + 1) and not s and not w and ell(px + .5, 15.5 - py, 5.5, 5.5): return True
    if cloud(cx + 1, cy + 1) and not s and not e and ell(15.5 - px, 15.5 - py, 5.5, 5.5): return True
    return False

def wisp(X, Y):
    for wx, wy, k in WISPS:
        for ox, oy, r in [(-7, 1, 4.5), (0, -1, 6), (7, 1, 4.5)]:
            if (X - wx - ox * k) ** 2 + ((Y - wy - oy * k) * 1.3) ** 2 < (r * k) ** 2:
                return True
    return False

WX, WY = W * 16, H * 16
solid = [[cloud(X // 16, Y // 16) or lip(X, Y) for X in range(WX)] for Y in range(WY)]
puff = [[(not solid[Y][X]) and wisp(X, Y) for X in range(WX)] for Y in range(WY)]
def is_solid(X, Y, grid):
    if not (0 <= X < WX and 0 <= Y < WY):
        return grid is solid and solid[min(max(Y, 0), WY - 1)][min(max(X, 0), WX - 1)]
    return grid[Y][X]
art = [[SKY] * WX for _ in range(WY)]
for Y in range(WY):
    for X in range(WX):
        for grid in (solid, puff):
            if not grid[Y][X]:
                continue
            c = floor_px(X, Y) if grid is solid else WHITE
            if not is_solid(X, Y + 1, grid) or not is_solid(X - 1, Y, grid) \
                    or not is_solid(X + 1, Y, grid) or not is_solid(X, Y - 1, grid):
                c = RIM                       # soft blue-grey outline
            elif not is_solid(X, Y + 2, grid) or not is_solid(X, Y + 3, grid):
                c = DEEP                      # puffy underside
            elif not is_solid(X, Y + 4, grid) or not is_solid(X - 1, Y + 1, grid) or not is_solid(X + 1, Y + 1, grid):
                c = SHADE
            art[Y][X] = c
        if not solid[Y][X] and not puff[Y][X] and ((X % 32, Y % 32) in
                {(5, 9), (6, 9), (7, 9), (21, 25), (22, 25), (23, 25), (13, 2), (29, 18)}):
            art[Y][X] = SKYL                  # faint glints so open sky isn't one flat tile
# Soft puff contours on some open cloud cells, so the ground reads as cloud, not snow.
for cy in range(H):
    for cx in range(W):
        if MASK[cy][cx] != '#' or (cx * 7 + cy * 13) % 4 or any(p[1] == cx and p[2] in (cy, cy - 1) for p in PROPS_AT):
            continue
        ox, oy = cx * 16 + 2 + (cx * 5 + cy) % 3, cy * 16 + 9 + (cy * 3 + cx) % 4
        for dx in range(12):                  # the top of a puff: a soft arc, shaded underneath
            yy = oy - [0, 2, 3, 4, 4, 5, 5, 4, 4, 3, 2, 0][dx]
            art[yy][ox + dx] = SPECK
            art[yy + 1][ox + dx] = SHADE if dx in (0, 11) else SPECK

# ---------------------------------------------------------------- props
def load_props():
    im = Image.open(PROPS).convert('RGB'); px = im.load()
    def key(c): return c[0] - c[1] > 60 and c[2] - c[1] > 60 and abs(c[0] - c[2]) < 70
    def pure(c): return c[0] > 200 and c[2] > 200 and c[1] < 60
    def snap(c, pal, idxs):
        return min(idxs, key=lambda i: sum((a - b) ** 2 for a, b in zip(c, pal[i])))
    def cut(x0, y0, w, hgt, pal, idxs):
        out = []
        for y in range(hgt):
            row = []
            for x in range(w):
                c = px[x0 + x, y0 + y]
                if pure(c):
                    row.append(0)
                elif key(c):   # magenta fringe: outline if inside the sprite, else transparent
                    nb = [px[x0 + x + dx, y0 + y + dy] for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))
                          if 0 <= x + dx < w and 0 <= y + dy < hgt]
                    row.append(0 if any(pure(n) for n in nb) else idxs[0])
                else:
                    row.append(snap(c, pal, idxs))
            out.append(row)
        return out
    P = list(range(1, 16))
    return {'birdhouse': cut(0, 0, 16, 32, PALS[PROP_PAL], P),
            'binoculars': cut(24, 0, 16, 32, PALS[PROP_PAL], P),
            'vane': cut(48, 8, 16, 24, PALS[ROOF_PAL], [7, 6, 5, 4, 3, 2, 1]),
            'rock': cut(120, 0, 32, 32, PALS[PROP_PAL], P)}
PROPS = load_props()

# ---------------------------------------------------------------- tile + metatile allocation
keep_tiles = {0}
for m in KEEP_MTS:
    for e in SMTS[m - 512]:
        if e & 0x3FF >= 512:
            keep_tiles.add((e & 0x3FF) - 512)
USED_ORIG = {ORIG[y][x][0] for y in range(H) for x in range(W) if MASK[y][x] in 'KD'}
for m in USED_ORIG:                             # restyled copies reference these tiles as-is
    if m >= 512:
        for e in SMTS[m - 512]:
            if e & 0x3FF >= 512:
                keep_tiles.add((e & 0x3FF) - 512)
tiles = [STILES[i] if i in keep_tiles else None for i in range(MAX_TILES)]
tile_index = {}
def add_tile(px):
    """Secondary tile index (+512) for 64 palette indices; dedups, also against flips."""
    if not any(px):
        return 0
    for hf in (0, 1):
        for vf in (0, 1):
            f = flip(px, hf, vf)
            if f in tile_index:
                return tile_index[f] | hf << 10 | vf << 11
    i = next(i for i in range(1, MAX_TILES) if tiles[i] is None)
    tiles[i] = px; tile_index[px] = 512 + i
    return 512 + i
def art_tile(X, Y, grid=None):
    g = grid or art
    return tuple(g[Y + y][X + x] for y in range(8) for x in range(8))
def ground(cx, cy):
    """Bottom-layer entries for a cell, from the world art."""
    return [E(0, 0) | add_tile(art_tile(cx * 16 + (k % 2) * 8, cy * 16 + (k // 2) * 8)) | SKY_PAL << 12 for k in range(4)]
def overlay(img16, pal):
    """Top-layer entries for a 16x16 grid of palette indices."""
    return [add_tile(tuple(img16[(k // 2) * 8 + y][(k % 2) * 8 + x] for y in range(8) for x in range(8))) | pal << 12
            for k in range(4)]
BLANK = [0, 0, 0, 0]
floor_q = [add_tile(tuple(floor_px((k % 2) * 8 + x, (k // 2) * 8 + y) for y in range(8) for x in range(8))) | SKY_PAL << 12
           for k in range(4)]                    # plain cloud floor quadrants, for restyled buildings

new_mts, new_attrs, mt_ids = [], [], {}
def metatile(entries, attr):
    k = (tuple(entries), attr)
    if k not in mt_ids:
        mt_ids[k] = 0x200 + len(SMTS) + len(new_mts)
        new_mts.append(list(entries)); new_attrs.append(attr)
    return mt_ids[k]
def attr(beh, layer): return beh | layer << 12

def restyle(mid):
    """Copy of a vanilla metatile on cloud: sand -> cloud floor, house roofs teal, gym roof blue."""
    ents, at = mt_of(mid)
    out = []
    for k, e in enumerate(ents):
        t, pal = e & 0x3FF, e >> 12
        if t in SAND_TILES and pal == 5:
            e = floor_q[k % 4]
        elif mid in HOUSE_MTS and pal == 0 and t >= 512:
            e = (e & 0x0FFF) | ROOF_PAL << 12
        elif mid in GYM_MTS and pal == 5 and t in GYM_ROOF_TILES:
            e = (e & 0x0FFF) | GYM_PAL << 12
        out.append(e)
    beh = at & 0xFF
    if beh == MB_SAND:
        beh = MB_NORMAL
    at = (at & 0xF000) | beh
    if out == list(ents) and (at == (PATTRS[mid] if mid < 512 else SATTRS[mid - 512])):
        return mid, out, at                       # unchanged: keep the vanilla id (doors, PC, signs)
    return None, out, at

def layer_img(entries):
    """16x16 index image of a metatile's top layer (all quadrants share one palette)."""
    img = [[0] * 16 for _ in range(16)]
    for k in range(4):
        p = tile_px(entries[4 + k]) if entries[4 + k] & 0x3FF else (0,) * 64
        for y in range(8):
            for x in range(8):
                img[(k // 2) * 8 + y][(k % 2) * 8 + x] = p[y * 8 + x]
    return img
def stamp(img, spr, y0):
    for y, row in enumerate(spr):
        for x, c in enumerate(row):
            if c and 0 <= y0 + y < 16:
                img[y0 + y][x] = c
    return img

grid = [[None] * W for _ in range(H)]
prop_cells = {}
for kind, x, y in PROPS_AT:
    if kind == 'rock':
        for dy in (0, 1):
            for dx in (0, 1):
                prop_cells[(x + dx, y + dy)] = ('rock', dx, dy)
    else:
        prop_cells[(x, y)] = (kind, 'top'); prop_cells[(x, y + 1)] = (kind, 'base')

for y in range(H):
    for x in range(W):
        m, (mid, coll, elev) = MASK[y][x], ORIG[y][x]
        pc = prop_cells.get((x, y))
        if m == 'K':
            keep_id, ents, at = restyle(mid)
            if pc and pc[0] == 'vane':
                spr = PROPS['vane']
                img = layer_img(ents)
                stamp(img, spr[:8], 8) if pc[1] == 'top' else stamp(img, spr[8:], 0)
                assert all((e >> 12) in (ROOF_PAL, 0) or not e & 0x3FF for e in ents[4:])
                ents = ents[:4] + overlay(img, ROOF_PAL)
                keep_id = None
            grid[y][x] = ((keep_id if keep_id is not None else metatile(ents, at)), coll, elev)
        elif m == 'D':
            ents, at = mt_of(mid)
            top = [0 if (e & 0x3FF) in range(454, 474) else e for e in ents[4:]]   # drop sand-shore overlays
            grid[y][x] = (metatile(ground(x, y) + top, attr(at & 0xFF, COVERED)), coll, elev)
        elif m == '.':
            if pc and pc[0] == 'rock':
                spr = [row[pc[1] * 16:pc[1] * 16 + 16] for row in PROPS['rock'][pc[2] * 16:pc[2] * 16 + 16]]
                grid[y][x] = (metatile(ground(x, y) + overlay(spr, PROP_PAL), attr(MB_NORMAL, COVERED)), 1, 1)
            else:
                grid[y][x] = (metatile(ground(x, y) + BLANK, attr(MB_OCEAN_WATER, COVERED)), 0, 1)
        else:  # '#'
            if pc is None:
                grid[y][x] = (metatile(ground(x, y) + BLANK, attr(MB_NORMAL, COVERED)), 0, 3)
            elif pc[0] == 'vane':      # tip of a vane standing on the roof below
                img = stamp([[0] * 16 for _ in range(16)], PROPS['vane'][:8], 8)
                grid[y][x] = (metatile(ground(x, y) + overlay(img, ROOF_PAL), attr(MB_NORMAL, NORMAL)), 0, 3)
            else:
                spr = PROPS[pc[0]][:16] if pc[1] == 'top' else PROPS[pc[0]][16:]
                if pc[1] == 'top':     # walk behind it; it covers the player
                    grid[y][x] = (metatile(ground(x, y) + overlay(spr, PROP_PAL), attr(MB_NORMAL, NORMAL)), 0, 3)
                else:                  # solid pole/base, drawn under the player standing in front
                    grid[y][x] = (metatile(ground(x, y) + overlay(spr, PROP_PAL), attr(MB_NORMAL, COVERED)), 1, 3)

plain_sky = metatile([add_tile((SKY,) * 64) | SKY_PAL << 12] * 4 + BLANK, attr(MB_OCEAN_WATER, COVERED))
# vanilla secondary metatiles the new map uses unchanged (house door and walls) stay too
KEEP_MTS |= {m for row in grid for m, _, _ in row if 0x200 <= m < 0x200 + len(SMTS)}

# ---------------------------------------------------------------- write
total = len(SMTS) + len(new_mts)
assert total <= 512, f'{total} metatiles'
os.makedirs(f'{OUT}/palettes', exist_ok=True)
mts = [SMTS[i] if (0x200 + i) in KEEP_MTS else [0] * 8 for i in range(len(SMTS))] + new_mts
attrs = [SATTRS[i] if (0x200 + i) in KEEP_MTS else 0 for i in range(len(SMTS))] + new_attrs
open(f'{OUT}/metatiles.bin', 'wb').write(b''.join(struct.pack('<8H', *m) for m in mts))
open(f'{OUT}/metatile_attributes.bin', 'wb').write(b''.join(struct.pack('<H', a) for a in attrs))
last = max(i for i, t in enumerate(tiles) if t is not None)
rows = (last // 16) + 1
img = Image.new('P', (128, rows * 8))
img.putpalette([c for rgb in PALS[SKY_PAL] for c in rgb])
for i in range(rows * 16):
    t = tiles[i] if i < len(tiles) and tiles[i] is not None else (0,) * 64
    for p in range(64):
        img.putpixel(((i % 16) * 8 + p % 8, (i // 16) * 8 + p // 8), t[p])
img.save(f'{OUT}/tiles.png')
for i in range(16):
    cols = PALS.get(i) or read_pal(f'{SRC}/palettes/{i:02d}.pal')
    open(f'{OUT}/palettes/{i:02d}.pal', 'w', newline='').write(
        'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in cols))
open(f'{LAYOUT}/map.bin', 'wb').write(b''.join(struct.pack('<H', m | c << 10 | e << 12) for row in grid for m, c, e in row))
open(f'{LAYOUT}/border.bin', 'wb').write(struct.pack('<4H', *[plain_sky] * 4))
print(f'tiles used {sum(t is not None for t in tiles)}/{MAX_TILES} (last index {last}); '
      f'metatiles {total} ({len(new_mts)} new); plain sky 0x{plain_sky:03X}')
