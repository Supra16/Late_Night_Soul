#!/usr/bin/env python3
"""Place the Gallery scene in Scenic Town without renumbering existing IDs."""
import json
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[2]


def save(path,data):
    (ROOT/path).write_text(json.dumps(data,indent=2)+"\n",encoding="utf-8",newline="\n")


def main():
    path="data/maps/OldaleTown/map.json"
    town=json.loads((ROOT/path).read_text(encoding="utf-8"))
    # Retain slot 1 so no later IDs move, but retire the bystander permanently.
    town["object_events"][0]["local_id"]="LOCALID_OLDALE_RETIRED_GIRL"
    town["object_events"][0]["flag"]="FLAG_HIDE_OLDALE_GIRL"
    # The original four slots and every warp/connection remain untouched.
    town["object_events"]=[o for o in town["object_events"]
                           if not o.get("local_id","").startswith("LOCALID_SCENIC_GALLERY_")]
    def actor(name,gfx,x,y):
        return {
            "local_id":"LOCALID_SCENIC_GALLERY_"+name,"graphics_id":gfx,
            "x":x,"y":y,"elevation":3,"movement_type":"MOVEMENT_TYPE_FACE_DOWN",
            "movement_range_x":0,"movement_range_y":0,"trainer_type":"TRAINER_TYPE_NONE",
            "trainer_sight_or_berry_tree_id":"0",
            "script":"NihaalGallery_EventScript_Remote" if name=="NIHAAL" else "0x0",
            "flag":"FLAG_NIHAAL_GALLERY_HIDE_CAST",
        }
    town["object_events"] += [
        actor("NIHAAL","OBJ_EVENT_GFX_NIHAAL",15,17),
        actor("OPERATIVE","OBJ_EVENT_GFX_MAGMA_MEMBER_M",17,9),
        actor("DUGTRIO","OBJ_EVENT_GFX_SPECIES(DUGTRIO)",15,9),
        actor("JT","OBJ_EVENT_GFX_BOY_3",6,17),
    ]
    save(path,town)
    path=ROOT/"data/layouts/OldaleTown/map.bin"
    blocks=list(struct.unpack("<400H",path.read_bytes()))
    for x in (15,16,17):
        blocks[12*20+x]=0x3C14  # Existing native timber back fence.
    path.write_bytes(struct.pack("<400H",*blocks))
    # The removed yard was appended last. No remaining IDs may shift.
    path="data/maps/map_groups.json"
    groups=json.loads((ROOT/path).read_text(encoding="utf-8"))
    group=groups["gMapGroup_IndoorLittleroot"]
    if "NihaalYard" in group:
        assert group[-1]=="NihaalYard"
        group.pop()
    save(path,groups)
    path="data/layouts/layouts.json"
    layouts=json.loads((ROOT/path).read_text(encoding="utf-8"))
    if any(l["id"]=="LAYOUT_NIHAAL_YARD" for l in layouts["layouts"]):
        assert layouts["layouts"][-1]["id"]=="LAYOUT_NIHAAL_YARD"
        layouts["layouts"].pop()
    save(path,layouts)
    print("Scenic Town: original slots 1-4 preserved; Gallery cast appended as 5-8.")


if __name__=="__main__":
    main()
