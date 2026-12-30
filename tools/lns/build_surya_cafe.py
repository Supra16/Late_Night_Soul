#!/usr/bin/env python3
"""Convert the supplied cafe sheets into a native Emerald room and tilesets."""
from pathlib import Path
import argparse
import json
import struct
import numpy as np
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
PREFIX = "Gemini_Generated_Image_9cdbdf51c888aebd"
W, H = 19, 17


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--source", type=Path, default=Path.home() / "Desktop/Pokemon Late Night Soul/cafe_assets")
    args = parser.parse_args()
    sheets = {}
    for i in range(7):
        suffix = f" ({i})" if i else ""
        sheets[i] = Image.open(args.source / f"{PREFIX}{suffix}.png").convert("RGBA")

    def sprite(sheet, box, size):
        im = sheets[sheet].crop(box)
        bounds = im.getchannel("A").point(lambda a: 255 if a >= 128 else 0).getbbox()
        assert bounds
        return im.crop(bounds).resize(size, Image.Resampling.NEAREST)

    floor = sprite(0, (128,384,896,1152), (32,32))
    rug = sprite(0, (1136,224,1936,1280), (96,112))
    mat = sprite(0, (1280,1536,1792,1792), (32,16))
    canvas = Image.new("RGBA", (W*16,H*16), (0,0,0,255))
    collision = np.ones((H,W), dtype=bool)
    for y in range(64,256,32):
        for x in range(16,288,32):
            canvas.alpha_composite(floor,(x,y))
    collision[4:16,1:18] = False
    d = ImageDraw.Draw(canvas)
    # Stepped, warm plaster wall with wooden wainscoting from the reference.
    d.rectangle((8,8,295,63),fill=(65,57,49))
    d.rectangle((16,16,287,47),fill=(238,213,156))
    d.line((17,18,286,18),fill=(255,238,189),width=2)
    d.rectangle((16,48,287,63),fill=(139,82,41))
    for x in range(16,288,8):
        d.line((x,50,x,62),fill=(106,57,32))
    d.line((16,48,287,48),fill=(189,123,65),width=3)
    d.rectangle((0,48,15,271),fill=(57,49,41))
    d.rectangle((288,48,303,271),fill=(57,49,41))
    d.line((13,48,13,270),fill=(156,106,65),width=3)
    d.line((290,48,290,270),fill=(156,106,65),width=3)
    d.rectangle((16,256,287,271),fill=(106,57,32))
    for x in range(16,288,8):
        d.line((x,258,x,270),fill=(74,41,24))
    canvas.alpha_composite(rug,(16,112))
    canvas.alpha_composite(mat,(144,256))
    collision[16,9:11] = False
    # Lower-right side doorway to the meditation room. It opens east through
    # the side wall, away from both the counter and the Littleroot exit.
    d = ImageDraw.Draw(canvas)
    d.rectangle((288,208,303,239),fill=(106,65,32))
    d.rectangle((290,211,303,236),fill=(32,24,16))
    d.line((289,209,303,209),fill=(205,156,90),width=2)
    d.line((289,209,289,237),fill=(205,156,90),width=2)
    canvas.alpha_composite(mat.resize((16,16),Image.Resampling.NEAREST),(272,224))
    collision[14,18] = False
    # Separate lower-left doorway to the soccer tryout pitch.
    d.rectangle((0,208,15,239),fill=(106,65,32))
    d.rectangle((0,211,13,236),fill=(32,24,16))
    d.line((0,209,14,209),fill=(205,156,90),width=2)
    d.line((14,209,14,237),fill=(205,156,90),width=2)
    canvas.alpha_composite(mat.resize((16,16),Image.Resampling.NEAREST),(16,224))
    d.ellipse((20,227,27,234),fill=(246,246,238),outline=(32,32,32))
    d.rectangle((23,229,25,231),fill=(32,32,32))
    collision[14,0] = False
    objects = []

    def place(name, sheet, box, size, xy, footprint=None, trim_left=0):
        im = sprite(sheet,box,size)
        if trim_left:
            im = im.crop((trim_left,0,im.width,im.height))
            xy = (xy[0]+trim_left,xy[1])
        canvas.alpha_composite(im,xy)
        objects.append(im)
        if footprint:
            x1,y1,x2,y2 = footprint
            collision[y1:y2,x1:x2] = True

    # Book nook and wall decorations.
    place("left bookcase",1,(128,144,512,1024),(32,64),(16,16),(1,3,3,5))
    place("right bookcase",1,(624,176,1040,1024),(32,64),(48,16),(3,3,5,5))
    place("hanging plant",1,(1552,272,1888,848),(24,40),(88,8))
    place("hanging plant",1,(1552,272,1888,848),(24,40),(144,8))
    place("potted plant",1,(1152,608,1408,1008),(16,32),(80,48),(5,4,6,5))
    place("guitar",3,(912,1360,1152,1888),(16,40),(104,40),(6,4,8,5))
    place("wall pictures",6,(240,1168,1168,1600),(32,24),(112,16))
    place("wall shelf",6,(1248,480,1840,1024),(32,32),(192,16))
    place("menu",6,(208,512,1024,1024),(56,32),(232,16))
    place("trailing planter",1,(144,1072,400,1952),(16,56),(16,112),(1,7,2,11))
    # Left lounge: laptop table above, sofa and drink table below.
    place("laptop",2,(768,1200,1264,1808),(32,32),(40,120),(2,8,5,10))
    place("armchair",2,(256,1328,672,1776),(32,32),(80,112),(5,7,7,9))
    place("sofa",2,(256,256,640,1024),(24,48),(16,176),(1,11,3,14))
    place("drinks",2,(1344,1216,1840,1808),(32,32),(48,184),(3,12,5,14))
    place("armchair",2,(1408,448,1792,960),(24,32),(88,192),(5,12,7,14))
    # The upper dining set is removed. Block every occupied tile of the
    # remaining set, including the tabletop and chair backs, not just feet.
    place("table",3,(1152,256,1552,720),(32,32),(144,176),(9,11,11,13))
    place("chair",3,(560,864,816,1232),(16,32),(120,176),(7,11,9,13))
    place("chair",3,(1232,864,1488,1232),(16,32),(184,176),(11,11,13,13))
    # All four supplied counter sections. Match the lower sections' surface,
    # highlight, lip and cabinet baseline, then butt-join at x=192. A 32px-high
    # front section incorrectly stepped down over the return's rounded corner.
    place("rear corner",4,(256,128,640,512),(32,32),(160,48),(10,3,12,5))
    place("rear counter",4,(800,128,1536,448),(96,32),(192,48),(12,3,18,5))
    place("counter return",4,(256,640,640,1408),(32,80),(160,72),(10,4,12,10))
    place("front counter",4,(768,1024,1792,1408),(104,40),(184,112),(11,8,18,10),trim_left=8)
    place("espresso",5,(880,128,1200,416),(40,32),(208,32))
    place("grinder",5,(960,512,1088,752),(16,24),(264,40))
    place("sink",5,(912,864,1152,1344),(16,40),(272,72),(17,5,18,8))
    place("syrups",5,(896,1424,1152,1680),(16,16),(272,104))
    place("cups",4,(1536,1536,1792,1792),(16,16),(192,48))
    place("pastry case",4,(256,1536,688,1920),(40,24),(200,108))
    place("register",4,(800,1568,992,1792),(16,16),(248,112))
    # Closed staff area, including the seam along the right-hand wall.
    collision[3:10,10:12] = True
    collision[8:10,11:18] = True
    # Keep the staff floor behind the continuous blocked front edge.
    collision[8,12:17] = False
    # Open variant of the corner bookcase: a real north-facing passage.
    open_canvas = canvas.copy()
    od = ImageDraw.Draw(open_canvas)
    od.rectangle((16,16,47,79),fill=(139,90,49))
    od.rectangle((20,24,45,79),fill=(32,24,16))
    od.line((19,23,46,23),fill=(205,156,98),width=2)
    od.line((19,23,19,79),fill=(205,156,98),width=2)
    # Blank metatile zero is always a solid border. Split graphics at Emerald's
    # fixed 512-tile boundary; both tilesets share the same palette table.
    sample_groups = [[floor,mat], [rug], objects[:8], objects[8:14], objects[14:20], objects[20:], [canvas.crop((0,0,W*16,64))]]
    palettes = []
    for group in sample_groups:
        pixels = np.concatenate([np.asarray(im).reshape(-1,4) for im in group])
        rgb = pixels[pixels[:,3]>=128,:3]
        q = Image.fromarray(rgb.reshape(1,-1,3)).quantize(colors=15,dither=Image.Dither.NONE)
        colors = np.array(q.getpalette()[:45]).reshape(15,3)
        palettes.append(((colors>>3)*255//31).astype(np.uint8))
    # Opaque black border graphics, not transparent tile zero: transparency
    # exposes whatever background graphics/palette the field renderer retains.
    palettes.append(np.zeros((15,3),dtype=np.uint8))
    pixels = np.asarray(canvas.convert("RGB")).astype(np.int32)
    tiles = [bytes(64), bytes([1]*64)]
    lookup = {raw:i for i,raw in enumerate(tiles)}
    metas = [(0x7001,)*4+(0,)*4]
    attributes = [0]
    meta_lookup = {}
    grid = []
    preview = Image.new("RGB",canvas.size)
    def encode_meta(mx,my,source,behavior=0,render=False):
        refs = []
        for dy,dx in ((0,0),(0,8),(8,0),(8,8)):
            x,y = mx*16+dx,my*16+dy
            p = source[y:y+8,x:x+8].reshape(64,3)
            candidates = []
            for bank,colors in enumerate(palettes):
                distance = ((p[:,None,:]-colors.astype(np.int32)[None,:,:])**2*np.array([3,4,2])).sum(axis=2)
                indices = distance.argmin(axis=1)
                candidates.append((int(distance[np.arange(64),indices].sum()),bank,indices))
            _,bank,indices = min(candidates,key=lambda c:c[0])
            raw = (indices+1).astype(np.uint8).tobytes()
            if raw not in lookup:
                lookup[raw] = len(tiles)
                tiles.append(raw)
            refs.append((bank<<12)|lookup[raw])
            if render:
                preview.paste(Image.fromarray(palettes[bank][indices].reshape(8,8,3)),(x,y))
        key = (*refs,behavior)
        if key not in meta_lookup:
            meta_lookup[key] = len(metas)
            metas.append((*refs,0,0,0,0))
            attributes.append(behavior)
        return meta_lookup[key]

    for my in range(H):
        for mx in range(W):
            behavior = 0x65 if my==16 and mx in (9,10) else (0x80 if my==9 and 12<=mx<17 else 0)
            if (mx,my)==(18,14):
                behavior = 0x62  # MB_EAST_ARROW_WARP
            if (mx,my)==(0,14):
                behavior = 0x63  # MB_WEST_ARROW_WARP
            meta = encode_meta(mx,my,pixels,behavior,True)
            grid.append(meta | (0xC00 if collision[my,mx] else 0) | 0x3000)
    open_pixels = np.asarray(open_canvas.convert("RGB")).astype(np.int32)
    door_constants = []
    for i,(x,y) in enumerate(( (x,y) for y in range(1,5) for x in (1,2) )):
        meta = encode_meta(x,y,open_pixels,0x64 if (x,y)==(2,4) else 0)
        door_constants.append(f".equ SURYA_BOOKSHELF_OPEN_{i}, {meta}\n")
    assert len(tiles)<=1024, len(tiles)
    assert len(metas)<=512, len(metas)
    for kind,start in (("primary",0),("secondary",512)):
        dest = ROOT/f"data/tilesets/{kind}/surya_cafe"
        dest.mkdir(parents=True,exist_ok=True)
        subset = tiles[start:start+512]
        sheet = Image.new("P",(128,256),0)
        sheet.putpalette([255,0,255]+palettes[0].reshape(-1).tolist()+[0]*720)
        for i,raw in enumerate(subset):
            sheet.paste(Image.frombytes("P",(8,8),raw),((i%16)*8,(i//16)*8))
        sheet.save(dest/"tiles.png")
        mt = metas if kind=="primary" else [(0,)*8]
        at = attributes if kind=="primary" else [0]
        (dest/"metatiles.bin").write_bytes(b"".join(struct.pack("<8H",*m) for m in mt))
        (dest/"metatile_attributes.bin").write_bytes(struct.pack(f"<{len(at)}H",*at))
        if kind=="primary":
            for i,colors in enumerate(palettes):
                (dest/f"{i:02}.pal").write_text("JASC-PAL\n0100\n16\n255 0 255\n"+"".join(f"{r} {g} {b}\n" for r,g,b in colors),encoding="ascii")
    layout = ROOT/"data/layouts/SuryaCafe"
    layout.mkdir(parents=True,exist_ok=True)
    (layout/"map.bin").write_bytes(struct.pack(f"<{len(grid)}H",*grid))
    (layout/"border.bin").write_bytes(struct.pack("<4H",*([0x3C00]*4)))
    (layout/"bookshelf-door.inc").write_text("".join(door_constants),encoding="ascii")
    (layout/"asset-info.json").write_text(json.dumps({"width":W,"height":H,"tile_count":len(tiles),"metatile_count":len(metas),"source":"cafe_assets, cafe_ref.jpeg","entry":[10,15],"staff_area":[12,5,17,8],"counter_segments":4,"staff_opening":None,"front_join":{"x":192,"surface_y":117,"lip_y":133,"baseline_y":151,"overlap_pixels":0},"dining_tables":1,"trainer_spaces":[[8,5],[9,5]]},indent=2))
    preview.save(Path.home()/"AppData/Local/Temp/opencode/surya-cafe-internal-check.png")
    print(f"Surya cafe: {W}x{H}, {len(tiles)} tiles, {len(metas)} metatiles")


if __name__ == "__main__":
    main()
