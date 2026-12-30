#!/usr/bin/env python3
"""Build crisp native-size chibi sprites and full-body tech trainer portraits.

Default input: organized perform.png conversions on the author's desktop.
The original references and earlier mockups are preserved.
"""
from pathlib import Path
import argparse
import numpy as np
from PIL import Image, ImageDraw

ROOT=Path(__file__).resolve().parents[2]
DEFAULT=Path.home()/"Desktop/Pokemon Late Night Soul/Assets/Trainers/New Gym/Tech Trainers"


def palette(female):
    colors=[(255,0,255),(24,24,32),(49,41,41),(74,65,57),(106,98,82),
            (156,98,65),(205,156,106),(238,197,148),
            (107,123,123),(65,82,90),(41,49,65),(74,90,115),
            (49,65,74),(90,115,131),(238,238,230),(156,172,180)]
    if female:
        colors[8]=(98,115,65)
        colors[9]=(57,74,49)
        colors[4]=(156,131,74)
    return [tuple((v//8)*255//31 for v in rgb) for rgb in colors]


def frame(female,direction,step):
    # Match Wally's native footprint: large head, tiny torso and stubby limbs,
    # a blank upper margin, and feet at rows 29-30 of a 16x32 frame.
    im=Image.new("P",(16,32),0)
    colors=palette(female)
    im.putpalette([v for rgb in colors for v in rgb]+[0]*720)
    d=ImageDraw.Draw(im)
    # Feet and compact body first; no antialiased or resampled pixels.
    left_y=30-(step==1);right_y=30-(step==2)
    d.rectangle((4,27,6,left_y),fill=10)
    d.rectangle((9,27,11,right_y),fill=10)
    d.line((4,left_y,6,left_y),fill=1)
    d.line((9,right_y,11,right_y),fill=1)
    d.rectangle((4,23,11,27),fill=1)
    d.rectangle((5,23,10,26),fill=8)
    d.line((5,27,10,27),fill=9)
    for x,phase in ((2,step==2),(12,step==1)):
        y=24+int(phase)
        d.rectangle((x,y,x+1,y+2),fill=9)
        d.line((x,y+3,x+1,y+3),fill=6)
    if direction=="left":
        d.polygon([(4,15),(11,15),(13,18),(12,22),(7,24),(3,22),(2,19)],fill=1)
        d.polygon([(4,16),(9,16),(10,19),(8,23),(4,22),(3,19)],fill=6)
        d.line((4,17,7,17),fill=7)
        d.point((2,20),fill=6)
        d.line((4,19,4,21),fill=1)
        d.point((3,19),fill=14)
        d.line((3,18,6,18),fill=2)
        d.polygon([(3,15),(4,12),(10,12),(13,15),(13,19),(10,21),(8,19),(8,16)],fill=2)
        d.line((5,13,10,13),fill=3)
        d.point((4,14),fill=4)
        d.rectangle((10,23,13,27),fill=12)
        d.rectangle((11,24,12,26),fill=13)
        if female:
            d.ellipse((8,9,12,13),fill=1)
            d.line((9,10,11,12),fill=3)
            d.line((8,10,12,8),fill=4)
            d.rectangle((8,17,11,21),fill=1)
            d.rectangle((9,18,10,20),fill=15)
        else:
            d.point((3,12),fill=2)
            d.point((7,11),fill=2)
    else:
        d.polygon([(3,15),(12,15),(14,19),(12,22),(10,24),(5,24),(2,21),(1,18)],fill=1)
        d.polygon([(3,16),(12,16),(13,19),(11,22),(9,23),(5,23),(3,21),(2,18)],fill=6)
        d.line((4,17,11,17),fill=7)
        d.line((5,23,9,23),fill=5)
        # Wide, stepped hair silhouette rather than a narrow human-shaped head.
        d.polygon([(1,17),(2,14),(4,12),(11,12),(13,14),(14,18),
                   (12,19),(10,17),(8,18),(6,16),(4,18)],fill=2)
        d.line((4,13,10,13),fill=3)
        d.line((3,14,6,14),fill=4)
        d.line((10,14,12,15),fill=3)
        if female:
            d.ellipse((5,9,10,13),fill=1)
            d.line((6,10,9,10),fill=3)
            d.line((5,11,3,9),fill=4)
            d.line((10,11,12,9),fill=4)
            d.line((2,16,3,14),fill=12)
            d.line((12,14,13,16),fill=12)
            d.rectangle((1,18,2,21),fill=15)
            d.rectangle((13,18,14,21),fill=15)
        else:
            d.point((3,12),fill=2)
            d.line((7,11,9,11),fill=2)
            d.point((13,14),fill=3)
        if direction=="front":
            # Emerald eyes: tiny dark vertical pixels, not large glossy eyes.
            d.line((5,19,5,21),fill=1)
            d.line((10,19,10,21),fill=1)
            d.point((4,19),fill=14)
            d.point((9,19),fill=14)
            # Suggest the glasses with a few pixels instead of heavy black boxes.
            d.line((3,18,6,18),fill=2)
            d.line((9,18,12,18),fill=2)
            d.line((7,19,8,19),fill=3)
            d.point((7,22),fill=5)
            d.line((4,24,4,26),fill=12)
            d.line((11,24,11,26),fill=12)
            d.point((8,25),fill=14)
        else:
            d.polygon([(3,16),(12,16),(13,20),(11,23),(4,23),(2,20)],fill=2)
            d.line((4,18,10,18),fill=3)
            d.rectangle((4,23,11,28),fill=1)
            d.rectangle((5,23,10,27),fill=12)
            d.rectangle((6,24,9,26),fill=13)
            d.line((6,27,9,27),fill=11)
            d.point((9,25),fill=14)
    return im


def battle(source,female):
    portrait=Image.open(source).convert("RGBA")
    torso=portrait.resize((44,43),Image.Resampling.NEAREST)
    body=Image.new("RGBA",(64,64))
    d=ImageDraw.Draw(body)
    outline=(24,24,32,255);dark=(41,49,65,255);mid=(74,90,115,255)
    light=(107,123,148,255)
    if female:
        d.polygon([(25,38),(42,38),(43,45),(40,59),(34,60),(33,46),(31,60),(24,60),(24,43)],
                  fill=dark,outline=outline)
        d.line((27,44,26,58),fill=mid,width=2)
        d.line((38,44,39,57),fill=mid,width=2)
        d.polygon([(24,58),(31,58),(32,62),(22,62),(22,60)],fill=outline)
        d.polygon([(35,58),(41,58),(44,61),(44,62),(35,62)],fill=outline)
        d.line((23,61,30,61),fill=(230,230,222),width=1)
        d.line((36,61,43,61),fill=(230,230,222),width=1)
        d.line((24,59,28,59),fill=light)
        d.line((37,59,40,59),fill=light)
    else:
        d.polygon([(24,38),(43,38),(43,44),(46,58),(38,60),(33,46),(30,60),(22,59),(24,45)],
                  fill=dark,outline=outline)
        d.line((27,44,25,57),fill=mid,width=2)
        d.line((38,44,42,57),fill=mid,width=2)
        d.line((29,44,28,52),fill=light)
        d.polygon([(22,57),(30,58),(30,62),(19,62),(19,60)],fill=outline)
        d.polygon([(38,58),(45,57),(49,60),(49,62),(38,62)],fill=outline)
        d.line((20,61,29,61),fill=(164,172,180))
        d.line((39,61,48,61),fill=(164,172,180))
    body.alpha_composite(torso,(10,0))
    rgba=np.asarray(body)
    visible=rgba[rgba[:,:,3]>=128,:3]
    # Keep a small set of outfit accents alongside the dominant gray colors.
    sample=Image.fromarray(visible.reshape(1,-1,3))
    colors=np.array(sample.quantize(colors=12,dither=Image.Dither.NONE).getpalette()[:36]).reshape(12,3)
    v=visible.astype(int)
    masks=[(v[:,0]-v[:,1]>40)&(v[:,0]-v[:,2]>35),
           (v[:,1]-v[:,0]>8)&(v[:,1]-v[:,2]>8),
           (v[:,2]-v[:,0]>15)&(v[:,2]-v[:,1]>8)]
    colors=np.vstack((colors,[np.rint(v[m].mean(axis=0)).astype(int) if m.any() else colors[i]
                              for i,m in enumerate(masks)]))
    colors=((colors>>3)*255//31).astype(np.uint8)
    distance=((rgba[:,:,:3].astype(int)[:,:,None,:]-colors.astype(int)[None,None,:,:])**2).sum(axis=3)
    encoded=(distance.argmin(axis=2)+1).astype(np.uint8)
    encoded[rgba[:,:,3]<128]=0
    result=Image.fromarray(encoded).convert("P")
    result.putpalette([255,0,255]+colors.reshape(-1).tolist()+[0]*720)
    return result


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("--source",type=Path,default=DEFAULT)
    args=parser.parse_args()
    sequence=[("front",0),("back",0),("left",0),
              ("front",1),("front",2),("back",1),("back",2),("left",1),("left",2)]
    for name,female in (("male",False),("female",True)):
        sheet=Image.new("P",(144,32),0)
        sheet.putpalette(frame(female,"front",0).getpalette())
        for i,(direction,step) in enumerate(sequence):
            sheet.paste(frame(female,direction,step),(i*16,0))
        path=ROOT/f"graphics/object_events/pics/people/tech_trainer_{name}.png"
        sheet.save(path)
        portrait=battle(args.source/f"{name}_battle_front_64x64.png",female)
        portrait.save(ROOT/f"graphics/trainers/front_pics/tech_trainer_{name}.png")
        assert np.asarray(sheet).max()<16 and np.asarray(portrait).max()<16
        print(name,": 9 native 16x32 frames; full-body 64x64 battle portrait")


if __name__=="__main__":
    main()
