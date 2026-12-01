#!/usr/bin/env python3
"""Register a Late Night Soul character's sprites in the game (idempotent).

  python3 tools/lns/register_sprites.py "Indo Huzz" --front huzz_front.png --overworld huzz_ow.png
  python3 tools/lns/register_sprites.py Caroline --overworld caroline_ow.png

--front     64x64 4-bit PNG (from sprite_convert.py front)  -> TRAINER_PIC_<NAME>
            Use it in src/data/trainers.party as  "Pic: <Name>".
--overworld 48x32 4-bit PNG (from sprite_convert.py overworld; frames down, up, left)
            -> OBJ_EVENT_GFX_<NAME>, with its own palette tag.
            Use it in a map.json object as "graphics_id": "OBJ_EVENT_GFX_<NAME>".

Mirrors how Nihaal's sprites were registered (commit 7e7dedaa): every insert is
anchored on Nihaal's entry. Re-running with the same name changes nothing.
"""
import argparse
import os
import re
import shutil
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))


def path(rel):
    return os.path.join(ROOT, rel)


def insert_after(rel, anchor_regex, text, already):
    """Insert text after the last line matching anchor_regex, unless `already` is present."""
    p = path(rel)
    s = open(p).read()
    if already in s:
        return False
    matches = list(re.finditer(anchor_regex, s, re.M))
    if not matches:
        sys.exit(f'{rel}: anchor not found: {anchor_regex}')
    end = s.index('\n', matches[-1].end()) + 1 if '\n' in s[matches[-1].end():] else len(s)
    s = s[:end] + text + s[end:]
    open(p, 'w').write(s)
    return True


def insert_block_after(rel, start_regex, text, already):
    """Insert text after the brace block (ending in '};' or '},') that starts at the last start_regex match."""
    p = path(rel)
    s = open(p).read()
    if already in s:
        return False
    matches = list(re.finditer(start_regex, s, re.M))
    if not matches:
        sys.exit(f'{rel}: anchor not found: {start_regex}')
    m = re.compile(r'^\s*\}[;,]\s*$', re.M).search(s, matches[-1].end())
    end = s.index('\n', m.end() - 1) + 1
    s = s[:end] + text + s[end:]
    open(p, 'w').write(s)
    return True


def next_pal_tag():
    s = open(path('include/constants/event_objects.h')).read()
    tags = [int(t, 16) for t in re.findall(r'#define OBJ_EVENT_PAL_TAG_\w+\s+0x(11[0-4][0-9A-Fa-f])\b', s)]
    return max(tags) + 1


def register_front(camel, upper, snake, src):
    dst = f'graphics/trainers/front_pics/{snake}.png'
    shutil.copyfile(src, path(dst))
    s = open(path('include/constants/trainers.h')).read()
    if f'TRAINER_PIC_{upper},' not in s:
        s = s.replace('    TRAINER_PIC_COUNT,', f'    TRAINER_PIC_{upper},\n    TRAINER_PIC_COUNT,', 1)
        open(path('include/constants/trainers.h'), 'w').write(s)
    insert_after('src/data/graphics/trainers.h', r'^const u16 gTrainerPalette_Nihaal\[\].*$',
                 f'const u32 gTrainerFrontPic_{camel}[] = INCGFX_U32("{dst}", ".4bpp.smol");\n'
                 f'const u16 gTrainerPalette_{camel}[] = INCGFX_U16("{dst}", ".gbapal");\n',
                 f'gTrainerFrontPic_{camel}[]')
    insert_block_after('src/data/graphics/trainers.h', r'^    \[TRAINER_PIC_NIHAAL\] =$',
                       f'    [TRAINER_PIC_{upper}] =\n    {{\n'
                       f'        .frontPic = TRAINER_FRONT_PIC(gTrainerFrontPic_{camel}, gTrainerPalette_{camel}),\n    }},\n',
                       f'[TRAINER_PIC_{upper}]')
    print(f'front pic:  TRAINER_PIC_{upper}  ("Pic: {camel_to_words(camel)}" in trainers.party)')


def register_overworld(camel, upper, snake, src):
    dst = f'graphics/object_events/pics/people/{snake}.png'
    shutil.copyfile(src, path(dst))
    ev = 'include/constants/event_objects.h'
    s = open(path(ev)).read()
    if f'OBJ_EVENT_GFX_{upper},' not in s:
        s = s.replace('    NUM_OBJ_EVENT_GFX,', f'    OBJ_EVENT_GFX_{upper},\n    NUM_OBJ_EVENT_GFX,', 1)
        open(path(ev), 'w').write(s)
    tag = f'OBJ_EVENT_PAL_TAG_{upper}'
    if tag not in open(path(ev)).read():
        insert_after(ev, r'^#define OBJ_EVENT_PAL_TAG_NIHAAL\s+0x1135$',
                     f'#define {tag:<41} 0x{next_pal_tag():04X}  // LNS\n', tag)
    insert_after('src/data/object_events/object_event_graphics.h',
                 r'^const u32 gObjectEventPic_Nihaal\[\].*$',
                 f'const u16 gObjectEventPal_{camel}[] = INCGFX_U16("{dst}", ".gbapal");\n'
                 f'const u32 gObjectEventPic_{camel}[] = INCGFX_U32("{dst}", ".4bpp", "-mwidth 2 -mheight 4");\n',
                 f'gObjectEventPic_{camel}[]')
    frames = ''.join(f'    overworld_frame(gObjectEventPic_{camel}, 2, 4, {k}),\n' for k in (0, 1, 2, 0, 0, 1, 1, 2, 2))
    insert_block_after('src/data/object_events/object_event_pic_tables.h', r'^static const struct SpriteFrameImage sPicTable_Nihaal\[\] = \{$',
                       f'\nstatic const struct SpriteFrameImage sPicTable_{camel}[] = {{\n{frames}}};\n',
                       f'sPicTable_{camel}[]')
    insert_block_after('src/data/object_events/object_event_graphics_info.h', r'^const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Nihaal = \{$',
                       f'''
const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{camel} = {{
    .tileTag = TAG_NONE,
    .paletteTag = {tag},
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 256,
    .width = 16,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_SPECIAL,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .compressed = FALSE,
    .tracks = TRACKS_FOOT,
    .oam = &gObjectEventBaseOam_16x32,
    .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_Standard,
    .images = sPicTable_{camel},
}};
''', f'gObjectEventGraphicsInfo_{camel} =')
    ptrs = 'src/data/object_events/object_event_graphics_info_pointers.h'
    insert_after(ptrs, r'^extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Nihaal;$',
                 f'extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_{camel}; // LNS\n',
                 f'gObjectEventGraphicsInfo_{camel}; // LNS')
    insert_after(ptrs, r'^    \[OBJ_EVENT_GFX_NIHAAL\] = +&gObjectEventGraphicsInfo_Nihaal,$',
                 f'    {"[OBJ_EVENT_GFX_" + upper + "] =":<43}&gObjectEventGraphicsInfo_{camel}, // LNS\n',
                 f'[OBJ_EVENT_GFX_{upper}]')
    insert_after('src/event_object_movement.c', r'^    \{gObjectEventPal_Nihaal, +OBJ_EVENT_PAL_TAG_NIHAAL\},$',
                 f'    {{{"gObjectEventPal_" + camel + ",":<39} {tag}}}, // LNS\n',
                 f'{{gObjectEventPal_{camel},')
    print(f'overworld:  OBJ_EVENT_GFX_{upper}  (palette tag {tag})')


def camel_to_words(camel):
    return re.sub(r'(?<!^)(?=[A-Z])', ' ', camel)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('name', help='display name, e.g. "Sid" or "Indo Huzz"')
    ap.add_argument('--front')
    ap.add_argument('--overworld')
    a = ap.parse_args()
    words = a.name.split()
    camel = ''.join(w[:1].upper() + w[1:].lower() for w in words)
    upper = '_'.join(w.upper() for w in words)
    snake = '_'.join(w.lower() for w in words)
    if a.front:
        register_front(camel, upper, snake, a.front)
    if a.overworld:
        register_overworld(camel, upper, snake, a.overworld)


if __name__ == '__main__':
    main()
