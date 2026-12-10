#!/usr/bin/env python3
"""Late Night Soul: SID's floating sky island (Dewford Town + the island's land and sky on Routes 106/107).

Writes the secondary tileset gTileset_DewfordSky (data/tilesets/secondary/dewford_sky) and the map.bin + border.bin
of Dewford Town, Route 106 and Route 107. Needs Pillow:
    ~/Projects/transcribe/.venv/bin/python tools/lns/dewford_sky.py

Inputs: the vanilla Dewford secondary tileset (left untouched), gTileset_General, the cloud-floor tile from sid_gym,
the Gemini props cut art/gen/gba/dewford_sky_props.png, and vanilla Route 106/107 map.bin read from git (VANILLA).
Dewford's map comes from ORIG + MASK + PROPS below; the routes are classified cell by cell from their vanilla blocks
(classify()). A rerun overwrites Porymap edits to these three map.bin files: edit this file instead.

World layout in tiles: Route 106 at (0, 0), Dewford at (60, 20), Route 107 at (80, 20). One pixel canvas covers all
three, so cloud edges join across the map seams.
- Island: sand -> cloud floor; trees and the Route 107 plateau -> raised cloud mounds; Granite Cave's rock stays rock
  on a cloud base; sea rocks float in the sky; TUFTS patches of cloud tufts (MB_TALL_GRASS) on Route 106's beach.
  Their rustle sprite turns cloud-colored in src/field_effect_helpers.c; their Pokémon are in sky_encounters.py.
- Sky: water -> pale sky that keeps its ocean behavior, so it stays surfable. Map edges with no connection show the
  plain-sky border, and cloud that runs into such an edge gets a puffy rim inside its own cells.
- Cloud bank: thick cloud with puffy bulges and small loose clouds drifting into the sea on one side and the sky on
  the other. It runs along Route 106's top rows (Route 105's sea is above), curves out of the map at x 40-43 where
  Route 105 ends, and runs down Route 107 at x ~49. Route 107 x 53-59 stay vanilla because Route 108 draws them with
  gTileset_Slateport.

Connected maps draw with the current map's tileset. Routes 105-107 all use this tileset, so Route 105's secondary
metatiles keep their IDs, tiles and palette 8 here. Vanilla metatile IDs nothing uses any more are reused.
"""
import json, math, os, struct, subprocess
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = f'{ROOT}/data/tilesets/secondary/dewford'
OUT = f'{ROOT}/data/tilesets/secondary/dewford_sky'
GEN = f'{ROOT}/data/tilesets/primary/general'
GYM = f'{ROOT}/data/tilesets/secondary/sid_gym'
PROPS = f'{ROOT}/art/gen/gba/dewford_sky_props.png'
LAYOUTS = {l['id']: l for l in json.load(open(f'{ROOT}/data/layouts/layouts.json'))['layouts'] if 'id' in l}
VANILLA = '12fe37ce77'             # a commit where Route 106/107 map.bin are still vanilla
W = H = 20                         # Dewford
MAX_TILES = 504                    # secondary tiles 504-511 are the door animation's VRAM
MB_NORMAL, MB_TALL_GRASS, MB_OCEAN_WATER, MB_SAND = 0x00, 0x02, 0x15, 0x21
NORMAL, COVERED = 0, 1             # metatile layer types

# ---------------------------------------------------------------- palettes (secondary slots)
def h(c): return (int(c[0:2], 16), int(c[2:4], 16), int(c[4:6], 16))
def read_pal(p):
    v = list(map(int, open(p).read().split()[3:51]))
    return [tuple(v[i * 3:i * 3 + 3]) for i in range(16)]
GENPAL = [read_pal(f'{GEN}/palettes/{i:02d}.pal') for i in range(6)]
SKY_PAL = 6     # cloud + sky. Indices 1-5 match sid_gym's palette 6, so its floor tile copies over.
ROOF_PAL = 7    # primary palette 0 with the blue roof ramp turned teal (+ weather vane greys)
KEEP_PAL = 8    # vanilla Dewford palette 8 (trees, rocks): Route 105 still uses it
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

def read_blocks(lid, ref=None):
    """[(metatile, collision, elevation)] rows of a layout; from git at ref, else from the working tree."""
    path = LAYOUTS[lid]['blockdata_filepath']
    b = subprocess.check_output(['git', '-C', ROOT, 'show', f'{ref}:{path}']) if ref else open(f'{ROOT}/{path}', 'rb').read()
    v, w = struct.unpack(f'<{len(b) // 2}H', b), LAYOUTS[lid]['width']
    return [[(v[y * w + x] & 0x3FF, v[y * w + x] >> 10 & 3, v[y * w + x] >> 12) for x in range(w)]
            for y in range(LAYOUTS[lid]['height'])]

# Secondary metatiles Route 105 still needs untouched (it draws with this tileset, and so do maps beside it).
R105 = read_blocks('LAYOUT_ROUTE105')
KEEP_MTS = {m for row in R105 for m, _, _ in row if m >= 512}
KEEP_MTS |= {struct.unpack('<H', open(f"{ROOT}/{LAYOUTS['LAYOUT_ROUTE105']['border_filepath']}", 'rb').read()[i:i + 2])[0] & 0x3FF
             for i in (0, 2, 4, 6)} - set(range(512))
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
WISPS = [(232, 12, 1), (298, 100, 1.4), (292, 300, 1.2), (22, 302, 1), (200, 70, .8)]   # Dewford's sky clouds: x, y, size

HOUSE_MTS = set(range(0x20B, 0x21A)) | {0x21D, 0x21E, 0x21F}
GYM_MTS = set(range(0x21A, 0x225)) | set(range(0x22B, 0x240)) | {0x1B3, 0x1C5}
GYM_ROOF_TILES = {339, 340, 341, 355, 356, 357, 371, 372, 373, 374, 375}
SAND_TILES = {264, 280}

# ---------------------------------------------------------------- the routes: vanilla cells -> kinds
VAN = {'R106': read_blocks('LAYOUT_ROUTE106', VANILLA), 'R107': read_blocks('LAYOUT_ROUTE107', VANILLA)}
ORIGIN = {'R106': (0, 0), 'DEW': (60, 20), 'R107': (80, 20)}
SIZE = {'R106': (80, 20), 'DEW': (W, H), 'R107': (60, 20)}
CW, CH = 140, 40                   # canvas, tiles
SLATEPORT_SIDE = 53                # Route 107 x >= this stay vanilla: Route 108 draws them with gTileset_Slateport
TREES = {0x219, 0x239, 0x23A, 0x242, 0x243, 0x247, 0x287, 0x28E, 0x28F}
BOULDERS = {0x150, 0x151, 0x154, 0x155, 0x158, 0x159, 0x15C, 0x15D, 0x175, 0x176, 0x17D, 0x17E}
TUFTS = [(55, 15, 3, 2), (61, 15, 3, 2), (66, 16, 3, 2)]   # Route 106 cloud-tuft patches: x, y, w, h
def east_land(m, x, y):            # the tree land east of Dewford's sky bay, cliffs and all
    return (m == 'R106' and (x >= 75 and y >= 12 or x >= 73 and y >= 18)) or (m == 'R107' and x <= 9 and y <= 7)
def granite(m, x, y): return m == 'R106' and 26 <= x <= 52 and y >= 11

def ent_kind(e):
    t, pal = e & 0x3FF, e >> 12
    if t == 0: return None
    if t in (0x1C6, 0x1C7): return 'water'
    if 0x1B0 <= t < 0x1C0: return 'rockwater'          # animated water tiles with a rock drawn in
    if t in SAND_TILES and pal == 5: return 'sand'
    if 0x1D0 <= t < 0x1E0: return 'shore'
    return 'keep'

def classify(m, x, y):
    """'.' sky, '#' cloud floor, 'M' raised cloud mound (trees, cliffs), 'R' rock over sky, 'L' rock over cloud floor,
    'G' Granite Cave's rock (vanilla, on cloud), 'S' vanilla (Slateport side). Sea rocks are 'R'."""
    mid, coll, _ = VAN[m][y][x]
    if m == 'R107' and x >= SLATEPORT_SIDE:
        return 'S'
    ks = {ent_kind(e) for e in mt_of(mid)[0]}
    water, rock = bool(ks & {'water', 'rockwater'}), bool(ks & {'keep', 'rockwater'})
    if mid in TREES or (east_land(m, x, y) and mid not in BOULDERS and (rock or not water)):
        return 'M'                         # walkable ones (tree tops) cover the player, as the canopy did
    if water:
        return 'R' if rock else '.'
    if not rock:
        return 'M' if coll else '#'
    if ks & {'sand', 'shore'}:
        return 'L'
    return 'G' if granite(m, x, y) else 'R'

KIND = [[None] * CW for _ in range(CH)]
OWNER = [[None] * CW for _ in range(CH)]
for m, (ox, oy) in ORIGIN.items():
    for y in range(SIZE[m][1]):
        for x in range(SIZE[m][0]):
            KIND[oy + y][ox + x] = MASK[y][x] if m == 'DEW' else classify(m, x, y)
            OWNER[oy + y][ox + x] = (m, x, y)
ev = json.load(open(f'{ROOT}/data/maps/Route106/map.json'))
EVENT_CELLS = {(e['x'], e['y']) for e in ev['object_events'] + ev['bg_events']}
for tx, ty, tw, th in TUFTS:
    for y in range(ty, ty + th):
        for x in range(tx, tx + tw):
            if KIND[y][x] == '#' and VAN['R106'][y][x][1] == 0 and (x, y) not in EVENT_CELLS:
                KIND[y][x] = 'T'
SOLID_KINDS = set('#KMLTG')

def cloud(cx, cy):
    return 0 <= cx < CW and 0 <= cy < CH and KIND[cy][cx] in SOLID_KINDS
def is_border(cx, cy):
    """Does this cell show a map's plain-sky border (no map there, and no connection to a vanilla sea map)?"""
    if 0 <= cx < CW and 0 <= cy < CH:
        return KIND[cy][cx] is None
    return not ((cy < 0 and 0 <= cx < 40) or (cx >= CW and 20 <= cy < 40))   # Route 105 / Route 108

# ---------------------------------------------------------------- the cloud bank
TW = 22                            # thick cloud half-width, px (plus the puffs on its edges)
# Route 106: the centreline runs along y = B106_Y with the sea above, then curves up out of the top edge on a quarter
# circle about (B106_CX, 0), so the thick cloud meets the top edge at x 40-43, just past Route 105.
B106_Y, B106_CX = 72, 600
B107_X = 780                       # Route 107: centreline x, sea to the east
def band_uv(m, X, Y):
    """Local px -> (u along the band, v across it, v > 0 toward the sea). On Route 106's curve u is the arc length at
    the pixel's own radius, so puffs there stay round."""
    if m == 'R107':
        return Y, X - B107_X
    if X <= B106_CX:
        return X, B106_Y - Y
    rho = math.hypot(X - B106_CX, Y)
    return B106_CX + rho * math.atan2(X - B106_CX, Y), B106_Y - rho
# One 64-px stretch of the bank, repeated along it: (u, v, radius) circles in band coordinates.
P = 64
FRINGE = [(8, -TW - 2, 16), (27, -TW + 1, 10), (44, -TW - 3, 14), (59, -TW + 2, 8),   # bulges on the sky side
          (12, TW + 1, 13), (30, TW - 1, 9), (47, TW + 2, 14), (62, TW, 7)]            # ... and on the sea side
LOOSE = {   # small clouds drifting off it, drawn wide across the screen: along the band on Route 106, across it on 107
    'R106': [(15, -TW - 27, 6), (22, -TW - 25, 7.5), (29, -TW - 28, 5.5), (50, -TW - 41, 4.5), (56, -TW - 40, 5.5),
             (23, TW + 21, 5.5), (29, TW + 20, 6.5), (35, TW + 22, 4.5)],
    'R107': [(20, -TW - 21, 5.5), (18, -TW - 29, 7), (21, -TW - 37, 5), (51, -TW - 27, 4), (53, -TW - 34, 5),
             (36, TW + 17, 5), (34, TW + 24, 6), (37, TW + 31, 4)]}
def in_circles(u, v, circles):
    return any(((u - cu + P / 2) % P - P / 2) ** 2 + (v - cv) ** 2 < r * r for cu, cv, r in circles)
ROUTE_WISPS = [(300, 210, 1.1), (1000, 60, .9), (1650, 610, 1.1)]       # open sky, canvas px

# ---------------------------------------------------------------- world art (palette 6 indices; 0 = sea shows through)
SEA, SKY, SKYL, WHITE, SPECK, SHADE, DEEP, RIM = 0, 1, 2, 3, 4, 5, 6, 7
PUFF = [0, 2, 3, 4, 5, 5, 5, 5, 5, 5, 5, 5, 4, 3, 2, 0]   # one puff per 16 px of edge, in world coords
def bump(t, scale): return int(PUFF[int(t) % 16] * scale + .5)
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
def carved(X, Y):
    """Is pixel (X, Y) in the puffy margin where cloud stops at a plain-sky map border?"""
    cx, cy, px, py = X // 16, Y // 16, X % 16, Y % 16
    return ((is_border(cx, cy - 1) and py < 2 + bump(X + 4, .8)) or (is_border(cx, cy + 1) and 15 - py < 3 + bump(X, .8))
            or (is_border(cx - 1, cy) and px < 2 + bump(Y + 4, .8))
            or (is_border(cx + 1, cy) and 15 - px < 2 + bump(Y + 12, .8)))

WX, WY = CW * 16, CH * 16
CELLS = [(cx, cy) for cy in range(CH) for cx in range(CW) if KIND[cy][cx] is not None]
def grid(): return [bytearray(WX) for _ in range(WY)]
solid, puff, sea, raised = grid(), grid(), grid(), grid()

wispg = grid()                         # small clouds in the open sky: Dewford's and a few on the routes
def draw_wisp(wx, wy, k):
    for Y in range(int(wy - 9 * k), int(wy + 9 * k) + 2):
        for X in range(int(wx - 14 * k), int(wx + 14 * k) + 2):
            if 0 <= X < WX and 0 <= Y < WY and any((X - wx - ox * k) ** 2 + ((Y - wy - oy * k) * 1.3) ** 2 < (r * k) ** 2
                                                   for ox, oy, r in [(-7, 1, 4.5), (0, -1, 6), (7, 1, 4.5)]):
                wispg[Y][X] = 1
for wx, wy, k in WISPS:
    draw_wisp(wx + ORIGIN['DEW'][0] * 16, wy + ORIGIN['DEW'][1] * 16, k)
for wx, wy, k in ROUTE_WISPS:
    draw_wisp(wx, wy, k)

def band_px(m, X, Y):
    """'thick' (cloud), 'sea' or 'sky' for a canvas pixel of Route 106/107."""
    u, v = band_uv(m, X - ORIGIN[m][0] * 16, Y - ORIGIN[m][1] * 16)
    # No loose puffs where Route 105's sea would cut them off, or on the curve, where they'd stand upright.
    loose = m == 'R107' or (X < B106_CX + 16 and Y >= 12)       # Route 106's canvas origin is (0, 0)
    if -TW <= v <= TW or in_circles(u, v, FRINGE) or (loose and in_circles(u, v, LOOSE[m])):
        return 'thick'
    return 'sea' if v > 0 else 'sky'
# A rock cell can't layer cloud art, water and the rock, so each 8x8 quarter of it is all sea (animated water under
# the rock) or no sea at all (the cloud bank fills in around the rock).
# Sea rocks in the sky become floating islets like Dewford's. A rock unit is a 2x2 rock or boulder (exactly Dewford's
# islet) or, failing that, a connected clump of rock cells at most 3 rows tall (a bigger formation: a wider islet).
TWO_BY_TWO = {(0x175, 0x176, 0x17D, 0x17E), (0x150, 0x151, 0x158, 0x159), (0x154, 0x155, 0x15C, 0x15D),
              (0x150, 0x155, 0x158, 0x15D), (0x154, 0x151, 0x15C, 0x159)}
SEA_ROCK_MTS = {0x150, 0x151, 0x154, 0x155, 0x158, 0x159, 0x15C, 0x15D, 0x172, 0x174, 0x175, 0x176, 0x17A, 0x17B,
                0x17C, 0x17D, 0x17E, 0x182, 0x184, 0x071, 0x074, 0x079, 0x089, 0x0B4}
def vmid(cx, cy):
    m, x, y = OWNER[cy][cx]
    return VAN[m][y][x][0]
def sea_rock(cx, cy):
    return 0 <= cx < CW and 0 <= cy < CH and KIND[cy][cx] == 'R' and vmid(cx, cy) in SEA_ROCK_MTS
UNITS, _taken = [], set()
for cy in range(CH):
    for cx in range(CW):
        two = [(cx + dx, cy + dy) for dy in (0, 1) for dx in (0, 1)]
        if all(sea_rock(*c) and c not in _taken for c in two) and tuple(vmid(*c) for c in two) in TWO_BY_TWO:
            UNITS.append(set(two)); _taken |= set(two)
for cx, cy in CELLS:                            # row-major, so (cx, cy) is in the clump's top row
    if sea_rock(cx, cy) and (cx, cy) not in _taken:
        unit, todo = set(), [(cx, cy)]
        while todo:
            c = todo.pop()
            if c in unit or c in _taken or not sea_rock(*c) or c[1] >= cy + 3:
                continue
            unit.add(c)
            todo += [(c[0] + 1, c[1]), (c[0] - 1, c[1]), (c[0], c[1] + 1), (c[0], c[1] - 1)]
        UNITS.append(unit); _taken |= unit
# A rock that runs on into a vanilla neighbour (Route 105 above Route 106, the Slateport side of Route 107) stays a
# vanilla rock in the sea, as its other part must.
def into_vanilla(c):
    m, x, y = OWNER[c[1]][c[0]]
    return (m == 'R107' and x == SLATEPORT_SIDE - 1 and VAN[m][y][x + 1][0] != 0x170) \
        or (m == 'R106' and y == 0 and x < len(R105[-1]) and R105[-1][x][0] != 0x170)
FORCE_SEA = {c for u in UNITS if any(into_vanilla(c) for c in u) for c in u}
SEA_Q = {}
for cx, cy in CELLS:
    m = OWNER[cy][cx][0]
    if m in ('R106', 'R107') and KIND[cy][cx] == 'R':
        for q in range(4):
            X0, Y0 = cx * 16 + (q % 2) * 8, cy * 16 + (q // 2) * 8
            SEA_Q[(cx, cy, q)] = (cx, cy) in FORCE_SEA or all(band_px(m, X0 + i % 8, Y0 + i // 8) == 'sea'
                                                              for i in range(64))

for cx, cy in CELLS:
    k, (m, lx, ly) = KIND[cy][cx], OWNER[cy][cx]
    in_band = m in ('R106', 'R107') and k in '.R'
    for Y in range(cy * 16, cy * 16 + 16):
        for X in range(cx * 16, cx * 16 + 16):
            cut = carved(X, Y)
            if not cut and (k in SOLID_KINDS or (k != 'S' and lip(X, Y))):
                solid[Y][X] = 1
                continue
            sea_q = SEA_Q.get((cx, cy, (X % 16 >= 8) + 2 * (Y % 16 >= 8)))
            if in_band:
                b = 'sea' if (cx, cy) in FORCE_SEA else band_px(m, X, Y)
                if b == 'thick' or (b == 'sea' and sea_q is False):
                    puff[Y][X] = not cut
                    continue
                if b == 'sea':
                    sea[Y][X] = 1
            if wispg[Y][X] and not cut and k != 'S' and not sea_q:
                puff[Y][X] = 1

def is_solid(X, Y, g):
    return 0 <= X < WX and 0 <= Y < WY and g[Y][X]
art = [bytearray([SKY]) * WX for _ in range(WY)]
for cx, cy in CELLS:
    for Y in range(cy * 16, cy * 16 + 16):
        for X in range(cx * 16, cx * 16 + 16):
            for g in (solid, puff):
                if not g[Y][X]:
                    continue
                c = floor_px(X, Y) if g is solid else WHITE
                if not is_solid(X, Y + 1, g) or not is_solid(X - 1, Y, g) \
                        or not is_solid(X + 1, Y, g) or not is_solid(X, Y - 1, g):
                    c = RIM                       # soft blue-grey outline
                elif not is_solid(X, Y + 2, g) or not is_solid(X, Y + 3, g):
                    c = DEEP                      # puffy underside
                elif not is_solid(X, Y + 4, g) or not is_solid(X - 1, Y + 1, g) or not is_solid(X + 1, Y + 1, g):
                    c = SHADE
                art[Y][X] = c
            if not solid[Y][X] and not puff[Y][X]:
                if sea[Y][X]:
                    art[Y][X] = SEA
                elif (X % 32, Y % 32) in {(5, 9), (6, 9), (7, 9), (21, 25), (22, 25), (23, 25), (13, 2), (29, 18)}:
                    art[Y][X] = SKYL              # faint glints so open sky isn't one flat tile

def arc(X0, Y0, c, under=None):
    """The top of a puff: a soft 12-px arc, optionally shaded at its ends."""
    for dx in range(12):
        yy = Y0 - [0, 2, 3, 4, 4, 5, 5, 4, 4, 3, 2, 0][dx]
        art[yy][X0 + dx] = c
        if under is not None:
            art[yy + 1][X0 + dx] = under if dx in (0, 11) else c
# Soft puff contours on some open cloud cells, so the ground reads as cloud, not snow.
for cx, cy in CELLS:
    m, lx, ly = OWNER[cy][cx]
    if KIND[cy][cx] != '#' or (lx * 7 + ly * 13) % 4 \
            or (m == 'DEW' and any(p[1] == lx and p[2] in (ly, ly - 1) for p in PROPS_AT)):
        continue
    arc(cx * 16 + 2 + (lx * 5 + ly) % 3, cy * 16 + 9 + (ly * 3 + lx) % 4, SPECK, SHADE)
# Thick cloud: faint billows inside, away from its edges.
for cx, cy in CELLS:
    for Y in range(cy * 16, cy * 16 + 16):
        for X in range(cx * 16, cx * 16 + 16):
            if puff[Y][X] and art[Y][X] == WHITE and not wispg[Y][X]:
                ax, ay = (X - 16 * ((Y // 16) % 2)) % 32, Y % 16
                if 4 <= ax < 16 and ay == 10 - [0, 2, 3, 4, 4, 5, 5, 4, 4, 3, 2, 0][ax - 4] and all(
                        is_solid(X + dx, Y + dy, puff) for dx in (-3, 3) for dy in (-3, 3)):
                    art[Y][X] = SPECK

# Raised cloud mounds (trees and cliffs that became cloud): a bulge into the cell above, a scalloped body, a shadow below.
def mound(cx, cy): return 0 <= cx < CW and 0 <= cy < CH and KIND[cy][cx] == 'M'
for cx, cy in CELLS:
    for Y in range(cy * 16, cy * 16 + 16):
        for X in range(cx * 16, cx * 16 + 16):
            px, py = X % 16, Y % 16
            if not solid[Y][X]:
                continue
            if mound(cx, cy):
                if (not mound(cx, cy + 1) and 15 - py < bump(X + 4, .4)) or (not mound(cx - 1, cy) and px < bump(Y, .3)) \
                        or (not mound(cx + 1, cy) and 15 - px < bump(Y + 8, .3)):
                    continue
                ex, ey, sx = (px if px < 8 else 15 - px), 15 - py, (-1 if px < 8 else 1)   # rounded bottom corners
                if ex < 6 and ey < 6 and not mound(cx + sx, cy) and not mound(cx, cy + 1) \
                        and (5.5 - ex) ** 2 + (5.5 - ey) ** 2 > 36:
                    continue
                raised[Y][X] = 1
            elif mound(cx, cy + 1) and 15 - py < 2 + bump(X + 4, .6) \
                    and (px > 2 or mound(cx - 1, cy + 1)) and (px < 13 or mound(cx + 1, cy + 1)):
                raised[Y][X] = 1
for cx, cy in CELLS:
    for Y in range(cy * 16, cy * 16 + 16):
        for X in range(cx * 16, cx * 16 + 16):
            if raised[Y][X]:
                c = WHITE
                if not is_solid(X, Y + 1, raised) or not is_solid(X - 1, Y, raised) \
                        or not is_solid(X + 1, Y, raised) or not is_solid(X, Y - 1, raised):
                    c = RIM
                elif not is_solid(X, Y + 2, raised):
                    c = DEEP
                elif not is_solid(X, Y + 3, raised) or not is_solid(X, Y + 4, raised):
                    c = SHADE
                else:                         # billows: top halves of circles on a staggered 16 x 8 lattice
                    lx, ly = (X - 8 * ((Y // 8) % 2)) % 16, Y % 8
                    if (lx - 8) ** 2 + (ly - 8) ** 2 in range(30, 42) and ly <= 7:
                        c = SHADE
                art[Y][X] = c
            elif solid[Y][X] and art[Y][X] != RIM and (is_solid(X, Y - 1, raised) or is_solid(X, Y - 2, raised)):
                art[Y][X] = SHADE             # the mound's shadow on the floor below it

# Cloud tufts: three small puffs per tuft cell.
TUFT = ['..7777..', '.733337.', '73333337', '73555537', '.777777.']
for cx, cy in CELLS:
    if KIND[cy][cx] == 'T':
        for ox, oy in ((0, 1), (8, 6), (1, 11)):
            for dy, row in enumerate(TUFT):
                for dx, ch in enumerate(row):
                    if ch != '.':
                        art[cy * 16 + oy + dy][cx * 16 + ox + dx] = int(ch)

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

# Vanilla secondary metatiles Dewford uses unchanged (house door and walls) keep their IDs too.
floor_q = [0xFFFF] * 4                          # placeholder: restyle() only needs to see that sand changes
VANE_BASES = {(p[1], p[2] + 1) for p in PROPS_AT if p[0] == 'vane'}
KEEP_MTS |= {ORIG[y][x][0] for y in range(H) for x in range(W) if MASK[y][x] == 'K' and (x, y) not in VANE_BASES
             and restyle(ORIG[y][x][0])[0] is not None and ORIG[y][x][0] >= 512}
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
    i = next((i for i in range(1, MAX_TILES) if tiles[i] is None), None)
    assert i is not None, 'out of secondary tiles'
    tiles[i] = px; tile_index[px] = 512 + i
    return 512 + i
def art_tile(X, Y):
    return tuple(art[Y + y][X + x] for y in range(8) for x in range(8))
def ground(cx, cy):
    """Bottom-layer entries for a canvas cell, from the world art."""
    return [add_tile(art_tile(cx * 16 + (k % 2) * 8, cy * 16 + (k // 2) * 8)) | SKY_PAL << 12 for k in range(4)]
def overlay(img16, pal):
    """Top-layer entries for a 16x16 grid of palette indices."""
    return [add_tile(tuple(img16[(k // 2) * 8 + y][(k % 2) * 8 + x] for y in range(8) for x in range(8))) | pal << 12
            for k in range(4)]
BLANK = [0, 0, 0, 0]
floor_q = [add_tile(tuple(floor_px((k % 2) * 8 + x, (k // 2) * 8 + y) for y in range(8) for x in range(8))) | SKY_PAL << 12
           for k in range(4)]                    # plain cloud floor quadrants, for restyled buildings

FREE_IDS = [0x200 + i for i in range(len(SMTS)) if 0x200 + i not in KEEP_MTS] + list(range(0x200 + len(SMTS), 0x400))
new_mts, mt_ids = {}, {}
def metatile(entries, attr):
    k = (tuple(entries), attr)
    if k not in mt_ids:
        assert len(mt_ids) < len(FREE_IDS), 'out of metatile IDs'
        mt_ids[k] = FREE_IDS[len(mt_ids)]
        new_mts[mt_ids[k]] = (list(entries), attr)
    return mt_ids[k]
def attr(beh, layer): return beh | layer << 12

def entry_px(e):
    """Pixels of a primary tile or of a tile already in the new secondary tileset, flipped as the entry says."""
    t = e & 0x3FF
    return flip(PTILES[t] if t < 512 else tiles[t - 512], e >> 10 & 1, e >> 11 & 1)
def transplant(ents):
    """Top-layer entries keeping a vanilla metatile's rock/sign pixels and dropping its sand, water and shore."""
    out = []
    for q in range(4):
        cand = []
        for e in (ents[q], ents[4 + q]):
            k = ent_kind(e)
            if k == 'keep':
                assert e & 0x3FF < 512, f'{e:04x}: vanilla secondary tile'
                cand.append(e)
        if len(cand) == 2:
            a, b = (entry_px(c) for c in cand)
            cand = [add_tile(tuple(t or b0 for b0, t in zip(a, b))) | (cand[0] >> 12) << 12]
        out.append(cand[0] if cand else 0)
    return out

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

# ---- Dewford
DX, DY = ORIGIN['DEW']
grid_dew = [[None] * W for _ in range(H)]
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
        gx, gy = x + DX, y + DY
        if m == 'K':
            keep_id, ents, at = restyle(mid)
            if pc and pc[0] == 'vane':
                spr = PROPS['vane']
                img = layer_img(ents)
                stamp(img, spr[:8], 8) if pc[1] == 'top' else stamp(img, spr[8:], 0)
                assert all((e >> 12) in (ROOF_PAL, 0) or not e & 0x3FF for e in ents[4:])
                ents = ents[:4] + overlay(img, ROOF_PAL)
                keep_id = None
            grid_dew[y][x] = ((keep_id if keep_id is not None else metatile(ents, at)), coll, elev)
        elif m == 'D':
            ents, at = mt_of(mid)
            top = [0 if (e & 0x3FF) in range(454, 474) else e for e in ents[4:]]   # drop sand-shore overlays
            grid_dew[y][x] = (metatile(ground(gx, gy) + top, attr(at & 0xFF, COVERED)), coll, elev)
        elif m == '.':
            if pc and pc[0] == 'rock':
                spr = [row[pc[1] * 16:pc[1] * 16 + 16] for row in PROPS['rock'][pc[2] * 16:pc[2] * 16 + 16]]
                grid_dew[y][x] = (metatile(ground(gx, gy) + overlay(spr, PROP_PAL), attr(MB_NORMAL, COVERED)), 1, 1)
            else:
                grid_dew[y][x] = (metatile(ground(gx, gy) + BLANK, attr(MB_OCEAN_WATER, COVERED)), 0, 1)
        else:  # '#'
            if pc is None:
                grid_dew[y][x] = (metatile(ground(gx, gy) + BLANK, attr(MB_NORMAL, COVERED)), 0, 3)
            elif pc[0] == 'vane':      # tip of a vane standing on the roof below
                img = stamp([[0] * 16 for _ in range(16)], PROPS['vane'][:8], 8)
                grid_dew[y][x] = (metatile(ground(gx, gy) + overlay(img, ROOF_PAL), attr(MB_NORMAL, NORMAL)), 0, 3)
            else:
                spr = PROPS[pc[0]][:16] if pc[1] == 'top' else PROPS[pc[0]][16:]
                if pc[1] == 'top':     # walk behind it; it covers the player
                    grid_dew[y][x] = (metatile(ground(gx, gy) + overlay(spr, PROP_PAL), attr(MB_NORMAL, NORMAL)), 0, 3)
                else:                  # solid pole/base, drawn under the player standing in front
                    grid_dew[y][x] = (metatile(ground(gx, gy) + overlay(spr, PROP_PAL), attr(MB_NORMAL, COVERED)), 1, 3)
assert all(m in KEEP_MTS or m < 512 or m in new_mts for row in grid_dew for m, _, _ in row)

plain_sky = metatile([add_tile((SKY,) * 64) | SKY_PAL << 12] * 4 + BLANK, attr(MB_OCEAN_WATER, COVERED))

# ---- Routes 106 and 107
WATER_BOTTOM = PMTS[0x170][:4]
# Islet art: Dewford's 32x32 islet fitted to a unit of w x h cells. Its cap rows stay as they are, its rock body
# stretches down to the unit's bottom edge, and across, its middle 16 px repeat (a wider cap, more drips). A 2x2 unit
# is Dewford's islet exactly; cells of the unit's box that aren't rock stay clear.
def islet_img(w, h):
    W, H, r = 16 * w, 16 * h, PROPS['rock']
    fx = lambda X: X if X < 16 else X - W + 32 if X >= W - 16 else 8 + (X - 16) % 16
    fy = lambda Y: Y if Y < 11 else min(31, 11 + (Y - 11) * 20 // (H - 12))
    return [[r[fy(Y)][fx(X)] for X in range(W)] for Y in range(H)]
ISLET = {}
for u in UNITS:
    if all(SEA_Q[(cx, cy, q)] for cx, cy in u for q in range(4)):
        continue                                # all out in the open sea: stays a vanilla rock
    x0, y0 = min(c[0] for c in u), min(c[1] for c in u)
    w, hh = max(c[0] for c in u) - x0 + 1, max(c[1] for c in u) - y0 + 1
    img = islet_img(w, hh)
    for Y in range(16 * hh):                    # outline it where a gap in the unit clips it: cap shade, dark rock
        for X in range(16 * w):
            if img[Y][X] and (x0 + X // 16, y0 + Y // 16) in u and any(
                    0 <= X + dx < 16 * w and 0 <= Y + dy < 16 * hh and (x0 + (X + dx) // 16, y0 + (Y + dy) // 16) not in u
                    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                img[Y][X] = 13 if img[Y][X] in (12, 13) else 11
    for cx, cy in u:
        i, j = cx - x0, cy - y0
        ISLET[(cx, cy)] = [row[i * 16:i * 16 + 16] for row in img[j * 16:j * 16 + 16]]
def route_block(m, x, y):
    mid, coll, elev = VAN[m][y][x]
    cx, cy = ORIGIN[m][0] + x, ORIGIN[m][1] + y
    k = KIND[cy][cx]
    if k in 'SG':
        return mid, coll, elev
    ents, at = mt_of(mid)
    beh, lt = at & 0xFF, at >> 12
    if beh == MB_SAND:
        beh = MB_NORMAL
    quads = [art_tile(cx * 16 + (q % 2) * 8, cy * 16 + (q // 2) * 8) for q in range(4)]
    n_sea = sum(t.count(SEA) for t in quads)
    art_ents = [add_tile(t) | SKY_PAL << 12 for t in quads] if n_sea < 256 else BLANK
    if k == 'R':
        piece = ISLET.get((cx, cy))
        if piece is None and n_sea == 256:     # a rock out in the open sea: untouched
            return mid, coll, elev
        bottom = [WATER_BOTTOM[q] if SEA_Q[(cx, cy, q)] else art_ents[q] for q in range(4)]
        top = overlay(piece, PROP_PAL) if piece else transplant(ents)
        return metatile(bottom + top, attr(beh, lt)), coll, elev
    if k == 'L':
        assert not n_sea
        return metatile(art_ents + transplant(ents), attr(beh, lt)), coll, elev
    if k == '.':
        if n_sea == 256:
            return mid, coll, elev
        if n_sea:                              # wisps over the (animated) sea
            return metatile(WATER_BOTTOM + art_ents, attr(beh, COVERED)), coll, elev
        return metatile(art_ents + BLANK, attr(beh, COVERED)), coll, elev
    assert not n_sea
    if k == 'M' and not coll:                  # a walkable tree top: the mound covers the player
        return metatile(art_ents + art_ents, attr(beh, NORMAL)), coll, elev
    return metatile(art_ents + BLANK, attr(MB_TALL_GRASS if k == 'T' else beh, COVERED)), coll, elev

route_grids = {m: [[route_block(m, x, y) for x in range(SIZE[m][0])] for y in range(SIZE[m][1])] for m in ('R106', 'R107')}
for m, g in route_grids.items():                 # vanilla secondary metatiles left on the routes must still exist
    assert all(i < 512 or i in KEEP_MTS or i in new_mts for row in g for i, _, _ in row), m

# ---------------------------------------------------------------- write
top_id = max(new_mts) - 0x200 + 1
assert top_id <= 512, f'{top_id} metatiles'
os.makedirs(f'{OUT}/palettes', exist_ok=True)
n = max(top_id, len(SMTS))
mts = [new_mts[0x200 + i][0] if 0x200 + i in new_mts else SMTS[i] if (0x200 + i) in KEEP_MTS else [0] * 8 for i in range(n)]
attrs = [new_mts[0x200 + i][1] if 0x200 + i in new_mts else SATTRS[i] if (0x200 + i) in KEEP_MTS else 0 for i in range(n)]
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
def write_map(lid, g):
    l = LAYOUTS[lid]
    open(f"{ROOT}/{l['blockdata_filepath']}", 'wb').write(
        b''.join(struct.pack('<H', m | c << 10 | e << 12) for row in g for m, c, e in row))
    open(f"{ROOT}/{l['border_filepath']}", 'wb').write(struct.pack('<4H', *[plain_sky] * 4))
write_map('LAYOUT_DEWFORD_TOWN', grid_dew)
write_map('LAYOUT_ROUTE106', route_grids['R106'])
write_map('LAYOUT_ROUTE107', route_grids['R107'])
print(f'tiles used {sum(t is not None for t in tiles)}/{MAX_TILES} (last index {last}); '
      f'metatiles: {len(new_mts)} new, highest id 0x{max(new_mts):03X}; plain sky 0x{plain_sky:03X}')
