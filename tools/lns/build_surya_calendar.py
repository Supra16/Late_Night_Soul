#!/usr/bin/env python3
"""Build the three-stage study using the supplied café art, not placeholder tiles."""
from pathlib import Path
import json
import struct
import numpy as np
from PIL import Image
try:
    from .render_surya_study import render
except ImportError:
    from render_surya_study import render

ROOT = Path(__file__).resolve().parents[2]
W,H = 33,17
GATES = [
    {"tile":[8,9],"plates":[[4,11],[6,9]],"flag":"FLAG_SURYA_CALENDAR_GATE_1"},
    {"tile":[20,8],"flag":"FLAG_SURYA_CALENDAR_GATE_2"},
    {"tile":[28,4],"flag":"FLAG_SURYA_CALENDAR_GATE_3"},
]
BRIDGE = (14,8)
BRIDGE_PLATE = (11,11)
SHORTCUT_LEVER = (20,3)
FINALE_ENTRY = (23,5)
CRATE_START = (25,12)
FINAL_PLATES = ((26,6),(30,9),(26,13))


def main():
    source = Path.home()/"Desktop/Pokemon Late Night Soul/cafe_assets"
    im,blocked,bare,bridge,groups = render(source)
    palettes = []
    for group in groups:
        pixels = np.concatenate([np.asarray(a).reshape(-1,4) for a in group])
        rgb = pixels[pixels[:,3]>=128,:3]
        quantized = Image.fromarray(rgb.reshape(1,-1,3)).quantize(colors=15,dither=Image.Dither.NONE)
        colors = np.array((quantized.getpalette()+[0]*45)[:45]).reshape(15,3)
        palettes.append(((colors>>3)*255//31).astype(np.uint8))
    palettes.append(np.zeros((15,3),dtype=np.uint8))
    tiles = [bytes(64),bytes([1]*64)]
    tile_lookup = {raw:i for i,raw in enumerate(tiles)}
    black_ref = ((len(palettes)-1)<<12)|1
    metas,attrs = [(black_ref,)*4+(0,)*4],[0]
    meta_lookup = {}
    preview = Image.new("RGB",im.size)

    def encode(tile,behavior=0,xy=None):
        refs = []
        for dx,dy in ((0,0),(8,0),(0,8),(8,8)):
            rgb = np.asarray(tile.crop((dx,dy,dx+8,dy+8)).convert("RGB")).reshape(64,3).astype(np.int32)
            best = None
            for bank,colors in enumerate(palettes):
                distance = ((rgb[:,None,:]-colors.astype(np.int32)[None,:,:])**2*np.array([3,4,2])).sum(axis=2)
                indices = distance.argmin(axis=1)
                error = int(distance[np.arange(64),indices].sum())
                if best is None or error<best[0]:
                    best = error,bank,indices
            _,bank,indices = best
            raw = (indices+1).astype(np.uint8).tobytes()
            if raw not in tile_lookup:
                tile_lookup[raw] = len(tiles)
                tiles.append(raw)
            refs.append(tile_lookup[raw]|(bank<<12))
            if xy:
                preview.paste(Image.fromarray(palettes[bank][indices].reshape(8,8,3)),(xy[0]+dx,xy[1]+dy))
        key = (*refs,behavior)
        if key not in meta_lookup:
            meta_lookup[key] = len(metas)
            metas.append((*refs,0,0,0,0))
            attrs.append(behavior)
        return meta_lookup[key]

    def crop(image,x,y):
        return image.crop((x*16,y*16,x*16+16,y*16+16))

    grid = []
    for y in range(H):
        for x in range(W):
            behavior = 0x65 if (x,y)==(4,15) else 0
            meta = encode(crop(im,x,y),behavior,(x*16,y*16))
            grid.append(0x3000|meta|(0xC00 if blocked[y][x] else 0))
    bridge_open = encode(bridge)
    open_ids = [encode(crop(bare,8,9)),bridge_open,encode(crop(bare,28,4))]
    entry_open = encode(crop(bare,*FINALE_ENTRY))
    bridge_closed = grid[BRIDGE[1]*W+BRIDGE[0]]&0xFFF
    for i,g in enumerate(GATES):
        g["open_metatile"] = open_ids[i]
    assert len(tiles)<=1024, len(tiles)
    assert len(metas)<=512, len(metas)
    for kind,start in (("primary",0),("secondary",512)):
        dest = ROOT/f"data/tilesets/{kind}/surya_calendar"
        dest.mkdir(parents=True,exist_ok=True)
        sheet = Image.new("P",(128,256),0)
        sheet.putpalette([255,0,255]+palettes[0].reshape(-1).tolist()+[0]*720)
        for i,raw in enumerate(tiles[start:start+512]):
            sheet.paste(Image.frombytes("P",(8,8),raw),((i%16)*8,(i//16)*8))
        sheet.save(dest/"tiles.png")
        mt,at = (metas,attrs) if kind=="primary" else ([(0,)*8],[0])
        (dest/"metatiles.bin").write_bytes(b"".join(struct.pack("<8H",*m) for m in mt))
        (dest/"metatile_attributes.bin").write_bytes(struct.pack(f"<{len(at)}H",*at))
        if kind=="primary":
            for bank,colors in enumerate(palettes):
                (dest/f"{bank:02}.pal").write_text(
                    "JASC-PAL\n0100\n16\n255 0 255\n"+"".join(f"{r} {g} {b}\n" for r,g,b in colors),encoding="ascii")
    layout = ROOT/"data/layouts/SuryaCalendar"
    layout.mkdir(parents=True,exist_ok=True)
    (layout/"map.bin").write_bytes(struct.pack(f"<{len(grid)}H",*grid))
    (layout/"border.bin").write_bytes(struct.pack("<4H",*([0x3C00]*4)))
    (layout/"puzzle.json").write_text(json.dumps({
        "width":W,"height":H,"gates":GATES,"calendar":[28,2],
        "nihaal_start":[4,12],"player_start":[4,14],"bridge":BRIDGE,
        "bridge_plate":BRIDGE_PLATE,"shortcut_lever":SHORTCUT_LEVER,
        "finale_entry":FINALE_ENTRY,"crate_start":CRATE_START,
        "final_plates":FINAL_PLATES,
        "finale_reset":[25,13],"resets":[[2,14],[9,14],[30,14]],
        "art_source":"supplied cafe_assets sheets",
        "tile_count":len(tiles),"metatile_count":len(metas),"palette_banks":len(palettes),
        "entry_open_metatile":entry_open
    },indent=2))
    (ROOT/"include/surya_calendar_generated.h").write_text(
        "#ifndef GUARD_SURYA_CALENDAR_GENERATED_H\n#define GUARD_SURYA_CALENDAR_GENERATED_H\n"
        + "".join(f"#define SURYA_CALENDAR_GATE_{i+1}_OPEN {m}\n" for i,m in enumerate(open_ids))
        + f"#define SURYA_CALENDAR_WIDTH {W}\n#define SURYA_CALENDAR_HEIGHT {H}\n"
        + f"#define SURYA_CALENDAR_BRIDGE_OPEN {bridge_open}\n#define SURYA_CALENDAR_BRIDGE_CLOSED {bridge_closed}\n"
        + f"#define SURYA_CALENDAR_ENTRY_OPEN {entry_open}\n"
        + "#endif\n",encoding="ascii")
    preview.save(Path.home()/"AppData/Local/Temp/opencode/calendar-internal-check.png")
    print(f"Study: {len(tiles)} native tiles, {len(metas)} metatiles; café-matched art, preserved room layout.")


if __name__=="__main__":
    main()
