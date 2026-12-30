"""Café-matched study artwork. Rendering never changes the puzzle footprint."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

PREFIX = "Gemini_Generated_Image_9cdbdf51c888aebd"
W,H = 33,17
WOOD = (139,82,41)
DARK = (65,49,32)
TRIM = (205,156,98)
RED = (180,65,57)
BLUE = (65,123,172)
GOLD = (205,164,65)


def render(source):
    sheets = {}
    def asset(n,box,size):
        if n not in sheets:
            suffix = f" ({n})" if n else ""
            sheets[n] = Image.open(source/f"{PREFIX}{suffix}.png").convert("RGBA")
        image = sheets[n].crop(box)
        bounds = image.getchannel("A").point(lambda a:255 if a>=128 else 0).getbbox()
        assert bounds
        image = image.crop(bounds).resize(size,Image.Resampling.NEAREST)
        # Keep supplied pixels crisp, not partially transparent pink fringes.
        image.putalpha(image.getchannel("A").point(lambda a:255 if a>=128 else 0))
        return image

    floor = asset(0,(128,384,896,1152),(32,32))
    book = asset(1,(128,144,512,1024),(32,40))
    plant = asset(1,(1152,608,1408,1008),(16,24))
    cabinet = asset(6,(1248,480,1840,1024),(32,24))
    picture = asset(6,(240,1168,1168,1600),(32,16))
    im = Image.new("RGBA",(W*16,H*16),(0,0,0,255))
    for y in range(32,240,32):
        for x in range(16,512,32):
            im.alpha_composite(floor,(x,y))
    bare = im.copy()
    blocked = [[True]*W for _ in range(H)]
    for y in range(2,15):
        for x in range(1,32):
            blocked[y][x] = False
    d = ImageDraw.Draw(im)
    # Continuous plaster / timber frame, matching the café rather than a grid
    # of miniature book icons. The bottom and sides have an opaque black void.
    d.rectangle((8,8,519,31),fill=DARK)
    d.rectangle((16,10,511,23),fill=(238,213,156))
    d.line((17,11,510,11),fill=(255,238,189))
    d.rectangle((16,24,511,31),fill=WOOD)
    d.line((16,24,511,24),fill=TRIM,width=2)
    for x in (0,512):
        d.rectangle((x,24,x+15,255),fill=DARK)
        d.line((x+12 if x==0 else x+2,26,x+12 if x==0 else x+2,253),fill=TRIM,width=2)
    d.rectangle((8,240,519,255),fill=WOOD)
    d.line((12,240,515,240),fill=TRIM,width=2)
    d.line((12,254,515,254),fill=DARK,width=2)
    frame_sample = im.crop((0,0,128,32))
    for x in (8,23):
        for y in range(1,16):
            blocked[y][x] = True
        px = x*16
        d.rectangle((px,16,px+15,255),fill=WOOD)
        d.rectangle((px+3,18,px+12,253),fill=(106,65,32))
        d.line((px+2,18,px+2,253),fill=TRIM)
        d.line((px+13,18,px+13,253),fill=DARK,width=2)
        # Sparse joins, not repeating noisy bookshelf tiles.
        for y in (48,112,176,240):
            d.line((px+3,y,px+12,y),fill=DARK)
    for x in range(24,32):
        blocked[4][x] = True
    d.rectangle((384,64,511,79),fill=WOOD)
    d.line((384,65,511,65),fill=TRIM,width=2)
    d.line((384,78,511,78),fill=DARK,width=2)

    # Real supplied furniture, with bases restricted to the original collision
    # cells. Large back-wall bookcases replace the old rainbow postage stamps.
    for x in (1,3):
        im.alpha_composite(book,(x*16,8))
        blocked[2][x] = blocked[2][x+1] = True
    blocked[2][5] = True
    d.rectangle((80,32,95,47),fill=WOOD,outline=DARK)
    d.rectangle((82,34,93,43),fill=(189,139,82),outline=TRIM)
    d.point((90,39),fill=DARK)
    im.alpha_composite(cabinet,(48,72))
    blocked[5][3] = blocked[5][4] = True
    # Crate-route obstacles are unmistakable solid cabinets, not floor symbols.
    for x,y in ((25,10),(26,9)):
        blocked[y][x] = True
        px,py = x*16,y*16
        d.rectangle((px,py,px+15,py+15),fill=DARK)
        d.rectangle((px+1,py+1,px+14,py+11),fill=WOOD,outline=TRIM)
        d.rectangle((px+3,py+3,px+12,py+8),fill=(172,115,65),outline=(106,65,32))
        d.line((px+1,py+12,px+14,py+12),fill=(90,57,32),width=2)
        d.point((px+11,py+6),fill=(238,205,139))
    tall_book = book.resize((16,48),Image.Resampling.NEAREST)
    im.alpha_composite(tall_book,(448,144))
    for y in (9,10,11):
        blocked[y][28] = True
    # Wall-only decoration never intrudes into a walkable crate lane.
    im.alpha_composite(picture,(176,8))
    im.alpha_composite(plant,(336,8))

    # Stone-lined service trench. Blue end-piers clearly identify the bridge.
    for x in range(9,23):
        blocked[8][x] = True
    d.rectangle((144,128,367,143),fill=(24,32,41))
    d.line((144,128,367,128),fill=(139,139,131),width=2)
    d.line((144,142,367,142),fill=(90,98,98),width=2)
    for px in range(146,367,16):
        d.line((px,130,px,133),fill=(57,65,65))
        d.line((px+8,139,px+8,141),fill=(49,57,65))
    for px in (224,320):
        d.rectangle((px,128,px+15,130),fill=BLUE,outline=(139,189,205))
        d.rectangle((px,141,px+15,143),fill=BLUE,outline=(139,189,205))
    trench_sample = im.crop((144,128,368,144))

    controls = {"neutral":[],"red":[],"blue":[],"gold":[]}
    def paste(image,xy,role="neutral"):
        im.alpha_composite(image,xy)
        controls[role].append(image)

    def plate(color,universal=False):
        p = Image.new("RGBA",(16,16))
        pd = ImageDraw.Draw(p)
        if universal:
            # Matching, fully opaque mounts keep all three role-free plates
            # identical after native palette selection over different planks.
            pd.rectangle((0,0,15,15),fill=(106,98,82))
        pd.rounded_rectangle((1,3,14,14),radius=2,fill=(65,57,49))
        pd.rounded_rectangle((1,1,14,12),radius=2,fill=(172,156,123),outline=(82,74,57))
        pd.line((3,2,12,2),fill=(246,230,189))
        pd.ellipse((3,3,12,10),fill=color,outline=(57,49,41))
        if universal:
            pd.line((5,4,9,4),fill=(246,222,156))
        else:
            # Boot silhouette: explicitly an actor plate, not a generic dot.
            pd.line((6,5,6,8,9,8),fill=(255,238,205),width=2)
        return p
    for x,y,color,universal in ((4,11,RED,False),(6,9,RED,False),
                              (11,11,BLUE,False),(26,6,GOLD,True),
                              (30,9,GOLD,True),(26,13,GOLD,True)):
        paste(plate(color,universal),(x*16,y*16),{RED:"red",BLUE:"blue",GOLD:"gold"}[color])

    def gate(color):
        g = Image.new("RGBA",(16,16),DARK)
        gd = ImageDraw.Draw(g)
        gd.rectangle((2,1,13,14),fill=(106,65,32),outline=TRIM)
        for x in (4,8,12):
            gd.line((x,2,x,13),fill=(172,115,65))
        gd.rectangle((3,4,12,6),fill=color,outline=(49,49,41))
        gd.rectangle((3,10,12,12),fill=color,outline=(49,49,41))
        gd.point((4,5),fill=(246,230,189))
        gd.point((11,11),fill=(246,230,189))
        return g
    for x,y,color in ((8,9,RED),(20,8,BLUE),(23,5,BLUE),(28,4,GOLD)):
        paste(gate(color),(x*16,y*16),{RED:"red",BLUE:"blue",GOLD:"gold"}[color])

    def pedestal(kind):
        p = Image.new("RGBA",(16,16))
        pd = ImageDraw.Draw(p)
        pd.rounded_rectangle((2,3,13,15),radius=2,fill=DARK)
        pd.rectangle((3,2,12,12),fill=WOOD,outline=TRIM)
        if kind=="reset":
            pd.ellipse((4,3,11,10),fill=RED,outline=(82,41,32))
            pd.line((9,5,6,5,5,6,5,8,7,9,9,8),fill=(255,238,205))
            pd.line((8,4,9,5,8,6),fill=(255,238,205))
        elif kind=="lever":
            pd.ellipse((5,8,10,12),fill=(205,180,115),outline=DARK)
            pd.line((7,9,9,4),fill=(230,222,189),width=2)
            pd.rounded_rectangle((6,2,12,5),radius=1,fill=BLUE,outline=(32,65,98))
        else:
            pd.rectangle((3,3,7,9),fill=(246,230,189))
            pd.rectangle((8,3,12,9),fill=(222,197,148))
            pd.line((7,3,7,10),fill=DARK)
            for y in (5,7):
                pd.line((4,y,6,y),fill=(139,106,65))
                pd.line((9,y,11,y),fill=(139,106,65))
        return p
    for x,y,kind in ((3,3,"book"),(2,14,"reset"),(9,14,"reset"),
                      (30,14,"reset"),(20,3,"lever")):
        blocked[y][x] = True
        paste(pedestal(kind),(x*16,y*16),{"reset":"red","lever":"blue","book":"neutral"}[kind])
    # Dedicated white/red calendar on a little desk, not another switch icon.
    blocked[2][28] = True
    calendar = Image.new("RGBA",(16,16),DARK)
    cd = ImageDraw.Draw(calendar)
    cd.rectangle((1,1,14,12),fill=WOOD,outline=TRIM)
    cd.rectangle((4,0,12,10),fill=(255,246,213),outline=(139,106,65))
    cd.rectangle((4,1,12,3),fill=RED)
    for x in (6,9,11):
        for y in (5,8):
            cd.point((x,y),fill=(90,82,65))
    cd.rectangle((2,13,3,15),fill=(106,65,32))
    cd.rectangle((12,13,13,15),fill=(106,65,32))
    paste(calendar,(448,32))

    # A clearly recessed exit, with no yellow mat.
    blocked[15][4] = False
    d.rectangle((63,240,80,255),fill=DARK)
    d.rectangle((66,242,77,271),fill=(16,16,16))
    d.line((64,240,79,240),fill=TRIM)
    # Small room plaques above the playable floor.
    font = ImageFont.load_default(size=8)
    for label,xy in (("PARTNERS",(82,12)),("BRIDGE",(232,12)),("ARCHIVE",(450,12))):
        box = d.textbbox(xy,label,font=font)
        d.rectangle((box[0]-2,box[1]-2,box[2]+2,box[3]+2),fill=DARK,outline=TRIM)
        d.text(xy,label,font=font,fill=(246,222,172))

    bridge = Image.new("RGBA",(16,16),(57,49,41))
    bd = ImageDraw.Draw(bridge)
    for y in (0,4,8,12):
        bd.rectangle((1,y,14,y+3),fill=(172,123,74),outline=(106,74,41))
        bd.line((2,y+1,13,y+1),fill=(213,172,106))
    bd.line((0,0,0,15),fill=BLUE)
    bd.line((15,0,15,15),fill=BLUE)
    groups = [[floor],[frame_sample],[book,cabinet,tall_book],
              controls["red"],controls["blue"],controls["gold"],
              [plant,picture],[trench_sample,bridge],controls["neutral"]]
    return im,blocked,bare,bridge,groups
