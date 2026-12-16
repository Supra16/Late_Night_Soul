#!/usr/bin/env python3
"""Late Night Soul static checks (Python standard library only).

Catches mistakes that build fine but break in game. Run from the repo root:

    python3 tools/lns/check_scripts.py
    python3 tools/lns/check_scripts.py --release   # also fail on (TBD) lines

Checks:
  objects   Every numeric object ID a map script uses (applymovement 5, removeobject 2,
            setvar VAR_LAST_TALKED, 5, ...) exists in that map's map.json.
  last-talked
            An object script that removes its own object must point VAR_LAST_TALKED
            at another object before starting a trainer battle. The battle uses
            VAR_LAST_TALKED to find its trainer, so a removed object crashes the
            game with a blue screen (the gym 2 Xatu bug).
  flags     No raw FLAG_UNUSED_0x... flag is claimed by two owners: two different
            aliases, or an alias plus a raw use elsewhere. Gyms built on different
            computers must not share a flag.
  names     Trainer names fit TRAINER_NAME_LENGTH (10) and trainer class names
            fit 12 characters.
  bosses    Every trainer in src/lns_trainer_custom.c still has the Pokémon its
            hooks expect (the ability override's species, a Mega Stone for a Mega
            key item).
  tbd       No in-game text still starts with the "(TBD) " placeholder marker.
            Normally this only lists them, so builds and PRs with placeholders
            still pass. Run with --release before a final release: then any
            (TBD) line fails the check.
Exits 1 if anything fails.
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MAPS = ROOT / 'data' / 'maps'
TRAINER_NAME_LENGTH = 10
TRAINER_CLASS_NAME_LENGTH = 12

# Commands whose first argument is an object's local ID.
OBJECT_COMMANDS = {
    'applymovement', 'removeobject', 'addobject', 'showobjectat', 'hideobjectat',
    'turnobject', 'setobjectxy', 'setobjectxyperm', 'setobjectmovementtype',
    'copyobjectxytoperm', 'waitmovement', 'faceplayer_obj', 'setobjectsubpriority',
    'resetobjectsubpriority', 'getobjectxy',
}
LABEL_RE = re.compile(r'^([A-Za-z_][A-Za-z0-9_]*)::?\s*$')
BATTLE_RE = re.compile(r'^trainerbattle')

errors = []


def fail(check, where, msg):
    errors.append(f'[{check}] {where}: {msg}')


def strip(line):
    return line.split('@', 1)[0].strip()


def parse_labels(path):
    """label -> list of (line number, command, args) in order, plus fallthrough order."""
    labels, order, current = {}, [], None
    for n, raw in enumerate(path.read_text(encoding='utf-8').splitlines(), 1):
        line = strip(raw)
        if not line:
            continue
        m = LABEL_RE.match(line)
        if m:
            current = m.group(1)
            labels[current] = []
            order.append(current)
            continue
        if current is None or line.startswith('.'):
            continue
        parts = line.split(None, 1)
        args = [a.strip() for a in parts[1].split(',')] if len(parts) > 1 else []
        labels[current].append((n, parts[0], args))
    return labels, order


def object_count(map_json):
    return len(map_json.get('object_events', []))


def check_objects(map_dir, labels, count):
    for label, cmds in labels.items():
        for n, cmd, args in cmds:
            target = None
            if cmd in OBJECT_COMMANDS and args:
                target = args[0]
            elif cmd == 'setvar' and len(args) == 2 and args[0] == 'VAR_LAST_TALKED':
                target = args[1]
            if target is None or not re.fullmatch(r'\d+', target):
                continue
            local_id = int(target)
            if cmd == 'waitmovement' and local_id == 0:  # 0 means "wait for every movement"
                continue
            if not 1 <= local_id <= count:
                fail('objects', f'{map_dir.name}/scripts.inc:{n}',
                     f'{cmd} uses object {local_id}, but map.json has {count} objects (IDs 1-{count})')


def walk(labels, order, start, self_id, removed=False, visited=None, depth=0):
    """Follow one object script (calls, gotos and fallthrough) and report battles after self-removal."""
    if visited is None:
        visited = set()
    if start not in labels or start in visited or depth > 40:
        return
    visited.add(start)
    for n, cmd, args in labels[start]:
        if cmd == 'removeobject' and args and args[0] in (str(self_id), 'VAR_LAST_TALKED'):
            removed = True
        elif cmd == 'setvar' and args and args[0] == 'VAR_LAST_TALKED':
            removed = False
        elif BATTLE_RE.match(cmd) and removed:
            yield n, cmd
        elif cmd in ('call', 'goto') or cmd.startswith(('call_if', 'goto_if')):
            target = args[-1] if args else None
            yield from walk(labels, order, target, self_id, removed, visited, depth + 1)
            if cmd == 'goto' or cmd == 'end' or cmd == 'return':
                return
        if cmd in ('end', 'return', 'releaseall_end', 'goto'):
            return
    # Fall through into the next label, like the script engine does.
    i = order.index(start)
    if i + 1 < len(order):
        yield from walk(labels, order, order[i + 1], self_id, removed, visited, depth + 1)


def check_last_talked(map_dir, labels, order, objects):
    for local_id, obj in enumerate(objects, 1):
        script = obj.get('script')
        if not script or script == '0x0':
            continue
        for n, cmd in walk(labels, order, script, local_id):
            fail('last-talked', f'{map_dir.name}/scripts.inc:{n}',
                 f'object {local_id} ({script}) removes itself, then {cmd} runs without '
                 f'"setvar VAR_LAST_TALKED, <trainer object>" first: the game crashes')


def check_maps():
    for map_dir in sorted(p for p in MAPS.iterdir() if p.is_dir()):
        mj, scripts = map_dir / 'map.json', map_dir / 'scripts.inc'
        if not mj.exists() or not scripts.exists():
            continue
        objects = json.loads(mj.read_text(encoding='utf-8')).get('object_events', [])
        labels, order = parse_labels(scripts)
        check_objects(map_dir, labels, len(objects))
        check_last_talked(map_dir, labels, order, objects)


def check_flags():
    flags_h = ROOT / 'include' / 'constants' / 'flags.h'
    aliases = {}  # raw flag -> [alias names]
    for n, line in enumerate(flags_h.read_text(encoding='utf-8').splitlines(), 1):
        m = re.match(r'#define\s+(FLAG_\w+)\s+(FLAG_UNUSED_0x[0-9A-Fa-f]+)\b', line)
        if m:
            aliases.setdefault(m.group(2), []).append(m.group(1))
    for raw, names in aliases.items():
        if len(names) > 1:
            fail('flags', 'include/constants/flags.h', f'{raw} has two owners: {", ".join(names)}')
    raw_re = re.compile(r'\bFLAG_UNUSED_0x[0-9A-Fa-f]+\b')
    for base in ('src', 'data'):
        for path in (ROOT / base).rglob('*'):
            if path.suffix not in ('.c', '.h', '.inc', '.s', '.json', '.pory') or not path.is_file():
                continue
            text = path.read_text(encoding='utf-8', errors='replace')
            for raw in set(raw_re.findall(text)):
                if raw in aliases:
                    fail('flags', str(path.relative_to(ROOT)),
                         f'uses {raw} directly, but it is already {aliases[raw][0]} in flags.h')


def parse_party(path):
    """trainer ID -> {'name': str, 'mons': [(species, item)]}"""
    trainers, current = {}, None
    for line in path.read_text(encoding='utf-8').splitlines():
        line = line.strip()
        m = re.match(r'^=== (TRAINER_\w+) ===$', line)
        if m:
            current = trainers.setdefault(m.group(1), {'name': None, 'mons': []})
            continue
        if current is None or not line:
            continue
        if line.startswith('Name:'):
            current['name'] = line[5:].strip()
            continue
        if ':' in line.split('@')[0] or line.startswith('-'):
            continue
        # A Pokémon line: "NICK (Species) @ Item", "Species @ Item" or "Species".
        body, _, item = line.partition('@')
        sm = re.search(r'\(([^)]+)\)', body)
        species = (sm.group(1) if sm else body).strip()
        if species and not species.startswith(('IVs', 'EVs')):
            current['mons'].append((species, item.strip()))
    return trainers


def const_to_species(const):
    return const.replace('SPECIES_', '').replace('_', ' ').title().replace(' ', '')


def check_names(trainers):
    for tid, t in trainers.items():
        if t['name'] and len(t['name']) > TRAINER_NAME_LENGTH:
            fail('names', 'src/data/trainers.party',
                 f'{tid} name "{t["name"]}" is {len(t["name"])} characters (max {TRAINER_NAME_LENGTH})')
    text = (ROOT / 'src' / 'battle_main.c').read_text(encoding='utf-8')
    for cls, name in re.findall(r'\[(TRAINER_CLASS_\w+)\]\s*=\s*\{\s*_\("([^"]*)"\)', text):
        # {PKMN} is two glyphs in game; any other {CODE} is one.
        name = re.sub(r'\{[^}]*\}', 'X', name.replace('{PKMN}', 'PM'))
        if len(name) > TRAINER_CLASS_NAME_LENGTH:
            fail('names', 'src/battle_main.c',
                 f'{cls} name "{name}" is {len(name)} characters (max {TRAINER_CLASS_NAME_LENGTH})')


def check_bosses(trainers):
    src = (ROOT / 'src' / 'lns_trainer_custom.c').read_text(encoding='utf-8')
    norm = lambda s: re.sub(r'[^a-z0-9]', '', s.lower())
    for tid, species, ability in re.findall(r'\{\s*(TRAINER_\w+),\s*(SPECIES_\w+),\s*(ABILITY_\w+)\s*\}', src):
        mons = trainers.get(tid, {}).get('mons', [])
        if norm(const_to_species(species)) not in {norm(s) for s, _ in mons}:
            fail('bosses', 'src/lns_trainer_custom.c',
                 f'{tid} gets {ability} on {species}, but its party in trainers.party has no {const_to_species(species)}')
    mega_block = src.split('sTrainerMegaKeyItems[] =', 1)[1].split('};', 1)[0]
    for tid in re.findall(r'\{\s*(TRAINER_\w+),', mega_block):
        items = [i for _, i in trainers.get(tid, {}).get('mons', [])]
        if not any(re.search(r'ite( [XYZ])?$', i) for i in items):
            fail('bosses', 'src/lns_trainer_custom.c',
                 f'{tid} has a Mega key item, but no Pokémon in its party holds a Mega Stone')


TBD_RE = re.compile(r'^\s*(\.string\s+|_\(|COMPOUND_STRING\()?"\(TBD\)')


def check_tbd():
    """Text lines (not comments) that still open with the (TBD) marker."""
    hits = []
    for pattern in ('data/**/*.inc', 'data/**/*.s', 'src/**/*.c', 'src/**/*.h'):
        for path in ROOT.glob(pattern):
            for n, line in enumerate(path.read_text(encoding='utf-8', errors='replace').splitlines(), 1):
                if TBD_RE.search(line) or '_("(TBD)' in line:
                    hits.append(f'{path.relative_to(ROOT)}:{n}')
    if '--release' in sys.argv:
        for h in hits:
            fail('tbd', h, 'placeholder "(TBD) " text; write the real line before release')
    elif hits:
        print(f'[tbd] warning: {len(hits)} "(TBD) " line(s) left (fails with --release):')
        print('\n'.join(f'  {h}' for h in hits))


def main():
    trainers = parse_party(ROOT / 'src' / 'data' / 'trainers.party')
    check_maps()
    check_flags()
    check_names(trainers)
    check_bosses(trainers)
    check_tbd()
    if errors:
        print('\n'.join(errors))
        print(f'\n{len(errors)} problem(s) found.')
        sys.exit(1)
    print('LNS checks passed: objects, last-talked, flags, names, bosses, tbd.')


if __name__ == '__main__':
    main()
