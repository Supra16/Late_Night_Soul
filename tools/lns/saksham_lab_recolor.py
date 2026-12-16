"""Late Night Soul: recolor the SAKSHAM LAB's own secondary tileset (a copy of gTileset_Facility)
into a neon synth palette. Rewrites palettes 06-10 and points the lab's wall/railing metatiles'
palette-6 tiles at slot 10, so walls and floor can differ. Rerun after editing the colors:
  python3 tools/lns/saksham_lab_recolor.py data/tilesets/secondary/saksham_lab data/tilesets/secondary/facility
"""
import struct, sys
D = sys.argv[1]  # data/tilesets/secondary/saksham_lab
FAC = sys.argv[2]  # data/tilesets/secondary/facility (source of the untouched metatiles)
def h(c): return (int(c[1:3], 16), int(c[3:5], 16), int(c[5:7], 16))
def write(i, cols):
    assert len(cols) == 16
    out = 'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % h(c) for c in cols)
    open(f'{D}/palettes/{i:02d}.pal', 'w', newline='').write(out)
T = '#73C5A4'  # transparent slot, unchanged
PINKS = ['#FFB3EC', '#FF6BD6', '#F0329F', '#A0127A']
# 6: floor + furniture. Indigo floor with a purple grid, cyan screens, hot-pink trim.
write(6, [T, '#F4F0FF', '#7DF9FF', '#9D7BEA', '#5B3BA8', '#1A0B3D'] + PINKS +
         ['#5446C8', '#3A3194', '#6334AD', '#221A5C', '#FF2E9A', '#3CF0FF'])
# 7: crates (gates) become magenta barriers.
write(7, [T, '#FFFFFF', '#EEDEAC', '#E69C62', '#C55A41', '#414A6A',
          '#FFA0E8', '#FF3FB8', '#C01A8A', '#4A0A45',
          '#DEDEC5', '#ACB494', '#839473', '#6A7B41', '#9CCDE6', '#9C9C9C'])
# 8: top-left machines: teal -> cyan glow, orange -> magenta.
write(8, [T, '#FFFFFF', '#D9F6FF', '#6B4FB0', '#3A2280', '#1A0B3D',
          '#8CFFF6', '#3CE0F0', '#1FA0C8', '#126890',
          '#C090E0', '#8A5AC0', '#FF5AC8', '#E0158F', '#8A0F6A', '#000000'])
# 9: back wall and windows: purple wall, glowing cyan window screens.
write(9, [T, '#FFFFFF', '#D9B8FF', '#C77DFF', '#6B2FB3', '#1A0B3D',
          '#6B2FB3', '#1A0B3D', '#7B3FD0', '#2E1466',
          '#B0FFF0', '#40F0C0', '#20B0A0', '#106870', '#4CF2FF', '#1EA6D6'])
# 10: walls and railings (same index layout as 6): purple walls, neon magenta rail tops.
write(10, [T, '#E9D8FF', '#7DF9FF', '#C77DFF', '#6B2FB3', '#1A0B3D'] + PINKS +
          ['#FF4FD8', '#7B3FD0', '#4E2394', '#2E1466', '#FF2E9A', '#3CF0FF'])
WALLS = [753, 882, 854, 883, 884, 760, 768, 536, 537]
b = bytearray(open(f'{FAC}/metatiles.bin', 'rb').read())
for m in WALLS:
    off = (m - 512) * 16
    for k in range(8):
        e = struct.unpack_from('<H', b, off + 2 * k)[0]
        if e >> 12 == 6:
            struct.pack_into('<H', b, off + 2 * k, (e & 0x0FFF) | (10 << 12))
open(f'{D}/metatiles.bin', 'wb').write(b)
