"""Late Night Soul: the SAKSHAM LAB's liquor bottle overworld object, drawn pixel by pixel.
16x16, 11 colors, index 0 = magenta transparency. Rebuild the game file with:
  ~/Projects/transcribe/.venv/bin/python tools/lns/lab_bottle_art.py graphics/object_events/pics/misc/lab_bottle.png [preview.png]
"""
import sys
from PIL import Image
ROWS = [
    "......OOOO......",
    "......OCcO......",
    "......OccO......",
    "......OMDO......",
    "......OHDO......",
    "......OMDO......",
    ".....OHMDDO.....",
    "....OHMMMDDO....",
    "....OSHMMMDO....",
    "....OLLLLLlO....",
    "....OLRRRLlO....",
    "....OLLLLLlO....",
    "....OHMMMDDO....",
    "....OSMMMDDO....",
    "....ODMMDDDO....",
    ".....OOOOOO.....",
]
PAL = [
    ('.', (255, 0, 255)),   # transparent
    ('O', (48, 24, 16)),    # outline
    ('D', (104, 52, 20)),   # dark brown glass
    ('M', (152, 84, 32)),   # mid brown glass
    ('H', (208, 136, 64)),  # glass highlight
    ('S', (248, 216, 168)), # specular glint
    ('L', (244, 236, 204)), # pale label
    ('l', (208, 192, 152)), # label shade
    ('R', (168, 40, 40)),   # label print
    ('C', (232, 192, 72)),  # gold cap
    ('c', (160, 120, 40)),  # cap shade
]
idx = {k: i for i, (k, _) in enumerate(PAL)}
im = Image.new('P', (16, 16))
flat = []
for _, c in PAL:
    flat += list(c)
flat += [0, 0, 0] * (16 - len(PAL))
im.putpalette(flat + [0, 0, 0] * (256 - 16))
for y, row in enumerate(ROWS):
    assert len(row) == 16, (y, row)
    for x, ch in enumerate(row):
        im.putpixel((x, y), idx[ch])
im.save(sys.argv[1], bits=4)
if len(sys.argv) > 2:
    im.convert('RGB').resize((128, 128), Image.NEAREST).save(sys.argv[2])
