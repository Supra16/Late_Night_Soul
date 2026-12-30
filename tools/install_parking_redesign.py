#!/usr/bin/env python3
"""Install the approved parking map and preserve the existing quest scripts."""
from pathlib import Path
import json
import struct

ROOT = Path(__file__).resolve().parents[1]
DRAFT = Path.home() / "AppData/Local/Temp/opencode/parking-redesign-game-draft"
MAP = ROOT / "data/layouts/TeerthParking/map.bin"
EVENTS = ROOT / "data/maps/TeerthParking/map.json"


def main():
    indices = json.loads((DRAFT / "map-indices.json").read_text())
    if len(indices) != 36 * 38 or max(indices) >= 512:
        raise ValueError("Unexpected parking draft geometry")
    cars = [
        ("LOCALID_TEERTH_CAR_1", "OBJ_EVENT_GFX_TEERTH_VAN", 10, 15, False),
        ("LOCALID_TEERTH_CAR_2", "OBJ_EVENT_GFX_TEERTH_CAR", 10, 17, False),
        ("LOCALID_TEERTH_PARKED_CAR_1", "OBJ_EVENT_GFX_TEERTH_MINIVAN", 10, 25, False),
        ("LOCALID_TEERTH_CAR_3", "OBJ_EVENT_GFX_TEERTH_MINIVAN", 25, 13, False),
        ("LOCALID_TEERTH_CAR_BOSS", "OBJ_EVENT_GFX_TEERTH_VAN", 25, 15, True),
        ("LOCALID_TEERTH_PARKED_CAR_2", "OBJ_EVENT_GFX_TEERTH_CAR", 25, 27, False),
    ]
    data = []
    for y in range(38):
        for x in range(36):
            blocked = x == 0 or x == 35 or y < 9
            if y == 8 and x in (8, 23, 32):
                blocked = False
            if y >= 33 and not 14 <= x <= 21:
                blocked = True
            if y == 37 and x not in (17, 18):
                blocked = True
            if (13 <= x <= 14 or 21 <= x <= 22) and (13 <= y <= 18 or 24 <= y <= 29):
                blocked = True
            for _, _, cx, cy, _ in cars:
                if cx - 1 <= x <= cx + 1 and cy - 1 <= y <= cy:
                    blocked = True
            if 31 <= x <= 33 and 27 <= y <= 28:
                blocked = True
            data.append(0x3000 | (0x400 if blocked else 0) | indices[y * 36 + x])
    MAP.write_bytes(struct.pack(f"<{len(data)}H", *data))
    # The border must reference a valid metatile in the custom primary set.
    road_id = indices[11 * 36 + 5]
    (MAP.parent / "border.bin").write_bytes(struct.pack("<4H", *([road_id] * 4)))

    events = json.loads(EVENTS.read_text(encoding="utf-8"))
    old = {obj.get("local_id"): obj for obj in events["object_events"]}
    objects = []
    def use(local_id, x, y, script=None, gfx=None):
        obj = dict(old[local_id])
        obj["x"], obj["y"] = x, y
        if script:
            obj["script"] = script
        if gfx:
            obj["graphics_id"] = gfx
        objects.append(obj)

    use("LOCALID_TEERTH_GUIDE", 16, 34)
    for local_id, gfx, x, y, is_boss in cars:
        use(local_id, x, y, "TeerthParking_EventScript_BossCar" if is_boss
            else "TeerthParking_EventScript_ParkedCar", gfx)
    use("LOCALID_TEERTH_MYTH_TRUCK", 32, 28)
    use("LOCALID_TEERTH_MYTH_MEW", 30, 28)
    use("LOCALID_TEERTH_BOSS", 28, 14)
    use("LOCALID_TEERTH_PARTNER", 28, 16)
    for local_id, gfx, x, y, movement, rx, ry in (
        ("LOCALID_TEERTH_DRIVING_BROWN", "OBJ_EVENT_GFX_TEERTH_DRIVING_BROWN",
         8, 23, "MOVEMENT_TYPE_FACE_RIGHT", 0, 0),
        ("LOCALID_TEERTH_DRIVING_RED", "OBJ_EVENT_GFX_TEERTH_DRIVING_RED",
         19, 21, "MOVEMENT_TYPE_FACE_UP", 0, 0),
    ):
        objects.append({
            "local_id": local_id, "graphics_id": gfx, "x": x, "y": y, "elevation": 3,
            "movement_type": movement, "movement_range_x": rx, "movement_range_y": ry,
            "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0",
            "script": "TeerthParking_EventScript_ParkedCar", "flag": "0",
        })
    events["object_events"] = objects
    events["warp_events"] = [
        {"x": 17, "y": 37, "elevation": 3, "dest_map": "MAP_LITTLEROOT_TOWN", "dest_warp_id": "0"},
        {"x": 18, "y": 37, "elevation": 3, "dest_map": "MAP_LITTLEROOT_TOWN", "dest_warp_id": "0"},
        {"x": 8, "y": 9, "elevation": 3, "dest_map": "MAP_TEERTH_CINEMA", "dest_warp_id": "0"},
        {"x": 23, "y": 9, "elevation": 3, "dest_map": "MAP_TEERTH_PIZZA", "dest_warp_id": "0"},
        {"x": 32, "y": 9, "elevation": 3, "dest_map": "MAP_TEERTH_KUMON", "dest_warp_id": "0"},
    ]
    def trigger(x, y, script):
        return {"type": "trigger", "x": x, "y": y, "elevation": 3, "var": "VAR_TEMP_0",
                "var_value": "0", "script": script}
    events["coord_events"] = [
        trigger(8, 8, "TeerthParking_EventScript_EnterCinema"),
        trigger(23, 8, "TeerthParking_EventScript_EnterPizza"),
        trigger(32, 8, "TeerthParking_EventScript_EnterKumon"),
        trigger(17, 37, "TeerthParking_EventScript_Exit"),
        trigger(18, 37, "TeerthParking_EventScript_Exit"),
    ]
    def sign(x, y, facing, script):
        return {"type": "sign", "x": x, "y": y, "elevation": 3,
                "player_facing_dir": f"BG_EVENT_PLAYER_FACING_{facing}", "script": script}
    events["bg_events"] = [
        sign(11, 15, "WEST", "TeerthParking_EventScript_ParkedCar"),
        sign(11, 17, "WEST", "TeerthParking_EventScript_ParkedCar"),
        sign(11, 25, "WEST", "TeerthParking_EventScript_ParkedCar"),
        sign(24, 13, "EAST", "TeerthParking_EventScript_ParkedCar"),
        sign(24, 15, "EAST", "TeerthParking_EventScript_BossCar"),
        sign(24, 27, "EAST", "TeerthParking_EventScript_ParkedCar"),
        sign(31, 28, "EAST", "TeerthParking_EventScript_MythTruck"),
    ]
    EVENTS.write_text(json.dumps(events, indent=2) + "\n", encoding="utf-8")
    print(f"Installed 36x38 parking map with {len(objects)} objects")


if __name__ == "__main__":
    main()
