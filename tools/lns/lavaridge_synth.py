#!/usr/bin/env python3
"""Late Night Soul: build Lavaridge Town as SAKSHAM's neon synth town.

Writes the secondary tileset gTileset_LavaridgeSynth (data/tilesets/secondary/lavaridge_synth),
Lavaridge Town's map.bin and border.bin, and the door animations
graphics/door_anims/lavaridge_synth_house.png and lavaridge_synth_gym.png.
Needs Pillow:
    ~/Projects/transcribe/.venv/bin/python tools/lns/lavaridge_synth.py

Same method and colors as the Mauville synth city (saksham-town branch, mauville_synth.py).
The vanilla Lavaridge tileset (data/tilesets/secondary/lavaridge) stays untouched; it is the input,
and Mt. Chimney, Jagged Pass, Fiery Path and Magma Hideout keep using it.
The town map comes from ORIG below, so a rerun overwrites Porymap edits to Lavaridge's map.bin:
edit this file instead.

Connected maps draw with the current map's tileset. Route 112 therefore uses this tileset too.
Every metatile it uses, plus the edges of Route 113 and Route 111 that show from Route 112, keeps
its ID, tiles and palette colors here, so those maps look exactly as before. The town's look comes
from four palette slots that nothing on Route 112 or its visible neighbors uses:
  slot 12 (SA): synth copy of primary palettes 0/1/5 (paths, signs, houses, gym).
  slot 11 (SG): synth copy of primary palette 2 (ground, trees, flowers, grass fringes).
  slot  9 (SP): synth copy of Lavaridge palette 8 (hot springs: glowing cyan water, violet sand).
  slot  6 (SR): synth copy of Lavaridge palette 10 (mountain rock). Route 113's edge, as drawn from
                Route 112, uses colors 9, 11 and 12 of slot 6, so those stay; rock pixels in them
                move to colors 1-3 (tile copies).
Metatiles get secondary copies that point at the same tiles with the new palette nibble, so they
cost no tiles. Only remapped house, gym, path and rock tiles take tile slots.
The hot springs are battery-acid green. A neon city wall fills the town's east column (column 19),
with a gate where the path leaves for Route 112; Route 112 itself is not edited.
"""
import json, os, struct
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = f'{ROOT}/data/tilesets/secondary/lavaridge'
OUT = f'{ROOT}/data/tilesets/secondary/lavaridge_synth'
GEN = f'{ROOT}/data/tilesets/primary/general'
DOORS = f'{ROOT}/graphics/door_anims'
TOWN = f'{ROOT}/data/layouts/LavaridgeTown'
MAX_TILES = 503            # gTilesetTiles_LavaridgeSynth is built with -num_tiles 503 (door VRAM after)
ANIM_TILES = set(range(160, 164)) | set(range(288, 296))   # lava and steam: TilesetAnim_Lavaridge writes these
SA, SG, SP, SR = 12, 11, 9, 6

# ---------------------------------------------------------------- palettes
def h(c): return (int(c[1:3], 16), int(c[3:5], 16), int(c[5:7], 16))
T = '#3131FF'  # transparent slot (vanilla Lavaridge's)
SA_COLS = [T,                                            # identical to the Mauville synth city's SA
           '#EDE0FF', '#B9A2F2', '#9580E0', '#7B5CD6',   # 1-4 path / wall light ramp
           '#6334AD', '#4E2394', '#2E1466', '#1A0B3D',   # 5-8 lab grid / lab wall / outlines
           '#4CF2FF', '#1EA6D6',                         # 9-10 cyan glow (windows, screens)
           '#FFB3EC', '#FF4FD8', '#F0329F', '#A0127A',   # 11-14 neon magenta (roof, trim)
           '#3A3194']                                    # 15 ground indigo (grass fringe in paths)
SG_COLS = [T,                                            # identical to the Mauville synth city's SG
           '#7DF9FF', '#33B4D0', '#1E6A9A', '#133A66',   # 1-4 tree greens -> teal/cyan
           '#FF8FE0', '#7A2A80', '#D0309F', '#2A0E3A',   # 5-8 fence wood -> neon magenta posts
           '#FFB3EC', '#FF2E9A', '#B0107A',              # 9-11 flowers -> hot pinks
           '#6334AD', '#3A3194', '#2E2780', '#221A5C']   # 12-15 grass -> indigo floor + grid
SP_COLS = [T,                                            # battery-acid hot springs
           '#F2FFE6', '#C8FF9A',                         # 1-2 steam (animated tiles 288-295)
           '#B6FF6E',                                    # 3 acid highlight (glints added to the water)
           '#9580E0', '#6334AD', '#4E2394', '#2E1466',   # 4-7 pool rim stones -> violet
           '#1A0B3D',                                    # 8 outline
           '#7CFF3A', '#3FBF1F',                         # 9-10 hot spring water -> toxic neon green, rim shade
           '#EDE0FF', '#B9A2F2', '#9580E0', '#7B5CD6',   # 11-14 sand -> the path's lavender ramp
           '#4E2394']                                    # 15 dark sand edge
VAN6 = None  # slot 6 colors 9/11/12 stay vanilla (read below)
SR_COLS = [T,
           '#FF6BD6', '#33205E', '#46307A',              # 1-3 rock colors 9 (ridge glint), 11, 12
           '#7B5CD6', '#7B5CD6',                         # 4-5 grey (5: rock outline highlights)
           '#000000', '#000000', '#000000',              # 6-8 unused
           None,                                         # 9 vanilla (Route 113 edge)
           '#241447',                                    # 10 rock base: darker than the town floor
           None, None,                                   # 11-12 vanilla (Route 113 edge)
           '#170C33', '#0B061F',                         # 13-14 cliff shadow
           '#000000']                                    # 15 unused
ROCK = {9: 1, 11: 2, 12: 3}   # pixel remap for rock tiles moved into slot 6
assert len(SA_COLS) == len(SG_COLS) == len(SP_COLS) == len(SR_COLS) == 16

# ---------------------------------------------------------------- tileset IO
def load_tiles(png):
    im = Image.open(png); px = im.load(); w = im.width // 8
    return [[px[(t % w) * 8 + x, (t // w) * 8 + y] for y in range(8) for x in range(8)]
            for t in range((im.width // 8) * (im.height // 8))]
def load_mts(d):
    mt = open(f'{d}/metatiles.bin', 'rb').read(); at = open(f'{d}/metatile_attributes.bin', 'rb').read()
    return ([list(struct.unpack_from('<8H', mt, i * 16)) for i in range(len(mt) // 16)],
            [struct.unpack_from('<H', at, i * 2)[0] for i in range(len(at) // 2)])
def read_pal(path):
    v = list(map(int, open(path).read().split()[3:51])); return [tuple(v[i * 3:i * 3 + 3]) for i in range(16)]
PTILES, STILES = load_tiles(f'{GEN}/tiles.png'), load_tiles(f'{SRC}/tiles.png')
PMTS, PATTRS = load_mts(GEN)
SMTS, SATTRS = load_mts(SRC)
def mt_of(m): return list(PMTS[m] if m < 512 else SMTS[m - 512])
def attr_of(m): return PATTRS[m] if m < 512 else SATTRS[m - 512]
def tile_px(t): return PTILES[t] if t < 512 else (STILES[t - 512] if t - 512 < len(STILES) else [0] * 64)

LAYOUTS = {l['id']: l for l in json.load(open(f'{ROOT}/data/layouts/layouts.json'))['layouts'] if 'id' in l}
def grid(lid):
    l = LAYOUTS[lid]; b = open(f"{ROOT}/{l['blockdata_filepath']}", 'rb').read()
    v = [x & 0x3FF for x in struct.unpack(f'<{len(b) // 2}H', b)]
    bb = open(f"{ROOT}/{l['border_filepath']}", 'rb').read()
    return l['width'], l['height'], v, [x & 0x3FF for x in struct.unpack(f'<{len(bb) // 2}H', bb)]
def region(lid, xs, ys):
    w, hh, v, _ = grid(lid)
    return {v[y * w + x] for y in ys for x in xs if 0 <= x < w and 0 <= y < hh}

# ---------------------------------------------------------------- what must stay as it is
w, hh, v, border = grid('LAYOUT_ROUTE112')
PROTECT = set(v) | set(border)
# What Route 112 shows of its neighbors (7 cells past its edges), drawn through this tileset:
PROTECT |= region('LAYOUT_ROUTE113', range(60 - 7, 100), range(13, 20))   # up, offset -60
PROTECT |= region('LAYOUT_ROUTE111', range(0, 7), range(20 - 7, 80 + 7))  # right, offset -20
PROTECT_PAL = set(PROTECT)   # these must also keep their colors
# IDs that C code and scripts set by number (metatile_labels.h, gTileset_Lavaridge section).
PROTECT |= {0x206, 0x207, 0x25E, 0x256, 0x271, 0x274}
PROTECT_SEC = {m for m in PROTECT if m >= 512}
USED_COLORS = {}   # slot -> color indices the protected metatiles draw with
for m in PROTECT_PAL:
    for e in mt_of(m):
        USED_COLORS.setdefault(e >> 12, set()).update(tile_px(e & 0x3FF))
for slot in (SA, SG, SP):
    assert not USED_COLORS.get(slot, set()) - {0}, (slot, USED_COLORS.get(slot))
assert USED_COLORS.get(SR, set()) - {0} <= {9, 11, 12}, USED_COLORS.get(SR)

# ---------------------------------------------------------------- vanilla Lavaridge Town
ORIG = """
0671 0671 0671 0671 067b 0674 0674 0674 0674 0674 067c 0671 0671 0671 0671 0671 0671 0671 3618 3618
067b 0674 0674 0674 067a 3271 32ae 32ae 32ae 32ae 0678 0674 0674 0674 0674 0674 0674 0674 0674 0611
0672 067b 0699 069a 069b 069b 329c 069d 0674 329e 067c 0671 0671 0671 064e 064b 064c 064f 0671 3618
0672 0672 06a1 32a3 32bc 32a3 32a3 06a5 064a 0648 0649 064d 0679 0679 0430 0431 0432 0433 0611 0611
0672 0672 06a1 32bb 331d 331d 32bb 06a5 0450 0451 0452 0453 321e 321f 0438 0439 043a 043b 34c6 34c6
0672 0672 06a9 32aa 32a3 32bc 32ac 06ad 0458 0459 045a 045b 35d6 35d7 0460 0441 0442 0443 34c6 34c6
0672 0672 06b1 06b2 06b3 06b3 06b4 06b5 0460 0461 0462 0463 35e6 35e7 3004 3120 3122 3001 3416 3416
0672 0672 32ba 32a8 32a8 32a8 32b9 328a 3001 3120 3122 3001 3004 3004 3001 3120 3122 3001 3001 3001
0672 0672 32a8 3298 32a8 3298 328c 3292 3001 3120 3122 3001 3001 0403 3001 3120 3122 3001 3001 3001
0672 0672 02a8 42a0 02a8 42a0 028a 3001 3001 3120 3121 3119 3119 3119 3119 3121 3121 3119 3119 3119
0672 0672 3291 0291 3291 0291 3292 3001 3001 3128 3129 3129 3129 3129 3129 3129 3129 3129 3129 3129
0672 0672 31aa 31ab 31ab 31ab 31ab 31ac 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001
0672 0672 05b2 05b3 05b3 05b3 05b3 05b4 3001 3001 3001 3008 3009 3009 300a 3008 3009 3009 300a 3001
0672 0672 05b8 05b9 05ba 05b3 05bb 05bc 3001 3001 3001 0410 0411 0411 0412 0410 0411 0411 0412 300e
0672 0672 05c0 05c1 05c2 05c5 05c3 069f 3001 3001 3001 0418 0419 040b 041a 0418 0419 040b 041a 34c6
0672 0672 31c8 31c9 05ca 05cd 05cb 06a7 3001 3001 3001 0420 0421 0413 0422 0420 0421 0413 0422 34c6
0672 0672 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3403 3001 3001 3001 300e 34c6
067f 067f 066d 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 34c6 34c6
0671 0671 0672 066d 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3001 3416 3416
0671 0671 067f 067f 066c 066c 066c 066c 066c 066c 066c 066c 066c 066c 066c 066c 066c 066c 066c 066c
"""
ORIG = [int(x, 16) for x in ORIG.split()]
assert len(ORIG) == 20 * 20
ORIG_BORDER = [0x271] * 4
TOWN_MTS = sorted({v & 0x3FF for v in ORIG} | set(ORIG_BORDER))

# ---------------------------------------------------------------- how each town metatile changes
PC_MART = {r + c for r in (0x28, 0x30, 0x38, 0x40, 0x48, 0x50, 0x58, 0x60) for c in range(4)}  # PC + Mart
PC_MART |= set(range(0x248, 0x250))   # Lavaridge's PC/Mart roof tops merged with the cliff behind
GYM = {r + c for r in (0x1A8, 0x1B0, 0x1B8, 0x1C0, 0x1C8) for c in range(8)}  # General gym building
GYM_SIGN = {0x29F, 0x2A7}             # gym's right corner (palette 5) merged with its sign (palette 1)
GYM |= GYM_SIGN
HOUSES = {r + c for r in (0x08, 0x10, 0x18, 0x20) for c in range(4)}       # General red-roof house
DOOR = {0x19, 0x21}                   # house door, top and bottom (DOOR_SIZE_1x2)

# Gym, ported unchanged from the Mauville synth city: the SAKSHAM LAB look. Lab-wall violet roof
# speckled with the lab grid, a neon magenta top edge, deep violet walls, cyan glass.
GYM_MAP = {1: 2, 2: 4, 3: 5, 4: 6, 5: 7, 6: 7, 7: 8, 8: 8, 9: 9, 10: 10,
           11: 11, 12: 12, 13: 4, 14: 5}
GYM_ROOF = {**GYM_MAP, 2: 12, 6: 13}   # roof tiles (those holding 13/14): neon magenta rim
# Houses (primary palettes 1 and 5). Outline greys shift one shade darker in both, as in Mauville.
OUTLINE = {5: 6, 6: 7, 7: 8}
HOUSE1 = {**OUTLINE, 11: 12, 12: 13, 13: 6, 14: 7}    # red roof -> dark violet, peach trim -> magenta
DOOR1 = {**OUTLINE, 13: 12, 14: 13}                  # red door -> neon magenta (cyan window stays)
HOUSE5 = {**OUTLINE, 2: 9, 3: 9, 4: 10,              # window glass -> cyan glow
          11: 11, 12: 12, 13: 5, 14: 6}              # yellow walls -> violet, light pillars -> pink
PATH5 = {11: 1, 12: 2, 13: 3, 14: 4}                 # sand path yellows -> lavender ramp

def new_entries(m):
    """Entries for town metatile m, as (pal, tile, hflip, vflip, remap or None)."""
    out = []
    for e in mt_of(m):
        t, hf, vf, p = e & 0x3FF, e >> 10 & 1, e >> 11 & 1, e >> 12
        remap = None
        if p == 2:
            p = SG
        elif p == 8:
            p = SP
        elif p == 10:
            p, remap = SR, ROCK
        elif p not in (0, 1, 5) or m in PC_MART:
            pass
        elif m in GYM_SIGN and p == 1:
            p = SA                                     # sign face: plain SA like other signs
        elif m in GYM:
            p, remap = SA, (GYM_ROOF if {13, 14} & set(tile_px(t)) else GYM_MAP)
        elif m in DOOR:
            p, remap = SA, (DOOR1 if p == 1 else HOUSE5 if p == 5 else OUTLINE)
        elif m in HOUSES:
            p, remap = SA, (HOUSE1 if p == 1 else HOUSE5 if p == 5 else OUTLINE)
        elif p == 5:
            p, remap = SA, PATH5
        else:
            p = SA
        out.append((p, t, hf, vf, remap))
    return out

# ---------------------------------------------------------------- build
mts = [list(x) for x in SMTS]; attrs = list(SATTRS)
while len(mts) < 512:
    mts.append([0] * 8); attrs.append(0)
tiles = [list(t) for t in STILES]
while len(tiles) < MAX_TILES:
    tiles.append([0] * 64)

town_sec = {m for m in TOWN_MTS if m >= 512}
free_ids = [m for m in range(512, 1024) if m not in PROTECT and m not in town_sec]
# tile slots still referenced after the rewrite: protected metatiles + town metatiles
def refs(m): return {e & 0x3FF for e in mt_of(m)}
busy = set()
for m in PROTECT_SEC | set(TOWN_MTS):
    busy |= {t - 512 for t in refs(m) if t >= 512}
busy |= ANIM_TILES
free_tiles = [t for t in range(MAX_TILES) if t not in busy]
n_free_tiles = len(free_tiles)

remapped = {}
def remap_tile(t, remap):
    key = (t, tuple(sorted(remap.items())))
    if key not in remapped:
        assert t - 512 not in ANIM_TILES, hex(t)   # animated tiles must keep their slot
        src = tile_px(t)
        px = [remap.get(c, c) if c else 0 for c in src]
        if px == src:
            remapped[key] = t
        else:
            slot = free_tiles.pop(0)
            tiles[slot] = px
            remapped[key] = 512 + slot
    return remapped[key]

ID_MAP = {}
for m in TOWN_MTS:
    ents = []
    for p, t, hf, vf, remap in new_entries(m):
        if remap:
            t = remap_tile(t, remap)
        ents.append(t | hf << 10 | vf << 11 | p << 12)
    if ents == mt_of(m):
        continue
    nid = m if (m >= 512 and m not in PROTECT) else free_ids.pop(0)
    mts[nid - 512] = ents
    attrs[nid - 512] = attr_of(m)
    ID_MAP[m] = nid

# ---------------------------------------------------------------- acid glints on the hot spring
# A few water tiles (all color 9) get highlight pixels in color 3, so the pool shimmers.
GLINT = {'dash': [(1, 2), (2, 2), (3, 2)], 'dot': [(5, 5), (6, 5), (5, 4)],
         'bubble': [(3, 4), (2, 5), (4, 5), (3, 6)], None: []}
GLINT_MTS = {0x31D: ('dash', None, None, 'bubble'), 0x2BB: (None, 'dot', 'dash', None)}
def new_px(t): return PTILES[t] if t < 512 else tiles[t - 512]   # pixels in the tileset being built
def new_tile(px):
    """Slot for a tile with these pixels (reused when an identical one was already made)."""
    key = ('px', tuple(px))
    if key not in remapped:
        slot = free_tiles.pop(0); tiles[slot] = list(px); remapped[key] = 512 + slot
    return remapped[key]
for m, pats in GLINT_MTS.items():
    ents = mts[ID_MAP[m] - 512]
    for q in range(4):
        e = ents[q]; t = e & 0x3FF
        if pats[q] and e >> 12 == SP and set(new_px(t)) == {9}:
            px = list(new_px(t))
            for x, y in GLINT[pats[q]]: px[y * 8 + x] = 3
            ents[q] = (e & ~0x3FF) | new_tile(px)

# ---------------------------------------------------------------- city wall
# A neon wall closes the town's east side (column 19) against Route 112, so the color change
# happens behind it. Column 19 held trees, grass and the cliff foot; wall cells are blocked.
# The path (rows 9-10) stays open as a gate: neon posts end the wall on both sides, and a beam
# on the path cells' top layer (layer type NORMAL, so it draws over the player) forms an archway.
# Drawn in SA: dark violet panels, neon magenta trim, a cyan light strip. Route 112 is untouched.
WALL_X = 19
def art(rows): return [int(c, 16) if c != '.' else 0 for r in rows for c in r]
# Columns: outline 8, magenta trim c, pink glow b, panels, cyan light strip in the middle.
def body_row(y):
    y %= 16
    if y == 0: return '8cb7777777777bc8'                     # panel seam
    if y == 1: return '8cb8888888888bc8'
    if y == 2: return '8cb5555775555bc8'                     # panel top highlight
    if y in (3, 14): return '8cb6666776666bc8'
    if y == 15: return '8cb7777777777bc8'
    strip = '11' if y in (8, 9) else '99'                    # light strip, brightest mid-panel
    l, r = ('6466', '6646') if y in (5, 12) else ('6666', '6666')    # rivets
    return '8cb' + l + strip + r + 'bc8'
CAP = ['8888888888888888', '8cccccccccccccc8', '8cbbbbbbbbbbbbc8']
FACE = ['8cccccccccccccc8', '8bbbbbbbbbbbbbb8',               # south end: top edge trim, then the face
        '8777777777777778', '8777777777777778', '8799999999999978',
        '8777777777777778', '8777777777777778', '8888888888888888']
LAMP_FACE = ['8cccccccccccccc8', '8bbbbbbbbbbbbbb8',
             '8777777cc7777778', '877777c99c777778', '87999c9119c99978',
             '877777c99c777778', '8777777cc7777778', '8888888888888888']
LAMP_TOP = ['8cb6666cc6666bc8', '8cb666c99c666bc8', '8cb66c9119c66bc8',
            '8cb66c9119c66bc8', '8cb666c99c666bc8', '8cb6666cc6666bc8']
WALL_ART = {
    'mid': [body_row(y) for y in range(16)],
    'top': CAP + [body_row(y) for y in range(3, 16)],                       # north end, at the map edge
    'post_n': [body_row(y) for y in range(8)] + LAMP_FACE,                  # gate post above the path
    'post_s': CAP + LAMP_TOP + [body_row(y) for y in range(9, 16)],         # gate post below the path
    'bottom': [body_row(y) for y in range(8)] + FACE,                       # south end, at the map edge
}
for k, rows in WALL_ART.items():
    assert len(rows) == 16 and all(len(r) == 16 for r in rows), (k, [len(r) for r in rows])
BEAM = ['....8c7997c8....' if (y // 4) % 2 == 0 else '....8c7aa7c8....' for y in range(16)]
def quads(rows):
    px = art(rows)
    return [[px[(qy * 8 + y) * 16 + qx * 8 + x] for y in range(8) for x in range(8)] for qy in (0, 1) for qx in (0, 1)]
WALL_IDS = {}
def wall_mt(name, bottom, top, attr):
    nid = free_ids.pop(0); mts[nid - 512] = bottom + top; attrs[nid - 512] = attr; WALL_IDS[name] = nid
    return nid
for name, rows in WALL_ART.items():
    wall_mt(name, [new_tile(q) | SA << 12 for q in quads(rows)], [0] * 4, 0x0000)   # MB_NORMAL; blocked by collision
beam = [(new_tile(q) | SA << 12) if any(q) else 0 for q in quads(BEAM)]
for m in (0x119, 0x129):                       # path top and bottom edge, as in town rows 9-10
    wall_mt(f'gate_{m:x}', mts[ID_MAP[m] - 512][:4], beam, attr_of(m))
WALL_KIND = ['top'] + ['mid'] * 7 + ['post_n', 'gate_119', 'gate_129', 'post_s'] + ['mid'] * 7 + ['bottom']
assert ORIG[9 * 20 + WALL_X] & 0x3FF == 0x119 and ORIG[10 * 20 + WALL_X] & 0x3FF == 0x129
WALL_CELLS = {}      # town cell index -> map.bin value
for y, kind in enumerate(WALL_KIND):
    o = ORIG[y * 20 + WALL_X]
    if kind.startswith('gate'):
        WALL_CELLS[y * 20 + WALL_X] = (o & ~0x3FF) | WALL_IDS[kind]           # collision/elevation kept
    else:
        WALL_CELLS[y * 20 + WALL_X] = (o & 0xF000) | 1 << 10 | WALL_IDS[kind]  # elevation kept, blocked

n_mts = max(len(SMTS), max(list(ID_MAP.values()) + list(WALL_IDS.values())) - 512 + 1)
mts, attrs = mts[:n_mts], attrs[:n_mts]

# ---------------------------------------------------------------- write tileset
os.makedirs(f'{OUT}/palettes', exist_ok=True)
van6 = read_pal(f'{SRC}/palettes/{SR:02d}.pal')
SR_COLS = ['#%02X%02X%02X' % van6[i] if c is None else c for i, c in enumerate(SR_COLS)]
NEW = {SA: SA_COLS, SG: SG_COLS, SP: SP_COLS, SR: SR_COLS}
for i in range(16):
    src = open(f'{SRC}/palettes/{i:02d}.pal', newline='').read()
    if i in NEW:
        src = 'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % h(c) for c in NEW[i])
    open(f'{OUT}/palettes/{i:02d}.pal', 'w', newline='').write(src)
im0 = Image.open(f'{SRC}/tiles.png'); w = im0.width // 8
rows = (MAX_TILES + w - 1) // w
im = Image.new('P', (im0.width, rows * 8)); im.putpalette(im0.getpalette()); px = im.load()
for n, t in enumerate(tiles):
    for i, c in enumerate(t):
        px[(n % w) * 8 + i % 8, (n // w) * 8 + i // 8] = c
im.save(f'{OUT}/tiles.png')
open(f'{OUT}/metatiles.bin', 'wb').write(b''.join(struct.pack('<8H', *m) for m in mts))
open(f'{OUT}/metatile_attributes.bin', 'wb').write(b''.join(struct.pack('<H', a) for a in attrs))

# ---------------------------------------------------------------- town map (collision/elevation kept)
out = [(v & ~0x3FF) | ID_MAP.get(v & 0x3FF, v & 0x3FF) for v in ORIG]
for i, val in WALL_CELLS.items(): out[i] = val
open(f'{TOWN}/map.bin', 'wb').write(struct.pack('<400H', *out))
bout = [(v & ~0x3FF) | ID_MAP.get(v & 0x3FF, v & 0x3FF) for v in ORIG_BORDER]
open(f'{TOWN}/border.bin', 'wb').write(struct.pack('<4H', *bout))

# ---------------------------------------------------------------- door animations
def recolor(src, dst, pick):
    d = Image.open(f'{DOORS}/{src}'); dd = d.copy(); dp = dd.load()
    for ty in range(0, d.height, 8):       # per 8x8 tile, same choice as the map tiles
        for tx in range(0, d.width, 8):
            blk = [dp[tx + x, ty + y] for y in range(8) for x in range(8)]
            remap = pick(blk)
            for y in range(8):
                for x in range(8):
                    c = dp[tx + x, ty + y]; dp[tx + x, ty + y] = remap.get(c, c) if c else 0
    dd.save(f'{DOORS}/{dst}')
recolor('general.png', 'lavaridge_synth_house.png', lambda blk: DOOR1)
recolor('gym.png', 'lavaridge_synth_gym.png', lambda blk: GYM_ROOF if {13, 14} & set(blk) else GYM_MAP)

print('wall metatiles:', len(WALL_IDS))
print('town metatiles changed:', len(ID_MAP), ' new IDs:', sum(1 for k, v in ID_MAP.items() if k != v))
print('remapped tiles:', sum(1 for k, v in remapped.items() if v != k[0]), ' free tiles left:', len(free_tiles),
      'of', n_free_tiles, ' free IDs left:', len(free_ids), ' metatiles:', n_mts)
for k in sorted(ID_MAP): print(f'  {k:#05x} -> {ID_MAP[k]:#05x}', end='')
print()
# src/field_door.c animates these copies by ID (METATILE_LavaridgeSynth_Door*): keep them in step.
assert ID_MAP[0x21] == 0x232 and ID_MAP[0x1CD] == 0x2A2, (hex(ID_MAP[0x21]), hex(ID_MAP[0x1CD]))
