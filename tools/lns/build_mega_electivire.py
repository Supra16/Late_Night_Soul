#!/usr/bin/env python3
"""Convert the user's Mega Electivire images to shared-palette battle art."""
from pathlib import Path
import hashlib
import json
import numpy as np
from PIL import Image, ImageFilter

ROOT=Path(__file__).resolve().parents[2]
SOURCE=Path.home()/"Desktop/Pokemon Late Night Soul"


BACK_UPPER_BODY_FRACTION=0.56
BACK_SIDE_PADDING=1
BACK_RENDER_SCALE=2
BACK_FRAME_BOTTOM=48
ALPHA_THRESHOLD=112

# Explicit color roles keep tiny teeth, spikes, claws and blades silver/white.
# An unconstrained median-cut palette spent every slot on the dominant gold.
# All channels are exact GBA 5-bit values. Index zero remains transparent.
ART_COLORS=[
    (24,24,24),(48,32,24),(80,48,32),
    (120,48,16),(184,64,8),(232,112,8),
    (248,152,16),(168,112,24),(208,144,24),
    (248,192,32),(248,224,72),(248,240,152),
    (112,112,120),(184,192,200),(240,248,248),
]


def remove_alpha_specks(mask):
    """Discard only detached one/two-pixel islands, not connected highlights."""
    mask=mask.copy()
    seen=np.zeros(mask.shape,dtype=bool)
    height,width=mask.shape
    for y in range(height):
        for x in range(width):
            if not mask[y,x] or seen[y,x]:
                continue
            component=[(y,x)]
            seen[y,x]=True
            for cy,cx in component:
                for ny in range(max(0,cy-1),min(height,cy+2)):
                    for nx in range(max(0,cx-1),min(width,cx+2)):
                        if mask[ny,nx] and not seen[ny,nx]:
                            seen[ny,nx]=True
                            component.append((ny,nx))
            if len(component)<3:
                for cy,cx in component:
                    mask[cy,cx]=False
    return mask


def resize_art(art,size):
    """Area-aware reduction, restrained edge sharpening, hard native alpha."""
    reduced=art.resize(size,Image.Resampling.LANCZOS)
    alpha=np.asarray(reduced.getchannel("A"))
    mask=remove_alpha_specks(alpha>=ALPHA_THRESHOLD)
    # Sharpen only after reduction. Do not dither: the limited sprite grid
    # needs stable color clusters rather than scattered approximation pixels.
    rgb=reduced.convert("RGB").filter(
        ImageFilter.UnsharpMask(radius=0.65,percent=100,threshold=3))
    result=rgb.convert("RGBA")
    result.putalpha(Image.fromarray(np.where(mask,255,0).astype(np.uint8)))
    return result


def extract(path,full_resolution=False):
    image=Image.open(path).convert("RGB")
    rgb=np.asarray(image).astype(np.int16)
    r,g,b=rgb[:,:,0],rgb[:,:,1],rgb[:,:,2]
    # The photographed-style background is warm gray. Preserve neutral/cool
    # metal highlights and the dark outline; also clear gray interior gaps.
    background=((r-b>=3)&(r-g>=-2)&(r-g<=18)&(g-b>=0)&(g-b<=22)
                &(rgb.max(2)-rgb.min(2)<36)&(r>=65)&(r<=195))
    rgba=image.convert("RGBA")
    rgba.putalpha(Image.fromarray(np.where(background,0,255).astype(np.uint8)))
    # Ignore corner texture outside the artwork's supplied vertical bounds.
    rgba=rgba.crop((0,128,image.width,image.height-64))
    bounds=rgba.getchannel("A").getbbox()
    rgba=rgba.crop(bounds)
    if full_resolution:
        return rgba
    scale=min(64/rgba.width,60/rgba.height,1)
    rgba=resize_art(rgba,(round(rgba.width*scale),round(rgba.height*scale)))
    frame=Image.new("RGBA",(64,64))
    frame.alpha_composite(rgba,((64-rgba.width)//2,62-rgba.height))
    return frame


def back_reference_bounds():
    reference=Image.open(ROOT/"graphics/pokemon/electivire/back.png")
    return Image.fromarray(np.where(np.asarray(reference)!=0,255,0).astype(np.uint8)).getbbox()


def fit_back_frame(art):
    # Preserve the source aspect ratio. Battle rendering enlarges both axes
    # uniformly, rather than squeezing a wide upper body into a square.
    width=64-2*BACK_SIDE_PADDING
    size=(width,max(1,round(art.height*width/art.width)))
    art=resize_art(art,size)
    frame=Image.new("RGBA",(64,64))
    frame.alpha_composite(art,((64-art.width)//2,BACK_FRAME_BOTTOM-art.height))
    return frame


def upper_body_back(path):
    art=extract(path,full_resolution=True)
    art=art.crop((0,0,art.width,round(art.height*BACK_UPPER_BODY_FRACTION)))
    return fit_back_frame(art)


def main():
    target=ROOT/"graphics/pokemon/electivire/mega"
    target.mkdir(parents=True,exist_ok=True)
    names=("mega_elec_front.png","mega_elec_back.png")
    frames=[extract(SOURCE/names[0]),upper_body_back(SOURCE/names[1])]
    source_back=extract(SOURCE/names[1],full_resolution=True)
    source_back_size=(source_back.width,round(source_back.height*BACK_UPPER_BODY_FRACTION))
    entries=ART_COLORS
    native=[(0,0,0)]+entries
    for name,frame in zip(("front.png","back.png"),frames):
        rgba=np.asarray(frame)
        pixels=rgba[:,:,:3].astype(np.int32)
        distances=((pixels[:,:,None,:]-np.array(entries)[None,None,:,:])**2).sum(3)
        indices=(distances.argmin(2)+1).astype(np.uint8)
        indices[rgba[:,:,3]==0]=0
        output=Image.frombytes("P",(64,64),indices.tobytes())
        output.putpalette([c for rgb in native for c in rgb]+[0]*(768-48))
        output.info["transparency"]=0
        output.save(target/name,transparency=0)
    (target/"normal.pal").write_text(
        "JASC-PAL\n0100\n16\n"+"\n".join(" ".join(map(str,c)) for c in native)+"\n",
        encoding="ascii")
    (ROOT/"docs/mega-electivire-assets.json").write_text(json.dumps({
        "sources":{n:hashlib.sha256((SOURCE/n).read_bytes()).hexdigest() for n in names},
        "size":[64,64],"palette_entries":16,"transparent_index":0,
        "back_framing":{"source_upper_fraction":BACK_UPPER_BODY_FRACTION,
                       "reference_bounds":back_reference_bounds(),"battle_y_offset":0,
                       "fit":"aspect-correct-wide-render","side_padding":BACK_SIDE_PADDING,
                       "texture_bounds":frames[1].getchannel("A").getbbox(),
                       "source_upper_size":source_back_size,
                       "render_scale":BACK_RENDER_SCALE,"frame_bottom":BACK_FRAME_BOTTOM,
                       "full_width_preserved":True},
        "front_framing":{"render_scale":1.25,"render_y_shift":-8,"feet_texture_row":62},
        "conversion":{"resize":"lanczos","edge_sharpen_percent":100,
                      "alpha_threshold":ALPHA_THRESHOLD,"min_alpha_component":3,
                      "palette":"role-based-gold-orange-dark-silver-white","dither":False},
        "outputs":{n:hashlib.sha256((target/n).read_bytes()).hexdigest()
                   for n in ("front.png","back.png","normal.pal")},
        "notes":"Reference-based cleaned art: area-aware downsampling, restrained sharpening, no dithering, isolated alpha specks removed, silver/white highlights reserved. Mega back stays 2x; front stays 1.25x on its platform. Original source art, framing and smooth Mega swap preserved."
    },indent=2)+"\n",encoding="utf-8")
    print("Mega Electivire: two 64x64 battle frames, one shared native palette.")


if __name__=="__main__":
    main()
