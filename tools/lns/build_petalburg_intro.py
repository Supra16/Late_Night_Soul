"""Stage Teerth's car at the closed left gate and block the right entrance."""
from pathlib import Path
import json
import struct
from PIL import Image, ImageDraw

ROOT=Path(__file__).resolve().parents[2]
CAR_ID="LOCALID_PETALBURG_TEERTH_CAR"
FOOTPRINT={(x,y) for x in (13,14) for y in (7,8,9)}
OLD_FOOTPRINT={(x,y) for x in (16,17) for y in (10,11,12)}
RIGHT_GATE={(x,y) for x in (16,17) for y in (7,8,9)}
APPROACH={(x,12) for x in range(11,20)}|{(x,y) for x in (11,19) for y in (10,11)}


def build_closed_barrier():
    """Append a small striped gate using existing primary palette 1."""
    secondary=ROOT/"data/tilesets/secondary/petalburg"
    path=secondary/"tiles.png"
    source=Image.open(path)
    assert source.size==(128,256)
    sheet=source.copy()
    gate=Image.new("P",(32,16))
    draw=ImageDraw.Draw(gate)
    draw.rectangle((2,6,5,14),fill=8)
    draw.rectangle((26,6,29,14),fill=8)
    draw.rectangle((3,7,4,13),fill=5)
    draw.rectangle((27,7,28,13),fill=5)
    draw.rectangle((0,2,31,8),fill=8)
    draw.rectangle((0,3,31,6),fill=1)
    for x in range(-4,36,8):
        draw.polygon([(x,6),(x+3,3),(x+6,3),(x+3,6)],fill=14)
    draw.line((0,7,31,7),fill=6)
    for i in range(8):
        sheet.paste(gate.crop(((i%4)*8,(i//4)*8,(i%4)*8+8,(i//4)*8+8)),(i*8,160))
    raw=(secondary/"metatiles.bin").read_bytes()
    assert len(raw) in (192*16,194*16)
    raw=raw[:192*16]
    used={code&1023 for code in struct.unpack("<1536H",raw)}
    assert not (used & set(range(832,840))),"Reserved barrier tiles must be unused"
    sheet.save(path)
    path=secondary/"metatiles.bin"
    primary=(ROOT/"data/tilesets/primary/general/metatiles.bin").read_bytes()
    ground=struct.unpack("<8H",primary[0x5E*16:0x5F*16])[:4]
    for half in (0,1):
        overlay=[(512+320+i)|0x1000 for i in (half*2,half*2+1,half*2+4,half*2+5)]
        raw+=struct.pack("<8H",*ground,*overlay)
    path.write_bytes(raw)
    path=secondary/"metatile_attributes.bin"
    raw=path.read_bytes()
    assert len(raw) in (192*2,194*2)
    path.write_bytes(raw[:192*2]+bytes(4))


def main():
    path=ROOT/"data/maps/PetalburgCity/map.json"
    room=json.loads(path.read_text(encoding="utf-8"))
    objects=room["object_events"]
    car={
        "local_id":CAR_ID,"graphics_id":"OBJ_EVENT_GFX_TEERTH_DRIVING_RED",
        "x":13,"y":9,"elevation":3,
        "movement_type":"MOVEMENT_TYPE_FACE_UP","movement_range_x":0,"movement_range_y":0,
        "trainer_type":"TRAINER_TYPE_NONE","trainer_sight_or_berry_tree_id":"0",
        "script":"PetalburgCity_EventScript_TeerthCar","flag":"0",
    }
    existing=[i for i,o in enumerate(objects) if o.get("local_id")==CAR_ID]
    if existing:
        assert existing==[9],"Car must stay in its appended local-ID slot"
        objects[9]=car
    else:
        assert len(objects)==9,"Review new local IDs before appending"
        objects.append(car)
    room["coord_events"]=[e for e in room["coord_events"]
                           if not e["script"].startswith("PetalburgCity_EventScript_TeerthCar")
                           and e["script"]!="PetalburgCity_EventScript_ParkingArch"]
    for x,y in sorted(APPROACH):
        room["coord_events"].append({
            "type":"trigger","x":x,"y":y,"elevation":3,
            "var":"VAR_TEMP_1","var_value":"0",
            "script":"PetalburgCity_EventScript_TeerthCarApproach",
        })
    room["bg_events"]=[e for e in room["bg_events"]
                      if e.get("script") not in ("PetalburgCity_EventScript_TeerthCar",
                                                "PetalburgCity_EventScript_ClosedParking")]
    for x,y in sorted(FOOTPRINT):
        room["bg_events"].append({
            "type":"sign","x":x,"y":y,"elevation":3,
            "player_facing_dir":"BG_EVENT_PLAYER_FACING_ANY",
            "script":"PetalburgCity_EventScript_TeerthCar",
        })
    for x in (16,17):
        room["bg_events"].append({
            "type":"sign","x":x,"y":9,"elevation":3,
            "player_facing_dir":"BG_EVENT_PLAYER_FACING_ANY",
            "script":"PetalburgCity_EventScript_ClosedParking",
        })
    path.write_text(json.dumps(room,indent=2)+"\n",encoding="utf-8")
    path=ROOT/"data/layouts/PetalburgCity/map.bin"
    raw=path.read_bytes()
    blocks=list(struct.unpack(f"<{len(raw)//2}H",raw))
    for x,y in OLD_FOOTPRINT:
        blocks[y*30+x]&=~0xC00
    for x,y in FOOTPRINT|RIGHT_GATE|{(15,8),(15,9)}:
        # Preserve artwork and elevation; reserve collision for the actual
        # two-tile-wide, three-tile-tall car, not its transparent 64px canvas.
        blocks[y*30+x]=(blocks[y*30+x]&~0xC00)|0x400
    for x,tile in ((16,0x2C0),(17,0x2C1)):
        blocks[9*30+x]=(blocks[9*30+x]&~0x3FF)|tile
    path.write_bytes(struct.pack(f"<{len(blocks)}H",*blocks))
    build_closed_barrier()
    print("Petalburg: car blocks left entrance, striped right barrier, 13 approach triggers.")


if __name__=="__main__":
    main()
