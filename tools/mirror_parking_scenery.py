#!/usr/bin/env python3
"""Mirror a single outer parking column around each existing lamp post."""
from pathlib import Path
import json
import struct

ROOT = Path(__file__).resolve().parents[1]
TILES = ROOT / "data/tilesets/secondary/teerth_parking"
MAP = ROOT / "data/layouts/TeerthParking/map.bin"
EVENTS = ROOT / "data/maps/TeerthParking/map.json"
LAYOUTS = ROOT / "data/layouts/layouts.json"


def main():
    mapdata = MAP.read_bytes()
    if len(mapdata) != 36 * 26 * 2:
        raise ValueError("Expected the 36x26 extended parking layout")
    data = list(struct.unpack("<936H", mapdata))
    metas = bytearray((TILES / "metatiles.bin").read_bytes())
    attrs = bytearray((TILES / "metatile_attributes.bin").read_bytes())
    if len(metas) // 16 != 113:
        raise ValueError("Expected the original extended parking metatiles")
    flips = {}

    def get(x, y):
        return data[y * 36 + x]

    def put(x, y, value):
        data[y * 36 + x] = value

    def mirror(id_):
        if id_ not in flips:
            index = id_ - 0x200
            entries = struct.unpack_from("<8H", metas, index * 16)
            flipped = [entries[i] ^ 0x0400 for i in (1, 0, 3, 2, 5, 4, 7, 6)]
            flips[id_] = 0x200 + len(metas) // 16
            metas.extend(struct.pack("<8H", *flipped))
            attrs.extend(attrs[index * 2:index * 2 + 2])
        return flips[id_]

    # Copy the tile on the other side of each light, including its orientation.
    # The map collision stays blocked outside the original player area.
    for y in range(9, 26):
        for x in range(9):
            source = get(18 - x, y) & 0x3FF
            put(x, y, 0x3400 | mirror(source))
        for x in range(27, 36):
            source = get(52 - x, y) & 0x3FF
            put(x, y, 0x3400 | mirror(source))
    # Bake one outer column of parked cars on each side, not two columns.
    for y in (9, 12, 15, 18):
        for dy in range(2):
            for dx in range(3):
                put(4 + dx, y + dy, 0x3400 | mirror(0x26A + dy * 3 + 2 - dx))
                put(28 + dx, y + dy, 0x3400 | (0x26A + dy * 3 + dx))

    # Alternate complementary window halves; no half-windows at storefront seams.
    for x in range(9):
        source_x = 10 if x % 2 == 0 else 9
        put(x, 7, (get(source_x, 7) & ~0x0C00) | 0x0400)
    for x in range(27, 36):
        source_x = 24 if x % 2 else 23
        put(x, 7, (get(source_x, 7) & ~0x0C00) | 0x0400)
    # Join the decorative sidewalk right across the original map boundaries.
    sidewalk = get(17, 8) & 0x3FF
    for x in range(36):
        blocked = x <= 8 or x >= 27
        put(x, 8, (0x3400 if blocked else 0x3000) | sidewalk)

    if len(metas) // 16 > 512:
        raise ValueError("Parking metatile budget exceeded")
    # Crop two scenery columns at either edge so the map camera ends at the lot.
    cropped = [data[y * 36 + x] for y in range(26) for x in range(2, 34)]
    MAP.write_bytes(struct.pack("<832H", *cropped))
    (TILES / "metatiles.bin").write_bytes(metas)
    (TILES / "metatile_attributes.bin").write_bytes(attrs)
    layouts = LAYOUTS.read_text(encoding="utf-8")
    old = '"id": "LAYOUT_TEERTH_PARKING",\n      "name": "TeerthParking_Layout",\n      "width": 36,\n      "height": 26,'
    new = old.replace('"width": 36', '"width": 32')
    if layouts.count(old) != 1:
        raise ValueError("Expected the 36x26 parking layout")
    LAYOUTS.write_text(layouts.replace(old, new), encoding="utf-8")
    events = json.loads(EVENTS.read_text(encoding="utf-8"))
    for kind in ("object_events", "warp_events", "coord_events", "bg_events"):
        for event in events[kind]:
            event["x"] -= 2
    EVENTS.write_text(json.dumps(events, indent=2) + "\n", encoding="utf-8")
    print(f"32x26 map, {len(flips)} mirrored metatiles")


if __name__ == "__main__":
    main()
