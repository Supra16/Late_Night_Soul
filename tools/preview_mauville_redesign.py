#!/usr/bin/env python3
"""Draft Mauville storefronts using the supplied sheets and original map."""
from pathlib import Path
from PIL import Image, ImageDraw

HOME = Path.home() / "Desktop" / "Pokemon Late Night Soul"
SHEETS = HOME / "mauville-redesign"
PREFIX = "Gemini_Generated_Image_12du7812du7812du"


def part(number, box, size):
    suffix = f" ({number})" if number else ""
    image = Image.open(SHEETS / f"{PREFIX}{suffix}.png").convert("RGBA")
    image = image.crop(box)
    alpha = image.getchannel("A").point(lambda a: 255 if a >= 128 else 0)
    bounds = alpha.getbbox()
    if not bounds:
        raise ValueError(f"Empty sprite crop: {number}, {box}")
    return image.crop(bounds).resize(size, Image.Resampling.NEAREST)


def main():
    canvas = Image.open(HOME / "Mauville-City-Emerald.png").convert("RGBA")
    if canvas.size != (640, 320):
        raise ValueError(f"Unexpected map size: {canvas.size}")
    draw = ImageDraw.Draw(canvas)
    # Rebuild the paved areas as repeatable, flat surfaces rather than
    # rasterizing the JPEG reference's antialiasing and compression noise.
    asphalt = (78, 88, 94)
    sidewalk = (185, 188, 173)
    draw.rectangle((0, 102, 639, 142), fill=asphalt)
    draw.rectangle((225, 0, 287, 319), fill=asphalt)
    draw.rectangle((0, 95, 224, 107), fill=sidewalk)
    draw.rectangle((288, 95, 639, 107), fill=sidewalk)
    draw.rectangle((224, 147, 535, 161), fill=sidewalk)
    draw.rectangle((100, 232, 535, 248), fill=sidewalk)
    draw.rectangle((100, 249, 535, 287), fill=asphalt)
    # Upper-right bicycle parking and the central row of angled parking.
    draw.rectangle((402, 28, 535, 94), fill=sidewalk)
    draw.rectangle((408, 34, 527, 94), fill=asphalt)
    for y in (44, 60, 76, 92):
        draw.rectangle((411, y, 443, y + 1), fill=(225, 227, 218))
        draw.rectangle((495, y, 525, y + 1), fill=(225, 227, 218))
    draw.rectangle((224, 143, 527, 167), fill=asphalt)
    for x in range(240, 528, 32):
        draw.rectangle((x, 144, x + 1, 165), fill=(225, 227, 218))
    # Break the center row for the reference's north-south intersection.
    draw.rectangle((432, 143, 479, 231), fill=asphalt)
    for x in range(0, 640, 32):
        draw.rectangle((x + 2, 120, x + 14, 122), fill=(231, 230, 214))
    for x in range(128, 535, 32):
        draw.rectangle((x, 263, x + 1, 285), fill=(231, 230, 214))

    # Upper-left parking entrance and gate, replacing the gym façade while
    # keeping the original gym doorway at (8, 5) as the destination.
    draw.rectangle((64, 0, 164, 96), fill=asphalt)
    gate = part(0, (100, 100, 1900, 1150), (104, 72))
    canvas.alpha_composite(gate, (64, 3))
    for x in (18, 51, 84, 117, 150, 183, 216, 249, 282, 315, 348, 381, 414, 447, 480, 513):
        if x < 100 or x > 535:
            continue
        draw.rectangle((x, 263, x + 1, 285), fill=(231, 230, 214))
    # Parked cars are cut once from the supplied sprites and reused.
    red_car = part(7, (610, 65, 890, 450), (16, 24))
    white_car = part(7, (610, 570, 890, 950), (16, 24))
    brown_car = part(7, (610, 1570, 890, 1940), (16, 24))
    for car, xy in ((red_car, (142, 264)), (white_car, (174, 264)),
                    (red_car, (365, 264)), (brown_car, (478, 264)),
                    (red_car, (242, 143)), (white_car, (386, 143)),
                    (red_car, (514, 143)), (white_car, (550, 143))):
        canvas.alpha_composite(car, xy)

    # Reference sheets contain independently cut storefront pieces; the
    # coordinates below refer to their original 2048x2048 sheets.
    roof = part(1, (470, 500, 1630, 890), (112, 32))
    side_l = part(1, (100, 500, 440, 900), (16, 32))
    side_r = part(1, (1630, 500, 2010, 900), (16, 32))
    window_l = part(1, (95, 1470, 650, 1920), (32, 32))
    window_r = part(1, (835, 1470, 1390, 1920), (32, 32))
    door = part(1, (560, 960, 1000, 1450), (24, 32))
    sign = part(1, (1040, 1080, 1600, 1300), (40, 12))
    draw.rectangle((80, 160, 191, 231), fill=(110, 80, 78))
    canvas.alpha_composite(roof, (80, 160))
    canvas.alpha_composite(side_l, (80, 160))
    canvas.alpha_composite(side_r, (176, 160))
    canvas.alpha_composite(window_l, (80, 192))
    canvas.alpha_composite(window_r, (160, 192))
    canvas.alpha_composite(door, (120, 200))
    canvas.alpha_composite(sign, (112, 184))

    shop_roof = part(3, (400, 40, 1530, 580), (80, 32))
    shop_window_l = part(3, (300, 820, 720, 1190), (24, 24))
    shop_door = part(3, (730, 820, 1050, 1190), (16, 24))
    shop_window_r = part(3, (1050, 820, 1450, 1190), (24, 24))
    shop_sign = part(3, (400, 600, 1530, 780), (80, 10))
    draw.rectangle((544, 32, 623, 95), fill=(137, 79, 58))
    canvas.alpha_composite(shop_roof, (544, 32))
    canvas.alpha_composite(shop_sign, (544, 63))
    canvas.alpha_composite(shop_window_l, (544, 72))
    canvas.alpha_composite(shop_door, (560, 72))
    canvas.alpha_composite(shop_window_r, (592, 72))

    # Thomas Sweet occupies the original house immediately west of the mart.
    # Its doorway remains centered on the original house's entrance.
    draw.rectangle((288, 168, 351, 231), fill=(215, 204, 182))
    sweet_roof = part(2, (235, 100, 1280, 390), (64, 16))
    sweet_sign = part(2, (480, 485, 1030, 690), (38, 10))
    sweet_window = part(2, (235, 1480, 770, 1850), (32, 24))
    sweet_door = part(2, (1490, 1480, 1770, 1860), (16, 24))
    sweet_pillar = part(2, (1100, 730, 1260, 1390), (8, 32))
    canvas.alpha_composite(sweet_roof, (288, 168))
    canvas.alpha_composite(sweet_sign, (301, 184))
    canvas.alpha_composite(sweet_door, (296, 208))
    canvas.alpha_composite(sweet_window, (312, 208))
    canvas.alpha_composite(sweet_pillar, (288, 200))
    canvas.alpha_composite(sweet_pillar, (344, 200))

    # Reuse the existing Pokémon Center's recognizable red roof for the mart.
    source = Image.open(HOME / "Mauville-City-Emerald.png").convert("RGBA")
    center_roof = source.crop((336, 32, 400, 62))
    canvas.alpha_composite(center_roof, (352, 176))
    # Crosswalks and curb blocks are drawn on the tile grid.
    draw = ImageDraw.Draw(canvas)
    for x in range(226, 286, 7):
        draw.rectangle((x, 99, x + 3, 106), fill=(238, 238, 225))
    for x in range(448, 480, 6):
        draw.rectangle((x, 232, x + 3, 241), fill=(238, 238, 225))
    for x in range(0, 224, 16):
        draw.line((x, 96, x, 105), fill=(150, 155, 145))
    for x in range(288, 640, 16):
        draw.line((x, 96, x, 105), fill=(150, 155, 145))
    for x in range(112, 536, 16):
        draw.line((x, 233, x, 247), fill=(150, 155, 145))

    # Landscaped islands and trees from the supplied sheet.
    tree = part(5, (790, 1280, 1220, 1770), (24, 32))
    shrub = part(5, (250, 1490, 525, 1790), (12, 12))
    for x, y in ((417, 151), (473, 151)):
        draw.rounded_rectangle((x, y + 4, x + 16, 228), radius=7,
                               fill=(126, 166, 107), outline=(190, 193, 178), width=2)
        canvas.alpha_composite(tree, (x - 4, y))
        canvas.alpha_composite(tree, (x - 4, y + 31))
        canvas.alpha_composite(shrub, (x + 2, y + 62))
    for x, y in ((55, 69), (150, 69), (230, 206), (272, 206)):
        canvas.alpha_composite(shrub, (x, y))

    output = HOME / "mauville-assembled-draft.png"
    canvas.convert("RGB").save(output)
    print(output)


if __name__ == "__main__":
    main()
