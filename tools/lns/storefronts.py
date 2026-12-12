#!/usr/bin/env python3
"""Put Shivi's WAWA (Pokémon Center) and POTION KING (Poké Mart) storefronts in every town.

One-shot: run once from the repo root on a tree whose towns still have the vanilla
Center and Mart (doors on General metatiles 0x061 / 0x041). Needs Pillow.

Why it's built this way
- Shivi drew both stores for Oldale (commit f68eddf23f) in a one-town copy of the General
  tileset whose palettes 3 and 4 she replaced. Every other map uses those palettes for
  cliffs and water, so the copy can't be shared. This script moves the art into General.
- Palette: both stores share one 15-colour palette in BG slot 12, which no host town's
  tileset uses. Battle Frontier's tilesets did use slot 12; their slot-12 palette moves to
  slot 7. Lavaridge's synth tileset needs slot 12 for itself, so the store palette's colour
  ORDER matches that synth palette shade for shade: in Lavaridge the stores show up in neon.
- Tiles: General has room for about 90 new 8x8 tiles once the vanilla Center and Mart art
  (no longer placed anywhere) is reclaimed. Shivi's art needs 106; mirroring each store's
  right half from its left half (signs excepted) brings it to 82.
- Ground: the building sits on the top tile layer. Cells with see-through pixels get a copy
  in the town's own tileset whose bottom layer is that town's ground, so no grass patches
  show up on sand or pavement.
- Each vanilla 4x4 building becomes the 5x4 store with the door on the same tile, so warps
  don't move. The extra column is on the left.
"""
import io
import json
import re
import struct
import subprocess
from collections import Counter

from PIL import Image

SRC = 'f68eddf23f'
WS = 'data/tilesets/primary/general_wawa/'
GEN = 'data/tilesets/primary/general/'
SLOT = 12
SYNTH_PAL = 'data/tilesets/secondary/lavaridge_synth/palettes/12.pal'
DOOR_PC, DOOR_MART = 0x061, 0x041
GRASS = 0x001
FREE_TILE_RANGES = [(0, 416), (416, 432), (462, 464), (474, 480), (490, 496), (502, 508)]  # skips animated tiles
MOVE_SLOT = {'gTileset_BattleFrontierOutsideWest': 7, 'gTileset_BattleFrontierOutsideEast': 7}

PAL15 = [(24, 32, 48), (123, 65, 65), (197, 65, 65), (222, 106, 98), (238, 148, 115),
         (206, 181, 165), (247, 239, 206), (107, 132, 181), (148, 173, 214), (16, 72, 88),
         (32, 152, 168), (184, 144, 48), (240, 208, 64), (144, 160, 168), (208, 216, 216)]
OVERRIDE = {(80, 88, 104): (24, 32, 48), (16, 112, 128): (16, 72, 88), (164, 98, 90): (123, 65, 65)}

HDR = open('src/data/tilesets/headers.h').read()
MTH = open('src/data/tilesets/metatiles.h').read()
GFX = open('src/data/tilesets/graphics.h').read() + open('src/graphics.c').read()


def git(path):
    return subprocess.run(['git', 'show', f'{SRC}:{path}'], capture_output=True, check=True).stdout


def u16(b):
    return list(struct.unpack('<%dH' % (len(b) // 2), b))


def pack(v):
    return struct.pack('<%dH' % len(v), *v)


def read_pal(text):
    return [tuple(map(int, l.split())) for l in text.replace('\r', '').split('\n')[3:19]]


def write_pal(path, cols):
    open(path, 'w', newline='').write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in cols))


def tileset_files(ts):
    body = re.search(r'\b%s\s*=\s*\{(.*?)\};' % ts, HDR, re.S).group(1)
    msym = re.search(r'\.metatiles\s*=\s*(\w+)', body).group(1)
    asym = re.search(r'\.metatileAttributes\s*=\s*(\w+)', body).group(1)
    psym = re.search(r'\.palettes\s*=\s*(\w+)', body).group(1)
    mt = re.search(r'%s\[\]\s*=\s*INCBIN_U16\("([^"]+)"' % msym, MTH).group(1)
    at = re.search(r'%s\[\]\s*=\s*INCBIN_U16\("([^"]+)"' % asym, MTH).group(1)
    pal_dir = re.search(r'%s\[\]\[16\]\s*=\s*\{\s*INCGFX_U16\("([^"]+)/00\.pal"' % psym, GFX, re.S).group(1)
    return mt, at, pal_dir


def flip(px, h, v):
    rows = [px[i * 8:i * 8 + 8] for i in range(8)]
    if h:
        rows = [r[::-1] for r in rows]
    if v:
        rows = rows[::-1]
    return tuple(c for r in rows for c in r)


def main():
    layouts = json.load(open('data/layouts/layouts.json'))['layouts']
    gen_layouts = [l for l in layouts if l.get('primary_tileset') == 'gTileset_General']

    # ---------------- Shivi's art -> 15 colours -> mirrored ----------------
    w_tiles = Image.open(io.BytesIO(git(WS + 'tiles.png'))).load()
    w_mt = u16(git(WS + 'metatiles.bin'))
    w_attr = u16(git(WS + 'metatile_attributes.bin'))
    w_pal = {i: read_pal(git(WS + 'palettes/%02d.pal' % i).decode()) for i in range(6)}
    oldale = u16(git('data/layouts/OldaleTown/map.bin'))

    def near15(c):
        c = OVERRIDE.get(c, c)
        return 1 + min(range(15), key=lambda i: sum((a - b) ** 2 for a, b in zip(c, PAL15[i])))

    def store(x0, y0, keep):
        cells = [[oldale[(y0 + y) * 20 + x0 + x] for x in range(5)] for y in range(4)]
        im = [[0] * 80 for _ in range(64)]
        for by in range(4):
            for bx in range(5):
                e = w_mt[(cells[by][bx] & 0x3FF) * 8:][:8]
                for q in range(4):
                    v = e[4 + q]
                    t, hf, vf, p = v & 0x3FF, v >> 10 & 1, v >> 11 & 1, v >> 12
                    for y in range(8):
                        for x in range(8):
                            sx, sy = (7 - x if hf else x), (7 - y if vf else y)
                            c = w_tiles[(t % 16) * 8 + sx, (t // 16) * 8 + sy]
                            if c:
                                im[by * 16 + (q // 2) * 8 + y][bx * 16 + (q % 2) * 8 + x] = near15(w_pal[p][c])
        for y in range(64):
            for x in range(40, 80):
                if not keep(x, y):
                    im[y][x] = im[y][79 - x]
        return cells, im

    stores = {
        'wawa': store(4, 13, lambda x, y: 16 <= y < 48 and x < 56),  # gable sign
        'pk': store(12, 3, lambda x, y: 16 <= y < 40),               # sign band
    }

    # Order the palette so index i is the same shade rank as the synth palette's index i.
    synth = read_pal(open(SYNTH_PAL).read())
    lum = lambda c: 0.299 * c[0] + 0.587 * c[1] + 0.114 * c[2]
    s_rank = sorted(range(1, 16), key=lambda i: lum(PAL15[i - 1]))
    a_rank = sorted(range(1, 16), key=lambda i: lum(synth[i]))
    order = dict(zip(s_rank, a_rank))
    store_pal = [(0, 0, 0)] * 16
    for s, a in order.items():
        store_pal[a] = PAL15[s - 1]
    for _, im in stores.values():
        for row in im:
            for x, c in enumerate(row):
                row[x] = order[c] if c else 0

    # ---------------- which General tiles/metatiles stay in use ----------------
    gm = u16(open(GEN + 'metatiles.bin', 'rb').read())
    ga = u16(open(GEN + 'metatile_attributes.bin', 'rb').read())
    labels = re.findall(r'#define METATILE_(\w+?)_\w+\s+(0x[0-9A-Fa-f]+)',
                        open('include/constants/metatile_labels.h').read())
    gen_labels = {int(v, 16) for p, v in labels if p == 'General' and int(v, 16) not in (DOOR_PC, DOOR_MART)}

    maps = {}   # layout id -> (layout, blocks, doors)
    placed = {}
    for l in gen_layouts:
        v = u16(open(l['blockdata_filepath'], 'rb').read())
        W = l['width']
        doors = [(i % W, i // W, 'wawa' if (x & 0x3FF) == DOOR_PC else 'pk')
                 for i, x in enumerate(v) if (x & 0x3FF) in (DOOR_PC, DOOR_MART)]
        if l['id'] == 'LAYOUT_OLDALE_TOWN':  # already holds Shivi's stores
            doors = [(6, 16, 'wawa'), (14, 6, 'pk')]
        maps[l['id']] = (l, v, doors)
        kept = list(v)
        for dx, dy, _ in doors:
            for y in range(dy - 3, dy + 1):
                for x in range(dx - 2, dx + 3):
                    kept[y * W + x] = GRASS
        s = placed.setdefault(l['secondary_tileset'], set())
        s |= {x & 0x3FF for x in kept} | {x & 0x3FF for x in u16(open(l['border_filepath'], 'rb').read())}

    sec_mt = {}
    used_tiles = set()
    for m in gen_labels:
        used_tiles |= {e & 0x3FF for e in gm[m * 8:m * 8 + 8]}
    for sec, ms in placed.items():
        if not sec.startswith('gTileset_'):
            continue
        sm = u16(open(tileset_files(sec)[0], 'rb').read())
        sec_mt[sec] = sm
        ms = ms | {int(v, 16) for p, v in labels if p == sec.replace('gTileset_', '')}
        for m in ms:
            ents = gm[m * 8:m * 8 + 8] if m < 512 else sm[(m - 512) * 8:(m - 512) * 8 + 8]
            used_tiles |= {e & 0x3FF for e in ents if (e & 0x3FF) < 512}
    free_tiles = [t for a, b in FREE_TILE_RANGES for t in range(a, b) if t not in used_tiles]
    placed_gen = set().union(*placed.values())
    free_mt = [m for m in range(1, 512) if m not in placed_gen and m not in gen_labels
               and m not in (DOOR_PC, DOOR_MART)]

    # ---------------- tiles ----------------
    g_img = Image.open(GEN + 'tiles.png')
    gp = g_img.load()
    known = {tuple([0] * 64): (0, 0, 0)}
    new_tiles = 0

    def place(px):
        nonlocal new_tiles
        for h in (0, 1):
            for v in (0, 1):
                k = flip(px, h, v)
                if k in known:
                    t, fh, fv = known[k]
                    return t, fh ^ h, fv ^ v
        t = free_tiles.pop(0)
        new_tiles += 1
        for i, c in enumerate(px):
            gp[(t % 16) * 8 + i % 8, (t // 16) * 8 + i // 8] = c
        known[px] = (t, 0, 0)
        return t, 0, 0

    # ---------------- base metatiles (grass underneath) ----------------
    base = {}        # (store, bx, by) -> metatile id
    top_entries = {}
    see_through = {}
    for name, (cells, im) in stores.items():
        for by in range(4):
            for bx in range(5):
                tops = []
                for q in range(4):
                    ox, oy = bx * 16 + (q % 2) * 8, by * 16 + (q // 2) * 8
                    px = tuple(im[oy + y][ox + x] for y in range(8) for x in range(8))
                    t, h, v = place(px)
                    tops.append(t | h << 10 | v << 11 | (SLOT << 12 if t else 0))
                m = free_mt.pop(0)
                gm[m * 8:m * 8 + 8] = gm[GRASS * 8:GRASS * 8 + 4] + tops
                ga[m] = w_attr[cells[by][bx] & 0x3FF]
                base[(name, bx, by)] = m
                top_entries[(name, bx, by)] = tops
                see_through[(name, bx, by)] = any(im[by * 16 + y][bx * 16 + x] == 0
                                                  for y in range(16) for x in range(16))
    print('new tiles %d (%d slots left), base metatiles 40 (%d left)' % (new_tiles, len(free_tiles), len(free_mt)))

    # ---------------- Battle Frontier: palette 12 -> 7 ----------------
    for sec, dst in MOVE_SLOT.items():
        mtp, _, pdir = tileset_files(sec)
        sm = sec_mt[sec]
        assert not any((e >> 12) == dst for e in sm), sec
        sm[:] = [(e & 0x0FFF) | (dst << 12) if (e >> 12) == SLOT else e for e in sm]
        open(pdir + '/%02d.pal' % dst, 'w', newline='').write(open(pdir + '/12.pal', newline='').read())
        print('  %s: palette 12 moved to %d' % (sec, dst))

    # ---------------- stamp ----------------
    variants = {}    # (sec, ground metatile, store, bx, by) -> id
    warn = set()
    sec_attr = {}
    hosts = set()
    for lid, (l, v, doors) in maps.items():
        if not doors:
            continue
        W, H = l['width'], l['height']
        sec = l['secondary_tileset']
        sm = sec_mt[sec]
        if sec not in sec_attr:
            sec_attr[sec] = u16(open(tileset_files(sec)[1], 'rb').read())
        sa = sec_attr[sec]
        for dx, dy, name in doors:
            cells = stores[name][0]
            foot = {(x, y) for y in range(dy - 3, dy + 1) for x in range(dx - 2, dx + 3)}
            ring = Counter(v[y * W + x] & 0x3FF for y in range(dy - 4, dy + 2) for x in range(dx - 3, dx + 4)
                           if 0 <= x < W and 0 <= y < H and (x, y) not in foot and (v[y * W + x] >> 10 & 3) == 0)
            ground = ring.most_common(1)[0][0] if ring else GRASS
            if lid == 'LAYOUT_OLDALE_TOWN':
                ground = GRASS
            gents = gm[ground * 8:ground * 8 + 4] if ground < 512 else sm[(ground - 512) * 8:(ground - 512) * 8 + 4]
            for by in range(4):
                for bx in range(5):
                    m = base[(name, bx, by)]
                    door = (bx, by) == (2, 3)
                    if ground != GRASS and see_through[(name, bx, by)] and not door:
                        key = (sec, ground, name, bx, by)
                        if key not in variants and ground < 512 and free_mt:
                            # town ground from General: the copy can live in General too
                            variants[key] = free_mt.pop(0)
                            gm[variants[key] * 8:variants[key] * 8 + 8] = gents + top_entries[(name, bx, by)]
                            ga[variants[key]] = ga[m]
                        if key not in variants:
                            if len(sm) // 8 >= 512:
                                warn.add('  !! %s full, %s keeps grass under %s' % (sec, lid, name))
                            else:
                                variants[key] = 512 + len(sm) // 8
                                sm += gents + top_entries[(name, bx, by)]
                                sa.append(ga[m])
                        m = variants.get(key, m)
                    v[(dy - 3 + by) * W + dx - 2 + bx] = m | (cells[by][bx] & 0xFC00)
            hosts.add(sec)
            print('  %-40s %-4s door (%d,%d) ground 0x%03X' % (lid, name, dx, dy, ground))
        open(l['blockdata_filepath'], 'wb').write(pack(v))

    # ---------------- write tilesets ----------------
    g_img.save(GEN + 'tiles.png')
    open(GEN + 'metatiles.bin', 'wb').write(pack(gm))
    open(GEN + 'metatile_attributes.bin', 'wb').write(pack(ga))
    for sec, sm in sec_mt.items():
        if sec in hosts or sec in MOVE_SLOT:
            mtp, atp, pdir = tileset_files(sec)
            open(mtp, 'wb').write(pack(sm))
            if sec in sec_attr:
                open(atp, 'wb').write(pack(sec_attr[sec]))
            if 'lavaridge_synth' not in pdir:
                write_pal(pdir + '/%02d.pal' % SLOT, store_pal)
    print('  variants added:', len(variants)); print('\n'.join(sorted(warn)))

    # ---------------- door animations ----------------
    for png, p in (('graphics/door_anims/wawa.png', 3), ('graphics/door_anims/potion_king.png', 4)):
        im = Image.open(io.BytesIO(git(png)))
        lut = [0] + [order[near15(w_pal[p][i])] for i in range(1, 16)]
        px = im.load()
        for y in range(im.height):
            for x in range(im.width):
                px[x, y] = lut[px[x, y]]
        im.putpalette([c for col in store_pal for c in col])
        im.save(png)
    s = open('include/constants/metatile_labels.h').read()
    s = re.sub(r'\n// gTileset_GeneralWawa\n#define METATILE_GeneralWawa_Door_PotionKing\s+0x[0-9A-Fa-f]+\n', '\n', s)
    s = s.replace('#define METATILE_General_Door_PokeMart         0x041\n',
                  '#define METATILE_General_Door_PokeMart         0x041\n'
                  '#define METATILE_General_Door_PotionKing       0x%03X\n'
                  '#define METATILE_General_Door_Wawa             0x%03X\n' % (base[('pk', 2, 3)], base[('wawa', 2, 3)]))
    open('include/constants/metatile_labels.h', 'w').write(s)


if __name__ == '__main__':
    main()
