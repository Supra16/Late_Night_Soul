#!/usr/bin/env python3
"""Create a local visual draft from the supplied parking-lot sprite sheets."""
from pathlib import Path
import os
from PIL import Image, ImageDraw

HOME = Path.home() / "Desktop/Pokemon Late Night Soul"
SOURCE = HOME / "parking-lot-sprites"
OBJECTS = "Gemini_Generated_Image_hvud6khvud6khvud"
BUILDING = "Gemini_Generated_Image_2q9iel2q9iel2q9i.png"
SIGNS = "Gemini_Generated_Image_j1ix4sj1ix4sj1ix.png"
OUTPUT = HOME / "parking-redesign-draft.png"


def part(filename, box, size):
    image = Image.open(SOURCE / filename).convert("RGBA").crop(box)
    bounds = image.getchannel("A").point(lambda a: 255 if a > 128 else 0).getbbox()
    if not bounds:
        raise ValueError(f"Empty sprite crop: {filename} {box}")
    return image.crop(bounds).resize(size, Image.Resampling.NEAREST)


def sheet(number):
    return f"{OBJECTS}{f' ({number})' if number else ''}.png"


def main():
    # Draft canvas is larger than one game screen; the game camera will scroll.
    w, h = 576, 608
    # A consistent asphalt color prevents gray rectangular halos around markings.
    out = Image.new("RGBA", (w, h), (89, 96, 104, 255))

    # Extract separate building modules rather than resizing the complete reference.
    cinema_roof = part(BUILDING, (390, 190, 1200, 1110), (320, 88))
    shop_roof = part(BUILDING, (1190, 290, 1620, 1010), (256, 80))
    trim = part(BUILDING, (90, 1320, 320, 1950), (8, 64))
    door = part(BUILDING, (390, 1310, 840, 1860), (32, 42))
    narrow_window = part(BUILDING, (1210, 1310, 1450, 1860), (16, 42))
    window = part(BUILDING, (1510, 1310, 1960, 1860), (32, 42))
    out.alpha_composite(cinema_roof, (0, 0))
    out.alpha_composite(shop_roof, (320, 8))
    draw = ImageDraw.Draw(out)
    draw.rectangle((0, 88, w, 103), fill=(66, 58, 53, 255))
    for x in range(0, w, 32):
        out.alpha_composite(window, (x, 104))
    # One entrance per building.
    for x in (112, 352, 496):
        out.alpha_composite(door, (x, 104))
    for x in (8, 216, 328, 472, 568):
        out.alpha_composite(trim, (x, 96))
    cinema_sign = part(SIGNS, (90, 90, 1660, 340), (112, 16))
    pizza_sign = part(SIGNS, (90, 420, 1140, 640), (64, 16))
    kumon_sign = part(SIGNS, (90, 730, 740, 940), (48, 16))
    out.alpha_composite(cinema_sign, (72, 86))
    out.alpha_composite(pizza_sign, (344, 86))
    out.alpha_composite(kumon_sign, (488, 86))

    # Sidewalk remains a contiguous, walkable band in front of the doors.
    sidewalk = part(sheet(0), (80, 1000, 1970, 1460), (144, 32))
    for x in range(0, w, 144):
        out.alpha_composite(sidewalk, (x, 144))
    poster = part(sheet(1), (370, 510, 660, 915), (12, 18))
    box = part(sheet(1), (1260, 1200, 1510, 1560), (12, 18))
    for x in (20, 232, 272):
        out.alpha_composite(poster, (x, 114))
    out.alpha_composite(box, (368, 144))

    # Draw the markings directly onto the road without a separate background.
    island_top = part(sheet(4), (620, 100, 1040, 535), (24, 24))
    island_mid = part(sheet(4), (620, 620, 1040, 1430), (24, 32))
    island_bottom = part(sheet(4), (620, 1510, 1040, 1940), (24, 24))
    tree = part(sheet(4), (1250, 400, 1810, 1175), (36, 50))
    bush = part(sheet(4), (1380, 1290, 1690, 1560), (12, 12))
    for y in (200, 232, 264, 296, 328, 392, 424, 456, 488):
        for x in (0, 136, 368, 488):
            draw.rectangle((x, y, x + 63, y + 1), fill=(238, 238, 226, 255))
    for y in range(204, 516, 40):
        draw.rectangle((287, y, 289, y + 13), fill=(238, 238, 226, 255))
    draw.polygon([(306, 254), (300, 262), (304, 262), (304, 273),
                  (308, 273), (308, 262), (312, 262)], fill=(238, 238, 226, 255))
    draw.polygon([(258, 473), (252, 465), (256, 465), (256, 454),
                  (260, 454), (260, 465), (264, 465)], fill=(238, 238, 226, 255))
    # Poles are the previously supplied lightpole asset.
    lamp_image = Image.open(HOME / "lightpole.png").convert("RGBA")
    lamp_image = lamp_image.crop((640, 175, 1355, 1800)).resize((24, 56), Image.Resampling.NEAREST)
    # The reference image is opaque; restrict it to the pole silhouette.
    mask = Image.new("L", lamp_image.size)
    m = ImageDraw.Draw(mask)
    m.rectangle((1, 2, 22, 8), fill=255)
    m.rectangle((10, 5, 13, 49), fill=255)
    m.rectangle((8, 47, 16, 55), fill=255)
    lamp_image.putalpha(mask)
    for x in (8, 520):
        for y in (208, 392):
            out.alpha_composite(lamp_image, (x, y))

    car_red = part(sheet(6), (90, 340, 940, 960), (48, 26))
    car_white = part(sheet(6), (90, 1110, 940, 1750), (48, 26))
    car_teal = part(sheet(7), (190, 350, 850, 860), (48, 26))
    car_brown = part(sheet(7), (180, 1180, 870, 1690), (48, 26))
    if not os.environ.get("PARKING_GAME_BACKGROUND"):
        for car, xy in ((car_red, (152, 235)), (car_white, (152, 267)),
                        (car_teal, (368, 203)), (car_red, (368, 235)),
                        (car_teal, (152, 395)), (car_white, (368, 427))):
            out.alpha_composite(car, xy)
        out.alpha_composite(car_brown, (112, 360))
        moving_car = part(sheet(8), (480, 60, 900, 650), (24, 40))
        out.alpha_composite(moving_car, (304, 314))
    # The landscaped islands and canopies sit in front of markings and cars.
    for x in (208, 344):
        for y in (218, 392):
            out.alpha_composite(island_top, (x, y))
            out.alpha_composite(island_mid, (x, y + 24))
            out.alpha_composite(island_bottom, (x, y + 56))
            out.alpha_composite(tree, (x - 6, y + 10))
            out.alpha_composite(bush, (x + 6, y + 60))

    # Entrance landscaping and fencing frame the central entrance road.
    grass = part(sheet(5), (235, 235, 530, 530), (16, 16))
    for y in range(552, 608, 16):
        for x in list(range(0, 224, 16)) + list(range(352, 576, 16)):
            out.alpha_composite(grass, (x, y))
    fence = part(sheet(5), (235, 1330, 530, 1780), (32, 24))
    pillar = part(sheet(5), (740, 1200, 1050, 1810), (16, 32))
    for x in (0, 32, 64, 96, 128, 160, 176, 368, 400, 432, 464, 496, 528, 544):
        out.alpha_composite(fence, (x, 528))
    for x in (208, 352):
        out.alpha_composite(pillar, (x, 520))
    if os.environ.get("PARKING_GAME_BACKGROUND"):
        background = Path.home() / "AppData/Local/Temp/opencode/parking-redesign-background.png"
        out.convert("RGB").save(background)
        print(background)
    else:
        out.convert("RGB").resize((1152, 1216), Image.Resampling.NEAREST).save(OUTPUT)
        print(OUTPUT)


if __name__ == "__main__":
    main()
