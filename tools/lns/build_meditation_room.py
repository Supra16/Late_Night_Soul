#!/usr/bin/env python3
"""Build the meditation interior from the supplied med-room sprite sheets."""
from pathlib import Path
import argparse
import json
import struct
import numpy as np
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
W, H = 17, 14
PREFIX = "Gemini_Generated_Image_2e6d150cd106eb22"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--source",type=Path,default=Path.home()/"Desktop/Pokemon Late Night Soul/med-room")
    args = parser.parse_args()
    sheets = {}
    for n in range(6):
        suffix = f" ({n})" if n else ""
        sheets[n] = Image.open(args.source/f"{PREFIX}{suffix}.png").convert("RGBA")

    def sprite(n,box,size):
        im = sheets[n].crop(box)
        bbox = im.getchannel("A").point(lambda v:255 if v>=128 else 0).getbbox()
        assert bbox, (n,box)
        return im.crop(bbox).resize(size,Image.Resampling.NEAREST)

    floor = sprite(0,(512,64,1024,576),(32,32))
    wall = sprite(0,(512,672,1536,1280),(240,64))
    mat = sprite(0,(1280,64,1536,576),(32,16))
    canvas = Image.new("RGBA",(W*16,H*16),(0,0,0,255))
    for y in range(64,208,32):
        for x in range(16,256,32):
            canvas.alpha_composite(floor,(x,y))
    canvas.alpha_composite(wall,(16,8))
    # Build one continuous timber perimeter instead of stretching separate
    # corner-bearing strips (which repeated ceiling beams down the sides).
    # Match the reference's plain side posts, mitered trim and solid sill.
    frame = Image.new("RGBA",canvas.size)
    d = ImageDraw.Draw(frame)
    timber = (172,115,65,255)
    shade = (115,74,41,255)
    light = (205,156,98,255)
    d.rectangle((0,0,W*16-1,7),fill=timber)
    d.rectangle((0,0,15,H*16-1),fill=timber)
    d.rectangle((W*16-16,0,W*16-1,H*16-1),fill=timber)
    d.rectangle((0,H*16-16,W*16-1,H*16-1),fill=timber)
    d.rectangle((0,0,W*16-1,H*16-1),outline=shade,width=2)
    d.line([(3,3),(W*16-4,3),(W*16-4,H*16-4),(3,H*16-4),(3,3)],fill=(189,131,74,255),width=1)
    d.line([(14,8),(14,H*16-16),(W*16-15,H*16-16),(W*16-15,8)],fill=shade,width=2)
    d.line([(12,6),(12,H*16-14),(W*16-13,H*16-14),(W*16-13,6)],fill=light,width=1)
    # Short diagonal miters connect the inner and outer trim at each corner.
    for x,inner_x in ((2,12),(W*16-3,W*16-13)):
        d.line((x,2,inner_x,6),fill=shade,width=1)
        d.line((x,H*16-3,inner_x,H*16-14),fill=shade,width=1)
    canvas.alpha_composite(frame)
    canvas.alpha_composite(mat,(128,208))
    collision = np.ones((H,W),dtype=bool)
    collision[4:13,1:16] = False
    collision[13,8:10] = False
    objects = []

    def place(n,box,size,xy,footprint=None):
        im = sprite(n,box,size)
        canvas.alpha_composite(im,xy)
        objects.append(im)
        if footprint:
            x1,y1,x2,y2 = footprint
            collision[y1:y2,x1:x2] = True
        return im

    # Centered circular garden window and the two tall rear-wall features.
    place(1,(96,96,1952,1984),(40,40),(120,24))
    place(2,(464,64,1584,2016),(32,56),(36,24),(2,4,5,5))
    place(4,(672,176,1376,1024),(32,40),(208,16))
    place(5,(416,1152,688,1664),(16,32),(16,48),(1,4,2,5))
    # Low meditation platform: incense, black cushion, and folded towel.
    place(3,(48,384,976,720),(72,24),(104,72),(6,4,11,6))
    cushion_base = canvas.crop((112,64,160,96))
    cushion = place(3,(1344,416,1728,656),(24,16),(128,72))
    incense = place(3,(448,1400,576,1616),(8,20),(112,64))
    towel = place(3,(1424,1456,1632,1632),(12,12),(156,76))
    place(4,(480,1152,1568,1936),(48,32),(208,64),(13,4,16,6))
    # Three symmetric columns centered on the platform's x=140 centerline.
    for x,y in ((64,128),(64,160),(128,128),(192,128),(128,160),(192,160)):
        place(5,(512,512,944,896),(24,16),(x,y),(x//16,y//16,(x+23)//16+1,y//16+1))
    place(5,(1136,544,1472,896),(16,16),(48,120),(3,7,4,9))
    place(5,(1360,1152,1680,1648),(24,32),(16,176),(1,11,3,13))
    place(5,(880,1152,1200,1664),(24,32),(48,176),(3,11,5,13))
    # Small wall sign above and to the right of the platform.
    d = ImageDraw.Draw(canvas)
    d.rectangle((176,48,191,63),fill=(115,74,41))
    d.rectangle((178,50,189,61),fill=(222,205,156))
    for y in (53,56,59):
        d.line((180,y,187,y),fill=(90,65,41))

    groups = [[floor,mat],[wall,frame],[objects[0]],
              [objects[1]],objects[2:9],objects[9:]]
    palettes = []
    for group in groups:
        p = np.concatenate([np.asarray(im).reshape(-1,4) for im in group])
        p = p[p[:,3]>=128,:3]
        q = Image.fromarray(p.reshape(1,-1,3)).quantize(colors=15,dither=Image.Dither.NONE)
        colors = np.array(q.getpalette()[:45]).reshape(15,3)
        palettes.append(((colors>>3)*255//31).astype(np.uint8))
    # Bank seven is always opaque black, matching the cafe's outside border.
    palettes += [palettes[1].copy(),np.zeros((15,3),dtype=np.uint8)]
    tiles = [bytes(64),bytes([1]*64)]
    tile_lookup = {raw:i for i,raw in enumerate(tiles)}
    metas = [(0x7001,)*4+(0,)*4]
    attrs = [0]
    meta_lookup = {}
    grid = []
    pixels = np.asarray(canvas.convert("RGB")).astype(np.int32)
    preview = Image.new("RGB",canvas.size)
    def encode_meta(mx,my,source,behavior=0,render=False):
        refs = []
        for dy,dx in ((0,0),(0,8),(8,0),(8,8)):
            x,y = mx*16+dx,my*16+dy
            sample = source[y:y+8,x:x+8].reshape(64,3)
            candidates = []
            for bank,palette in enumerate(palettes):
                distances = ((sample[:,None,:]-palette.astype(np.int32)[None,:,:])**2*np.array([3,4,2])).sum(axis=2)
                indices = distances.argmin(axis=1)
                candidates.append((int(distances[np.arange(64),indices].sum()),bank,indices))
            _,bank,indices = min(candidates,key=lambda v:v[0])
            raw = (indices+1).astype(np.uint8).tobytes()
            if raw not in tile_lookup:
                tile_lookup[raw] = len(tiles)
                tiles.append(raw)
            refs.append((bank<<12)|tile_lookup[raw])
            if render:
                preview.paste(Image.fromarray(palettes[bank][indices].reshape(8,8,3)),(x,y))
        key = (*refs,behavior)
        if key not in meta_lookup:
            meta_lookup[key] = len(metas)
            metas.append((*refs,0,0,0,0))
            attrs.append(behavior)
        return meta_lookup[key]

    for my in range(H):
        for mx in range(W):
            behavior = 0x65 if my==13 and mx in (8,9) else (0x80 if my==5 and 6<=mx<11 else 0)
            index = encode_meta(mx,my,pixels,behavior,True)
            grid.append(index|0x3000|(0xC00 if collision[my,mx] else 0))
    # Six metatiles cover the cushion area. Only the cushion shifts; the
    # platform, incense and towel remain fixed. Export IDs for the field script.
    frame_constants = []
    for name,offset in (("STILL",0),("LEFT",-2),("RIGHT",2)):
        variant = canvas.copy()
        variant.paste(cushion_base,(112,64))
        variant.alpha_composite(cushion,(128+offset,72))
        variant.alpha_composite(incense,(112,64))
        variant.alpha_composite(towel,(156,76))
        source = np.asarray(variant.convert("RGB")).astype(np.int32)
        for i,(mx,my) in enumerate(( (x,y) for y in (4,5) for x in (7,8,9) )):
            index = encode_meta(mx,my,source,0x80 if my==5 else 0)
            frame_constants.append(f".equ SURYA_CUSHION_{name}_{i}, {index}\n")
    assert len(tiles)<=1024, len(tiles)
    assert len(metas)<=512, len(metas)
    for kind,start in (("primary",0),("secondary",512)):
        dest = ROOT/f"data/tilesets/{kind}/surya_meditation"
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
            for i,palette in enumerate(palettes):
                (dest/f"{i:02}.pal").write_text("JASC-PAL\n0100\n16\n255 0 255\n"+"".join(f"{r} {g} {b}\n" for r,g,b in palette),encoding="ascii")
    layout = ROOT/"data/layouts/SuryaMeditation"
    layout.mkdir(parents=True,exist_ok=True)
    (layout/"map.bin").write_bytes(struct.pack(f"<{len(grid)}H",*grid))
    (layout/"border.bin").write_bytes(struct.pack("<4H",*([0x3C00]*4)))
    (layout/"cushion-frames.inc").write_text("".join(frame_constants),encoding="ascii")
    (layout/"asset-info.json").write_text(json.dumps({"width":W,"height":H,"source":"med-room/med-ref.jpeg","tile_count":len(tiles),"metatile_count":len(metas),"entry":[8,12],"practice_cushions":6,"cushion_columns":[76,140,204],"cushion_rows":[128,160],"platform_center_x":140,"bowl_bounds":[48,120,64,136],"platform_front":[8,6],"mural_bounds":[120,24,160,64],"continuous_wall_frame":True,"fountain_bounds":[36,24,68,80],"ceiling_beam_bottom":22},indent=2))
    preview.save(Path.home()/"AppData/Local/Temp/opencode/meditation-internal-check.png")
    print(f"Meditation room: {W}x{H}, {len(tiles)} tiles, {len(metas)} metatiles")


if __name__=="__main__":
    main()
