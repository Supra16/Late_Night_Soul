#!/usr/bin/env python3
"""Late Night Soul: wild Pokémon on SID's sky island. DRAFT: swap species and levels freely here, then rerun:
    python3 tools/lns/sky_encounters.py

Writes src/data/wild_encounters.json for the island's maps:
- Route 106's cloud tufts (MB_TALL_GRASS, placed by dewford_sky.py's TUFTS) use LAND.
- Surfing and fishing in the sky around the island (Routes 106/107 and Dewford Town) use SURF and FISH.
Granite Cave keeps its own tables. Each list has one (species, min level, max level) per slot.
"""
import json, os

LAND_RATE = 20
LAND = [    # slot odds 20 20 10 10 10 10 5 5 4 4 1 1
    ('HOOTHOOT', 12, 15), ('SWABLU', 12, 15), ('PIKIPEK', 12, 15), ('ROOKIDEE', 12, 15),
    ('PIKIPEK', 14, 17), ('ROOKIDEE', 14, 17),                      # common: 20% each
    ('NATU', 14, 17), ('CHATOT', 14, 17), ('NATU', 15, 18), ('CHATOT', 15, 18),   # rare: 9% each
    ('TROPIUS', 16, 18), ('TROPIUS', 16, 18),                       # very rare: 2%
]
SURF = [    # slot odds 60 30 5 4 1
    ('WINGULL', 12, 16), ('WATTREL', 12, 16), ('WATTREL', 14, 18), ('PELIPPER', 15, 18), ('PELIPPER', 16, 18),
]
FISH = [    # Old Rod 70 30 | Good Rod 60 20 20 | Super Rod 40 40 15 4 1
    ('CRAMORANT', 12, 14), ('WINGULL', 12, 14),
    ('CRAMORANT', 13, 16), ('WINGULL', 13, 16), ('CRAMORANT', 14, 17),
    ('CRAMORANT', 15, 18), ('WINGULL', 15, 18), ('CRAMORANT', 16, 18), ('PELIPPER', 16, 18), ('PELIPPER', 17, 18),
]
MAPS = {'MAP_ROUTE106': ('land', 'surf', 'fish'), 'MAP_ROUTE107': ('surf', 'fish'), 'MAP_DEWFORD_TOWN': ('surf', 'fish')}

PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'data', 'wild_encounters.json')
def mons(table): return [{'min_level': lo, 'max_level': hi, 'species': f'SPECIES_{s}'} for s, lo, hi in table]

data = json.load(open(PATH))
group = next(g for g in data['wild_encounter_groups'] if g.get('for_maps'))
assert [len(f['encounter_rates']) for f in group['fields'] if f['type'] in ('land_mons', 'water_mons', 'fishing_mons')] \
    == [len(LAND), len(SURF), len(FISH)]
for e in group['encounters']:
    if e.get('map') not in MAPS:
        continue
    want = MAPS[e['map']]
    new = {'map': e['map'], 'base_label': e['base_label']}
    if 'land' in want:
        new['land_mons'] = {'encounter_rate': e.get('land_mons', {}).get('encounter_rate', LAND_RATE), 'mons': mons(LAND)}
    new['water_mons'] = {'encounter_rate': e['water_mons']['encounter_rate'], 'mons': mons(SURF)}
    new['fishing_mons'] = {'encounter_rate': e['fishing_mons']['encounter_rate'], 'mons': mons(FISH)}
    e.clear(); e.update(new)
open(PATH, 'w').write(json.dumps(data, indent=2) + '\n')
print('wrote', ', '.join(MAPS))
