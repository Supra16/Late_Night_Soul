#!/usr/bin/env python3
"""Build native pixel-art soccer room, ball, and shared puzzle definitions."""
from pathlib import Path
import json
import struct
from collections import deque
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
W,H = 17,16
BOARD = [
    "###########",
    "#....#....#",
    "#..#......#",
    "#.....##..#",
    "#.#.......#",
    "#....#....#",
    "#..#......#",
    "#.........#",
    "####...####",
]
ORIGIN = (3,3)
ROUNDS = [
    {"ball":[6,8],"goal":[11,5]},
    {"ball":[6,8],"goal":[5,8]},
    {"ball":[6,8],"goal":[11,9]},
]
COLORS = [(255,0,255),(0,0,0),(32,57,41),(49,98,65),(74,131,74),
          (106,156,90),(238,238,205),(123,82,49),(189,131,74),
          (238,139,49),(172,57,49),(106,123,131),(41,65,82),
          (65,90,115),(205,213,213),(255,255,246)]
COLORS = [tuple((c//8)*255//31 for c in rgb) for rgb in COLORS]


def solution(ball,goals):
    floor = {(x+3,y+3) for y,row in enumerate(BOARD) for x,c in enumerate(row) if c!="#"}
    start = ((8,10),tuple(ball),0)
    q = deque([(start,"")])
    seen = {start}
    while q:
        (p,b,stage),path = q.popleft()
        if stage==len(goals):
            return path
        for letter,(dx,dy) in zip("DULR",((0,1),(0,-1),(-1,0),(1,0))):
            n = p[0]+dx,p[1]+dy
            nb = b
            next_stage = stage
            if n not in floor:
                continue
            if n==b:
                nb = b[0]+dx,b[1]+dy
                if nb not in floor or not (4<=nb[0]<=12 and 4<=nb[1]<=10):
                    continue
                if nb==tuple(goals[stage]):
                    next_stage += 1
            state = n,nb,next_stage
            if state not in seen:
                seen.add(state)
                q.append((state,path+letter))
    raise ValueError("Unsolvable ordered time trial")


def main():
    im = Image.new("P",(W*16,H*16),1)
    im.putpalette([v for rgb in COLORS for v in rgb]+[0]*720)
    d = ImageDraw.Draw(im)
    collision = [[True]*W for _ in range(H)]
    d.rectangle((0,0,271,255),fill=7,outline=1,width=2)
    d.rectangle((14,14,257,239),fill=12,outline=8,width=2)
    for y in range(2,15):
        for x in range(1,16):
            collision[y][x] = False
            d.rectangle((x*16,y*16,x*16+15,y*16+15),fill=13)
            d.line((x*16,y*16+15,x*16+15,y*16+15),fill=12)
    d.text((40,18),"FINAL TRYOUT",fill=15)
    for by,row in enumerate(BOARD):
        for bx,c in enumerate(row):
            x,y = bx+3,by+3
            px,py = x*16,y*16
            collision[y][x] = c=="#"
            # Draw the same turf under every prop, including bench gaps.
            d.rectangle((px,py,px+15,py+15),fill=3 if by%2 else 4)
            for i,j in ((3,4),(10,11)):
                d.point((px+i,py+j),fill=5)
            if c=="#":
                if bx in (0,10) or by in (0,8):
                    d.rectangle((px,py,px+15,py+15),fill=2,outline=6)
                    d.line((px+4,py+2,px+4,py+13),fill=3)
                    d.line((px+11,py+2,px+11,py+13),fill=3)
                elif bx+1<11 and row[bx+1]=="#" or bx>0 and row[bx-1]=="#":
                    d.rectangle((px,py+3,px+15,py+12),fill=8,outline=7)
                    d.line((px+2,py+7,px+13,py+7),fill=7)
                    d.line((px+3,py+13,px+3,py+15),fill=1)
                    d.line((px+12,py+13,px+12,py+15),fill=1)
                else:
                    d.polygon(((px+7,py+2),(px+2,py+13),(px+13,py+13)),fill=9,outline=7)
                    d.line((px+5,py+8,px+10,py+8),fill=15,width=2)
    for number,r in enumerate(ROUNDS,1):
        x,y = r["goal"]
        px,py = x*16,y*16
        d.rectangle((px,py,px+15,py+15),fill=2)
        for n in (3,7,11):
            d.line((px+n,py+1,px+n,py+14),fill=11)
            d.line((px+1,py+n,px+14,py+n),fill=11)
        d.rectangle((px,py,px+15,py+15),outline=15,width=2)
        d.rectangle((px+4,py+3,px+11,py+12),fill=10)
        d.text((px+5,py+1),str(number),fill=15)
    # Reset control and notebook are beside the pitch, never inside it.
    for x,y,kind in ((5,13,"RESET"),(12,13,"NOTES"),(13,1,"SCORE")):
        px,py = x*16,y*16
        collision[y][x] = True
        d.rectangle((px,py,px+15,py+15),fill=7,outline=1)
        d.rectangle((px+2,py+2,px+13,py+13),fill=6)
        if kind=="RESET":
            d.ellipse((px+4,py+4,px+11,py+11),fill=10,outline=1)
        elif kind=="NOTES":
            for off in (5,8,11):
                d.line((px+4,py+off,px+11,py+off),fill=7)
        else:
            d.text((px+3,py+1),"3",fill=10)
    # Clear, centered return mat.
    d.rectangle((128,240,143,255),fill=9,outline=6)
    collision[15][8] = False
    tiles = [bytes(64),bytes([1]*64)]
    tile_lookup = {raw:i for i,raw in enumerate(tiles)}
    metas = [(1,1,1,1,0,0,0,0)]
    attrs = [0]
    meta_lookup = {}
    grid = []
    for y in range(H):
        for x in range(W):
            refs = []
            for dx,dy in ((0,0),(8,0),(0,8),(8,8)):
                raw = im.crop((x*16+dx,y*16+dy,x*16+dx+8,y*16+dy+8)).tobytes()
                if raw not in tile_lookup:
                    tile_lookup[raw] = len(tiles)
                    tiles.append(raw)
                refs.append(tile_lookup[raw])
            behavior = 0x65 if (x,y)==(8,15) else 0
            key = (*refs,behavior)
            if key not in meta_lookup:
                meta_lookup[key] = len(metas)
                metas.append((*refs,0,0,0,0))
                attrs.append(behavior)
            grid.append(0x3000|meta_lookup[key]|(0xC00 if collision[y][x] else 0))
    assert len(tiles)<512 and len(metas)<512
    for kind in ("primary","secondary"):
        dest = ROOT/f"data/tilesets/{kind}/surya_tryout"
        dest.mkdir(parents=True,exist_ok=True)
        sheet = Image.new("P",(128,256),0)
        sheet.putpalette(im.getpalette())
        if kind=="primary":
            for i,raw in enumerate(tiles):
                sheet.paste(Image.frombytes("P",(8,8),raw),((i%16)*8,(i//16)*8))
        sheet.save(dest/"tiles.png")
        mt,at = (metas,attrs) if kind=="primary" else ([(0,)*8],[0])
        (dest/"metatiles.bin").write_bytes(b"".join(struct.pack("<8H",*m) for m in mt))
        (dest/"metatile_attributes.bin").write_bytes(struct.pack(f"<{len(at)}H",*at))
        if kind=="primary":
            (dest/"00.pal").write_text("JASC-PAL\n0100\n16\n"+"".join(f"{r} {g} {b}\n" for r,g,b in COLORS),encoding="ascii")
    layout = ROOT/"data/layouts/SuryaTryout"
    layout.mkdir(parents=True,exist_ok=True)
    (layout/"map.bin").write_bytes(struct.pack(f"<{len(grid)}H",*grid))
    (layout/"border.bin").write_bytes(struct.pack("<4H",*([0x3C00]*4)))
    info = {"width":W,"height":H,"origin":[3,3],"board":BOARD,"player_start":[8,10],
            "time_limit_seconds":120,"rounds":ROUNDS,
            "ordered_solution":solution(ROUNDS[0]["ball"],[r["goal"] for r in ROUNDS])}
    (layout/"puzzles.json").write_text(json.dumps(info,indent=2))
    header = "#ifndef GUARD_SURYA_TRYOUT_GENERATED_H\n#define GUARD_SURYA_TRYOUT_GENERATED_H\n"
    header += "static const struct { s16 ballX, ballY, goalX, goalY; } sTryoutRounds[] = {\n"
    header += "".join("    {"+", ".join(map(str,r["ball"]+r["goal"]))+"},\n" for r in ROUNDS)
    header += "};\n#endif\n"
    (ROOT/"include/surya_tryout_generated.h").write_text(header,encoding="ascii")
    # Crisp, transparent 16x16 ball; no Strength or badge required.
    ball = Image.new("P",(16,16),0)
    ball.putpalette(im.getpalette())
    b = ImageDraw.Draw(ball)
    b.ellipse((2,3,13,14),fill=14,outline=1)
    b.ellipse((3,3,12,12),fill=15)
    b.polygon(((7,5),(10,7),(9,10),(6,10),(5,7)),fill=1)
    for x,y in ((3,5),(11,5),(3,11),(11,11),(7,13)):
        b.rectangle((x,y,x+1,y+1),fill=1)
    ball.save(ROOT/"graphics/object_events/pics/misc/surya_soccer_ball.png",transparency=0)
    im.convert("RGB").save(Path.home()/"AppData/Local/Temp/opencode/tryout-internal-check.png")
    print(f"Tryout: {len(tiles)} tiles, {len(metas)} metatiles. Ordered two-minute trial solved.")


if __name__=="__main__":
    main()
