#!/usr/bin/env python3
"""Late Night Soul: build SAKSHAM's neon synth district: Lavaridge Town, the part of Route 112
next to it, and Jagged Pass.

Writes the secondary tileset gTileset_LavaridgeSynth (data/tilesets/secondary/lavaridge_synth),
Lavaridge Town's map.bin and border.bin, Route 112's map.bin, the door animations
graphics/door_anims/lavaridge_synth_house.png and lavaridge_synth_gym.png, and Jagged Pass's
tileset gTileset_JaggedSynth (data/tilesets/secondary/jagged_synth) and map.bin.
Needs Pillow:
    ~/Projects/transcribe/.venv/bin/python tools/lns/lavaridge_synth.py

Same method and colors as the Mauville synth city (saksham-town branch, mauville_synth.py).
The vanilla Lavaridge tileset (data/tilesets/secondary/lavaridge) stays untouched; it is the input,
and Mt. Chimney, Fiery Path and Magma Hideout keep using it.
The town map comes from ORIG below, Route 112 and Jagged Pass from tools/lns/vanilla/, so a rerun
overwrites Porymap edits to those three map.bin files: edit this file or the vanilla inputs instead.

Connected maps draw with the current map's tileset. Route 112 therefore uses this tileset too.
Every metatile vanilla Route 112 uses, plus the edges of Route 113 and Route 111 that show from
Route 112, keeps its ID, tiles and palette colors here, so everything outside the district looks
exactly as before; the district's cells on Route 112 take synth copies at new IDs. The town's look comes
from four palette slots that nothing on Route 112 or its visible neighbors uses:
  slot 12 (SA): synth copy of primary palettes 0/1/5 (paths, signs, houses, gym).
  slot 11 (SG): synth copy of primary palette 2 (ground, trees, flowers, grass fringes).
  slot  9 (SP): synth copy of Lavaridge palette 8 (hot springs: glowing cyan water, violet sand).
  slot  6 (SR): synth copy of Lavaridge palette 10 (mountain rock). Route 113's edge, as drawn from
                Route 112, uses colors 9, 11 and 12 of slot 6, so those stay; rock pixels in them
                move to colors 1-3 (tile copies).
Metatiles get secondary copies that point at the same tiles with the new palette nibble, so they
cost no tiles. Only remapped house, gym, path and rock tiles take tile slots.
The hot springs are battery-acid green. A neon city wall with gates closes the district off on
Route 112 (see "synth district" and "city wall" below), so the colors change behind it.
"""
import json, os, struct
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = f'{ROOT}/data/tilesets/secondary/lavaridge'
OUT = f'{ROOT}/data/tilesets/secondary/lavaridge_synth'
GEN = f'{ROOT}/data/tilesets/primary/general'
DOORS = f'{ROOT}/graphics/door_anims'
TOWN = f'{ROOT}/data/layouts/LavaridgeTown'
R112 = f'{ROOT}/data/layouts/Route112'
JAGGED = f'{ROOT}/data/layouts/JaggedPass'
JOUT = f'{ROOT}/data/tilesets/secondary/jagged_synth'
VAN = f'{ROOT}/tools/lns/vanilla'   # vanilla Route 112 and Jagged Pass maps: the inputs, never written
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
VANILLA_BLOCKS = {'LAYOUT_ROUTE112': f'{VAN}/Route112_map.bin', 'LAYOUT_JAGGED_PASS': f'{VAN}/JaggedPass_map.bin'}
def grid(lid):
    l = LAYOUTS[lid]; b = open(VANILLA_BLOCKS.get(lid, f"{ROOT}/{l['blockdata_filepath']}"), 'rb').read()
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
# Primary palette 3 (stairs, route signs) has no free slot of its own: its tiles move into SA.
# Greys -> lavender ramp, browns -> violet ramp, greens -> ground indigo.
P3 = {1: 1, 2: 2, 3: 3, 4: 4, 5: 5, 6: 15, 7: 5, 8: 8, 9: 2, 10: 3, 11: 4, 12: 5, 13: 6, 14: 7, 15: 15}

def new_entries(m, district=False):
    """Entries for town or district metatile m, as (pal, tile, hflip, vflip, remap or None).
    Palette 3 moves only for district metatiles: the town's hot springs keep their vanilla pal 3 parts."""
    out = []
    for e in mt_of(m):
        t, hf, vf, p = e & 0x3FF, e >> 10 & 1, e >> 11 & 1, e >> 12
        remap = None
        if p == 3 and district:
            p, remap = SA, P3
        elif p == 2:
            p = SG
        elif p == 8:
            p = SP
        elif p == 10:
            p, remap = SR, ROCK
        elif p not in (0, 1, 5) or (m in PC_MART and not district):
            pass                                       # (Route 112 uses 0x40 as a fence-end tree)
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

# ---------------------------------------------------------------- synth district on Route 112
# Route 112 south of the plateau's fence line and west of the junction joins the town: the plaza
# with the Fiery Path entrance and the Mt. Chimney sign, the stairs, the junction below them, and the
# pocket by Lavaridge with the Jagged Pass entrance and the ledges. A neon city wall closes it off:
#   row 30, x 0-30: across the mountain, along the fence the Magma grunts guard; the fence gap
#                   (x 26-27, where the grunts stand) becomes the gate up to the cable car.
#   x 30, rows 31-41 and row 42, x 25-30: down the cliffs east of the plaza, then west above the grass.
#   x 25, rows 43-59: across the path to Route 111, with a gate on the path (rows 50-51).
# Everything outside keeps its vanilla metatile IDs, so it looks exactly as before, and Route 111
# (sees x 33-39) and Route 113 (sees rows 0-6) never see a synth cell.
R112_W, R112_H = 40, 60
def in_district(x, y): return (31 <= y <= 41 and x <= 29) or (42 <= y <= 59 and x <= 24)
_, _, R112_V, _ = grid('LAYOUT_ROUTE112')
DISTRICT_MTS = sorted({R112_V[y * R112_W + x] for y in range(R112_H) for x in range(R112_W) if in_district(x, y)})
for m in DISTRICT_MTS:
    if m in ID_MAP:
        continue
    ents = []
    for p, t, hf, vf, remap in new_entries(m, district=True):
        if remap:
            t = remap_tile(t, remap)
        ents.append(t | hf << 10 | vf << 11 | p << 12)
    if ents == mt_of(m):
        continue
    nid = free_ids.pop(0)                      # every Route 112 metatile is protected: new ID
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
# The neon wall around the district (see "synth district" above), so the color change happens
# behind it, never as a gradient. Drawn in SA: dark violet panels, neon magenta trim, a cyan light
# strip. Wall cells are blocked; their elevation is kept. Runs north-south are a top-down strip
# ('mid'), runs east-west the same strip turned ('h_mid'); lamp towers mark corners and gate posts.
# Gates keep the cell's collision, elevation and behavior:
#   path gate (x 25, rows 50-51): synth path under a beam on the top layer (layer type NORMAL, so it
#     draws over the player), between lamp posts, as the town's old east gate had;
#   fence gate (row 30, x 26-27, where the Magma grunts stand): synth ground with a glowing
#     threshold on the top layer, layer type COVERED so it draws under the grunts and the player.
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
MID = [body_row(y) for y in range(16)]
TOWER = CAP + ['8cb6666cc6666bc8', '8cb666c99c666bc8', '8cb66c9119c66bc8', '8cb6c911119c6bc8',
               '8cb6c911119c6bc8', '8cb66c9119c66bc8', '8cb666c99c666bc8', '8cb6666cc6666bc8',
               '8cbbbbbbbbbbbbc8', '8cccccccccccccc8', '8777779999777778', '8777777777777778',
               '8888888888888888'][:13]
WALL_ART = {
    'mid': MID,
    'h_mid': [''.join(MID[x][y] for x in range(16)) for y in range(16)],   # the strip, turned
    'tower': TOWER,                                                         # corner / gate post
    'post_n': [body_row(y) for y in range(8)] + LAMP_FACE,                  # gate post above the path
    'post_s': CAP + LAMP_TOP + [body_row(y) for y in range(9, 16)],         # gate post below the path
    'bottom': [body_row(y) for y in range(8)] + FACE,                       # south end, at the map edge
}
for k, rows in WALL_ART.items():
    assert len(rows) == 16 and all(len(r) == 16 for r in rows), (k, [len(r) for r in rows])
BEAM = ['....8c7997c8....' if (y // 4) % 2 == 0 else '....8c7aa7c8....' for y in range(16)]
THRESHOLD = ['................'] * 6 + ['8888888888888888', 'a9a9a9a9a9a9a9a9', '9a9a9a9a9a9a9a9a',
                                        'cccccccccccccccc'] + ['................'] * 6
def quads(rows):
    px = art(rows)
    return [[px[(qy * 8 + y) * 16 + qx * 8 + x] for y in range(8) for x in range(8)] for qy in (0, 1) for qx in (0, 1)]
def layer(rows): return [(new_tile(q) | SA << 12) if any(q) else 0 for q in quads(rows)]
WALL_IDS = {}
def wall_mt(name, bottom, top, attr):
    nid = free_ids.pop(0); mts[nid - 512] = bottom + top; attrs[nid - 512] = attr; WALL_IDS[name] = nid
    return nid
for name, rows in WALL_ART.items():
    wall_mt(name, layer(rows), [0] * 4, 0x0000)   # MB_NORMAL; blocked by collision
for m in (0x119, 0x129):                           # path top and bottom edge
    wall_mt(f'gate_{m:x}', mts[ID_MAP[m] - 512][:4], layer(BEAM), attr_of(m))
assert all(e & 0x3FF == 0 for e in mt_of(0x271)[4:]) and attr_of(0x271) >> 12 == 0
wall_mt('h_gate', mts[ID_MAP[0x271] - 512][:4], layer(THRESHOLD), attr_of(0x271) | 1 << 12)   # COVERED

WALL_KIND = {}       # Route 112 (x, y) -> wall piece
for x in range(0, 31): WALL_KIND[(x, 30)] = 'h_mid'
WALL_KIND.update({(25, 30): 'tower', (26, 30): 'h_gate', (27, 30): 'h_gate', (28, 30): 'tower', (30, 30): 'tower'})
for y in range(31, 42): WALL_KIND[(30, y)] = 'mid'
for x in range(25, 31): WALL_KIND[(x, 42)] = 'h_mid'
WALL_KIND.update({(25, 42): 'tower', (30, 42): 'tower'})
for y in range(43, 60): WALL_KIND[(25, y)] = 'mid'
WALL_KIND.update({(25, 49): 'post_n', (25, 50): 'gate_119', (25, 51): 'gate_129', (25, 52): 'post_s', (25, 59): 'bottom'})
assert not any(in_district(x, y) for x, y in WALL_KIND)
GATE_SRC = {'gate_119': 0x119, 'gate_129': 0x129, 'h_gate': 0x271}
for (x, y), k in WALL_KIND.items():
    assert k not in GATE_SRC or R112_V[y * R112_W + x] == GATE_SRC[k], (x, y, k)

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
open(f'{TOWN}/map.bin', 'wb').write(struct.pack('<400H', *out))
bout = [(v & ~0x3FF) | ID_MAP.get(v & 0x3FF, v & 0x3FF) for v in ORIG_BORDER]
open(f'{TOWN}/border.bin', 'wb').write(struct.pack('<4H', *bout))

# ---------------------------------------------------------------- Route 112 map
# District cells take their synth copies, wall cells their wall piece; everything else stays.
r112 = list(struct.unpack(f'<{R112_W * R112_H}H', open(f'{VAN}/Route112_map.bin', 'rb').read()))
NEWLY_BLOCKED = []
for i, v in enumerate(r112):
    x, y = i % R112_W, i // R112_W
    if (x, y) in WALL_KIND:
        k = WALL_KIND[(x, y)]
        if k in GATE_SRC:
            r112[i] = (v & ~0x3FF) | WALL_IDS[k]                   # collision/elevation kept
        else:
            if not v >> 10 & 3: NEWLY_BLOCKED.append((x, y))
            r112[i] = (v & 0xF000) | 1 << 10 | WALL_IDS[k]          # elevation kept, blocked
    elif in_district(x, y):
        r112[i] = (v & ~0x3FF) | ID_MAP.get(v & 0x3FF, v & 0x3FF)
open(f'{R112}/map.bin', 'wb').write(struct.pack(f'<{len(r112)}H', *r112))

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

# ---------------------------------------------------------------- Jagged Pass
# Jagged Pass connects to no map (warps only), so it gets its own secondary tileset,
# gTileset_JaggedSynth: vanilla Lavaridge's metatiles and tiles (graphics.h points it at
# gTilesetTiles_Lavaridge) with synth palettes at the same color indices. Every secondary metatile
# keeps its ID, so the IDs that scripts and C set on this map (Magma Hideout door and rock wall,
# ash grass, cut grass) draw in synth colors with no script change. Slots 8-11 are recolored in place;
# primary palettes 2 (trees, grass) and 3 (boulders) get synth copies in slots 12 and 7, and entries
# using them point there. Primary metatiles on the map get secondary copies at appended IDs.
# Rock colors 9-14, light to dark like vanilla's ramp (the town's SR order made the rock face
# darker than its own highlights, which read as murky), with wide steps for clear ledges.
J_ROCK = ['#FF9BE6', '#A587F0', '#7A5AD0', '#5638A6', '#33206E', '#140A33']
J_COLS = {
    7: [T, '#EDE0FF', '#B9A2F2', '#9580E0', '#7B5CD6', '#6334AD',   # primary 3: greys -> lavender
        '#2E2780', '#3A3194', '#1A0B3D',                         # greens -> indigo, outline
        '#B9A2F2', '#9580E0', '#7B5CD6', '#6334AD', '#4E2394', '#2E1466', '#3A3194'],   # browns -> violet
    8: SP_COLS,                                                    # wooden steps -> lavender (as the springs' sand)
    9: [T, '#EDE0FF', '#B9A2F2', '#9580E0', '#7B5CD6', '#4E2394',   # ash browns -> lavender/violet
        '#2E1466', '#1A0B3D', '#000000', '#000000', '#000000',
        '#133A66', '#6334AD', '#3A3194', '#2E2780', '#221A5C'],     # greens -> SG's indigo floor
    10: [T, '#EDE0FF', '#B9A2F2', '#9580E0', '#7B5CD6', '#7B5CD6',  # mountain rock, as SR in the town
         '#000000', '#000000', '#000000',
         *J_ROCK, '#3A3194'],
    11: [T, '#EDE0FF', '#B9A2F2', '#7B5CD6', '#4E2394', '#000000',  # ash trees and rock edges
         '#2E1466', '#000000', '#0B061F',
         *J_ROCK, '#2E1466'],
    12: SG_COLS,                                                   # primary 2: trees, grass
}
J_PAL = {2: 12, 3: 7}
assert all(len(c) == 16 for c in J_COLS.values())
def jswap(ents): return [(e & 0x0FFF) | J_PAL.get(e >> 12, e >> 12) << 12 for e in ents]
jm = [jswap(m) for m in SMTS]; ja = list(SATTRS)
jv = list(struct.unpack('<1380H', open(f'{VAN}/JaggedPass_map.bin', 'rb').read()))   # 30 x 46
jb = list(struct.unpack('<4H', open(f'{VAN}/JaggedPass_border.bin', 'rb').read()))
J_COPY = {}
for m in sorted({v & 0x3FF for v in jv + jb if v & 0x3FF < 512}):
    for e in PMTS[m]:
        assert e >> 12 in J_PAL or not any(tile_px(e & 0x3FF)), (hex(m), e >> 12)   # only pal 2/3 draw
    J_COPY[m] = 512 + len(jm); jm.append(jswap(PMTS[m])); ja.append(PATTRS[m])
assert len(jm) <= 512
os.makedirs(f'{JOUT}/palettes', exist_ok=True)
for i in range(16):
    src = open(f'{SRC}/palettes/{i:02d}.pal', newline='').read()
    if i in J_COLS:
        src = 'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % h(c) for c in J_COLS[i])
    open(f'{JOUT}/palettes/{i:02d}.pal', 'w', newline='').write(src)
open(f'{JOUT}/metatiles.bin', 'wb').write(b''.join(struct.pack('<8H', *m) for m in jm))
open(f'{JOUT}/metatile_attributes.bin', 'wb').write(b''.join(struct.pack('<H', a) for a in ja))
def jmap(vals): return [(v & ~0x3FF) | J_COPY.get(v & 0x3FF, v & 0x3FF) for v in vals]
open(f'{JAGGED}/map.bin', 'wb').write(struct.pack('<1380H', *jmap(jv)))
open(f'{JAGGED}/border.bin', 'wb').write(struct.pack('<4H', *jmap(jb)))

print('Route 112 district metatiles:', len(DISTRICT_MTS), ' wall cells:', len(WALL_KIND),
      ' walkable -> blocked:', NEWLY_BLOCKED)
print('Jagged Pass: primary metatiles copied:', len(J_COPY), ' metatiles:', len(jm))
print('wall metatiles:', len(WALL_IDS))
print('town metatiles changed:', len(ID_MAP), ' new IDs:', sum(1 for k, v in ID_MAP.items() if k != v))
print('remapped tiles:', sum(1 for k, v in remapped.items() if v != k[0]), ' free tiles left:', len(free_tiles),
      'of', n_free_tiles, ' free IDs left:', len(free_ids), ' metatiles:', n_mts)
for k in sorted(ID_MAP): print(f'  {k:#05x} -> {ID_MAP[k]:#05x}', end='')
print()
# src/field_door.c animates these copies by ID (METATILE_LavaridgeSynth_Door*): keep them in step.
assert ID_MAP[0x21] == 0x232 and ID_MAP[0x1CD] == 0x2A2, (hex(ID_MAP[0x21]), hex(ID_MAP[0x1CD]))
