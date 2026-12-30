"""Assemble the city in reference coordinates, then render at Emerald scale."""
from functools import lru_cache
from pathlib import Path
from PIL import Image, ImageDraw

ART = Path.home() / "Desktop/Pokemon Late Night Soul"
SOURCE = ART / "mauville-redesign"
PREFIX = "Gemini_Generated_Image_12du7812du7812du"
reference = Image.open(ART / "mauvill-update.jpeg").convert("RGB").resize((2000, 1125))
canvas = Image.new("RGB", (640, 320))
draw = ImageDraw.Draw(canvas)


def point(x, y):
    # Preserve Emerald's entrance rows at y=5, 13 and 14.
    return round(x * .32), round(y * .32 if y <= 800 else 256 + (y - 800) * 64 / 325)


def box(rect):
    x, y, right, bottom = rect
    return (*point(x, y), *point(right, bottom))


def place(image, rect):
    x, y, right, bottom = box(rect)
    image = image.resize((right-x, bottom-y), Image.Resampling.LANCZOS)
    canvas.paste(image, (x, y), image if image.mode == "RGBA" else None)


def detail(rect):
    place(reference.crop(rect), rect)


def repeat(sample, rect, size):
    tile = reference.crop(sample).resize(size, Image.Resampling.LANCZOS)
    x, y, right, bottom = box(rect)
    for j in range(y, bottom, size[1]):
        for i in range(x, right, size[0]):
            canvas.paste(tile.crop((0, 0, min(size[0], right-i), min(size[1], bottom-j))), (i,j))


@lru_cache(None)
def sheet(n):
    suffix = f" ({n})" if n else ""
    return Image.open(SOURCE / f"{PREFIX}{suffix}.png").convert("RGBA")


def sprite(n, crop, rect):
    image = sheet(n).crop(crop)
    bounds = image.getchannel("A").point(lambda a: 255 if a > 127 else 0).getbbox()
    place(image.crop(bounds), rect)


def surface(rect, color):
    x, y, right, bottom = box(rect)
    draw.rectangle((x,y,right-1,bottom-1), fill=color)


def main():
    repeat((12, 30, 62, 80), (0,0,2000,1125), (16,16))
    # Street and pavement footprints are independent of the vanilla map.
    road = (96,108,117)
    pavement = (198,198,179)
    for rect in [(0,350,2000,523),(700,0,950,1125),(240,502,1700,855),
                 (330,785,1660,962),(1290,145,1655,375),(730,480,1980,608)]:
        repeat((2,355,51,401),rect,(16,16))
    for rect in [(0,402,2000,505),(750,0,900,1125),(345,804,1650,949),
                 (1400,330,1500,806),(1304,154,1640,348),(735,502,1950,592),
                 (298,0,503,404)]:
        surface(rect,road)
    for x in range(10,2000,50):
        if not 735 < x < 905:
            surface((x,452,x+27,457),(236,236,225))
    for x in (395,404):
        surface((x,0,x+4,224),(248,197,70))
    for x in (398,449,501,550,600,650,1000,1050,1100,1150,1251,1450,1500,1600):
        surface((x,872,x+4,940),pavement)
    for x in range(750,1950,50):
        surface((x,510,x+3,585),pavement)
    for y in (204,253,303):
        for x in (1305,1550):
            surface((x,y,x+88,y+4),pavement)
    # Reuse distinct reference details that aren't supplied as separate objects.
    for rect in [(0,196,200,254),(505,192,636,253),(12,0,248,192),
                 (510,98,596,162),(995,0,1048,248),(1250,100,1700,154),
                 (1250,145,1301,300),(1645,144,1700,300),
                 (1050,96,1250,306),(1100,578,1300,754),
                 (1550,555,2000,803),(0,703,249,758),(700,607,900,756),
                 (646,381,702,525),(748,351,901,402),(1397,756,1502,804),
                 (1250,302,1292,350),(949,351,1000,403),(1649,299,1701,355),
                 (548,752,602,804),(940,755,1008,953),(634,757,705,951),
                 (30,156,112,350),(626,81,712,298),(30,419,112,602),
                 (1288,417,1362,603),(1800,905,2000,1125)]:
        detail(rect)
    for rect in [(1098,0,2000,100),(1950,95,2000,350),(0,758,96,1125),
                 (94,802,250,1125),(248,954,550,1125),(1000,957,1801,1125),
                 (1750,805,1800,956)]:
        repeat((1175,0,1275,98),rect,(32,32))
    for x in (205,607,955,1555):
        detail((x,418,x+52,492))
    for y in (156,210,307):
        place(reference.crop((1315,155,1390,202)),(1315,y,1390,y+47))
        place(reference.crop((1598,156,1631,196)),(1598,y,1631,y+40))
    sprite(0,(0,0,2048,1200),(240,104,560,309))
    sprite(0,(465,1235,920,1960),(307,294,380,362))
    sprite(0,(1110,1235,1580,1960),(422,294,497,362))
    for x in (151,550):
        sprite(5,(250,1490,540,1820),(x,253,x+51,308))
    for x in (1348,1500):
        sprite(5,(1380,220,1900,1840),(x,457,x+54,754))
    # Kalshi's four facade modules meet around the existing Game Corner door.
    surface((250,509,597,703),(120,75,72))
    sprite(1,(480,480,1570,900),(255,508,594,608))
    sprite(1,(70,480,450,950),(250,506,292,621))
    sprite(1,(1610,480,2010,950),(551,506,598,621))
    sprite(1,(80,1460,680,1950),(252,604,382,704))
    sprite(1,(830,1460,1450,1950),(466,604,598,704))
    sprite(1,(525,950,1050,1470),(375,606,473,722))
    sprite(1,(1040,1070,1650,1320),(363,567,488,612))
    surface((900,554,1100,751),(213,196,163))
    sprite(2,(200,50,1330,425),(900,554,1100,643))
    sprite(2,(450,460,1070,720),(944,642,1062,679))
    sprite(2,(1460,1470,1830,1920),(941,684,980,750))
    sprite(2,(190,1470,820,1920),(982,684,1080,750))
    sprite(2,(215,735,505,1440),(901,646,946,751))
    sprite(2,(1110,735,1300,1440),(1081,646,1100,751))
    surface((1702,101,1948,325),(139,85,64))
    sprite(3,(425,25,1580,600),(1701,101,1949,207))
    sprite(3,(410,600,1590,811),(1702,208,1948,238))
    for crop, rect in [((390,806,855,1190),(1709,239,1752,300)),
                       ((865,806,1180,1190),(1752,240,1796,301)),
                       ((390,806,855,1190),(1802,239,1860,301)),
                       ((1190,806,1690,1190),(1863,239,1936,300)),
                       ((330,1720,1780,2048),(1810,296,1940,350))]:
        sprite(3,crop,rect)
    for x,y,row in [(756,510,0),(1058,510,2),(1203,510,1),(1653,510,0),
                     (1752,510,1),(1856,510,3),(455,873,0),(555,873,1),
                     (1201,873,0),(1553,873,3)]:
        sprite(7,(1100,512*row,1450,512*(row+1)),(x,y,x+40,y+62))
    canvas.save(ART / "mauville-assembled-draft.png")


if __name__ == "__main__":
    main()
