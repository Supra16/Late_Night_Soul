#!/usr/bin/env python3
"""Prepare theater references and optionally request individual Gemini sprites.

Generated images are drafts: they are not automatically imported into the ROM.
See tools/theater_asset_pipeline.md for setup, costs, and the review workflow.
"""

import argparse
import base64
import io
import json
import os
from pathlib import Path
import sys

from PIL import Image, ImageOps


# Normalized coordinates for the supplied movietheater.jpeg, not universal object
# detection. Keeping the full reference as well helps preserve consistent style.
ASSETS = {
    "carpet": ((0.35, 0.45, 0.59, 0.57), "a seamless repeating dark burgundy and navy spiral theater carpet, no characters"),
    "concessions": ((0.29, 0.11, 0.71, 0.37), "a modular pink movie theater concessions counter with popcorn and soda equipment and checkerboard details"),
    "arcade": ((0.04, 0.52, 0.33, 0.88), "a small set of colorful 2000s movie theater arcade cabinets and a change machine"),
    "tickets": ((0.56, 0.65, 0.74, 0.80), "a movie theater ticket booth with a glass service window and a red velvet queue barrier"),
    "hallway": ((0.76, 0.00, 0.91, 0.32), "a modular cinema screen hallway entrance with dark patterned carpet and a screen-number sign"),
    "posters": ((0.30, 0.10, 0.40, 0.20), "a small assortment of framed movie posters for a cinema wall, without characters standing in front"),
}
DEFAULT_REFERENCE = Path.home() / "Desktop" / "Pokemon Late Night Soul" / "movietheater.jpeg"
DEFAULT_OUTPUT = Path.home() / "Desktop" / "Pokemon Late Night Soul" / "theater-sprite-work"
DEFAULT_MODEL = "gemini-nano-banana-3"


def crop_reference(reference, output, name):
    with Image.open(reference) as source:
        source = ImageOps.exif_transpose(source).convert("RGB")
        w, h = source.size
        x0, y0, x1, y1 = ASSETS[name][0]
        crop = source.crop((round(x0 * w), round(y0 * h), round(x1 * w), round(y1 * h)))
        crop.save(output, "PNG")


def inspect_image(path):
    with Image.open(path) as image:
        rgba = image.convert("RGBA")
        colors = rgba.getcolors(maxcolors=65537)
        alpha = rgba.getchannel("A").getextrema()
        return {
            "width": image.width,
            "height": image.height,
            "mode": image.mode,
            "distinct_rgba_colors": len(colors) if colors is not None else ">65537",
            "alpha_min_max": list(alpha),
            "dimensions_multiple_of_8": image.width % 8 == 0 and image.height % 8 == 0,
        }


def prompt_for(name):
    return (
        "Create one isolated, reusable environment sprite asset for a Game Boy "
        "Advance-era top-down 2D monster RPG map. Use the supplied image only as "
        f"the visual reference. Asset: {ASSETS[name][1]}. "
        "Match the reference's burgundy, pink, navy, cream and muted gold palette. "
        "Use crisp hand-drawn pixel art with a consistent pixel grid, no gradients, "
        "no anti-aliasing, no baked-in people, no interface or labels outside the "
        "object. Front-facing top-down RPG perspective; not isometric or 3D. "
        "Keep the object separate and reusable, on a transparent background. "
        "Design for eventual 8x8 pixel tiles and a 16-color indexed GBA palette; "
        "do not make a whole room or a screenshot. Do not invent readable text."
    )


def request_asset(client, model, reference, crop, name):
    def image_block(path):
        mime = "image/jpeg" if path.suffix.lower() in (".jpg", ".jpeg") else "image/png"
        return {"type": "image", "mime_type": mime, "data": base64.b64encode(path.read_bytes()).decode("ascii")}

    return client.interactions.create(
        model=model,
        input=[
            {"type": "text", "text": prompt_for(name)},
            image_block(reference),
            image_block(crop),
        ],
        response_format={"type": "image", "background": "transparent", "mime_type": "image/png"},
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--reference", type=Path, default=DEFAULT_REFERENCE)
    parser.add_argument("--output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--asset", choices=sorted(ASSETS), action="append",
                        help="Asset to prepare; repeat to choose several. Default: all.")
    parser.add_argument("--generate", action="store_true",
                        help="Actually call Gemini (one potentially billable request per asset).")
    parser.add_argument("--model", default=DEFAULT_MODEL)
    args = parser.parse_args()
    selected = list(dict.fromkeys(args.asset or ASSETS))
    if not args.reference.is_file():
        parser.error(f"Reference image not found: {args.reference}")
    if args.reference.suffix.lower() not in (".jpg", ".jpeg", ".png"):
        parser.error("Reference must be a JPEG or PNG image.")
    if args.generate and not os.environ.get("GEMINI_API_KEY"):
        parser.error("Set GEMINI_API_KEY in your environment first. Do not put it in the command.")
    client = None
    if args.generate:
        try:
            from google import genai
        except ImportError:
            parser.error("Install the Gemini SDK first: python -m pip install -U google-genai")
        client = genai.Client(
            api_key=os.environ["GEMINI_API_KEY"],
            http_options={"api_version": "v1beta", "timeout": 120000,
                          "retry_options": {"attempts": 1}},
        )

    # A unique output directory prevents overwriting a previous run.
    args.output.mkdir(parents=True, exist_ok=True)
    from datetime import datetime
    run = args.output / datetime.now().strftime("run-%Y%m%d-%H%M%S-%f")
    run.mkdir()
    report = {"reference": str(args.reference), "model": args.model, "generated": args.generate, "assets": {}}
    for name in selected:
        crop = run / f"{name}-reference.png"
        crop_reference(args.reference, crop, name)
        (run / f"{name}-prompt.txt").write_text(prompt_for(name), encoding="utf-8")
        entry = {"reference_crop": crop.name}
        if client:
            print(f"Requesting {name} ({selected.index(name) + 1}/{len(selected)})...", flush=True)
            try:
                response = request_asset(client, args.model, args.reference, crop, name)
                if not response.output_image or not response.output_image.data:
                    entry["error"] = "API returned no image."
                else:
                    image_bytes = base64.b64decode(response.output_image.data, validate=True)
                    # Verify actual image bytes; don't assume a valid output from the model.
                    with Image.open(io.BytesIO(image_bytes)) as image:
                        image.load()
                        draft = run / f"{name}-draft.png"
                        image.save(draft, "PNG")
                    entry["draft"] = draft.name
                    entry["inspection"] = inspect_image(draft)
            except Exception as exc:
                # Never print request objects or exception strings that could contain secrets.
                entry["error"] = f"Request failed ({type(exc).__name__}); check model access, quota, and network."
                print(f"{name}: {entry['error']}", file=sys.stderr)
        report["assets"][name] = entry
    (run / "report.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    print(f"Saved to: {run}")
    if not client:
        print("Preview only: no API calls were made. Add --generate when ready.")
    else:
        print("Review each draft manually; the report is not a GBA compatibility certification.")
    return 1 if any("error" in item for item in report["assets"].values()) else 0


if __name__ == "__main__":
    raise SystemExit(main())
