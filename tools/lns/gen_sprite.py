#!/usr/bin/env python3
"""Generate a Late Night Soul sprite with Gemini, then convert it for the game.

    python3 tools/lns/gen_sprite.py front sid_v4 "Sid, an ornithologist ..." --ref art/refs/sid/x.png
    python3 tools/lns/gen_sprite.py overworld sid_v4 "..." --ref art/gen/raw/sid_front_binoculars_v2.png

Writes, under art/gen/ in this repo:
  raw/<name>.png      what Gemini drew
  gba/<name>.png      the 4-bit sprite the game uses (via tools/lns/sprite_convert.py)
  preview/<name>.png  that sprite enlarged 6x: exactly what the game shows

The API key is read from the macOS Keychain item "gemini-api-key" (or the
GEMINI_API_KEY environment variable) and is never printed or written to disk.

Spend guard: every call is logged with a deliberately high per-image cost
estimate to ~/.config/lns/gemini-spend.jsonl (or LNS_GEMINI_LEDGER). The ledger
stays out of the repo because each person uses their own key and budget. Warnings (terminal + macOS notification) fire at 50%,
75% and 90% of the budget, and the script refuses a call that could push the
estimate past the budget. Budget: $10 by default, or LNS_GEMINI_BUDGET.
Google's real numbers are on the AI Studio Spend page; `--spend` prints ours.
Standard library only.
"""
import argparse
import base64
import datetime
import json
import mimetypes
import os
import subprocess
import sys
import urllib.error
import urllib.request
from pathlib import Path

ART = Path(__file__).resolve().parents[2] / 'art'
CONVERTER = Path(__file__).resolve().parent / 'sprite_convert.py'
STYLE_REFS = {'front': ART / 'style-refs' / 'style_front_pic_8x.png',
              'overworld': ART / 'style-refs' / 'style_overworld_8x.png'}
DEFAULT_MODEL = 'gemini-3.1-flash-image'
LEDGER = Path(os.environ.get('LNS_GEMINI_LEDGER', Path.home() / '.config' / 'lns' / 'gemini-spend.jsonl'))
BUDGET = float(os.environ.get('LNS_GEMINI_BUDGET', '10'))
ALERTS = (0.5, 0.75, 0.9)
# Per-image estimates, set at or above the highest published price for each
# model family so the local guard stops early rather than late. Unknown models
# get the Pro price.
COST_ESTIMATE = {'flash-lite-image': 0.05, 'flash-image': 0.10, 'pro-image': 0.30}
API = 'https://generativelanguage.googleapis.com/v1beta/models/{model}:generateContent'

GRID_RULES = {
    'front': 'This is a Game Boy Advance trainer sprite that is exactly 64x64 pixels.',
    'overworld': 'This is a 48x32 Game Boy Advance sprite sheet: three 16x32 frames side by side '
                 '(facing down, facing up, facing left).',
}
COMMON_RULES = """
PIXEL GRID RULES (follow exactly):
- {size} Draw it on that grid: every sprite pixel is one solid square block of one flat colour, all blocks the same size and aligned to the grid.
- At most 15 colours in total, plus the background. No gradients, anti-aliasing, dithering, soft shading, blur, texture or glow.
- Solid flat magenta (#FF00FF) background.
- A 1-pixel dark outline around the character and between major shapes.
- No detail smaller than 2x2 sprite pixels; exaggerate signature items in a colour that contrasts with what is behind them.
- Match the style of the attached Pokémon Emerald reference sprite.
- No text, frame or ground shadow."""


def estimate(model):
    for key, cost in COST_ESTIMATE.items():
        if key in model:
            return cost
    return COST_ESTIMATE['pro-image']


def spent():
    if not LEDGER.exists():
        return 0.0
    return sum(json.loads(line)['estimate'] for line in LEDGER.read_text().splitlines() if line.strip())


def notify(message):
    print(f'SPEND ALERT: {message}', file=sys.stderr)
    subprocess.run(['osascript', '-e', f'display notification "{message}" with title "Gemini sprite budget"'],
                   capture_output=True)


def guard(model):
    before = spent()
    cost = estimate(model)
    if before + cost > BUDGET:
        sys.exit(f'Refusing: estimated spend ${before:.2f} + ${cost:.2f} would pass the ${BUDGET:.2f} budget. '
                 f'Raise LNS_GEMINI_BUDGET only if you mean to.')
    return before, cost


def record(model, name, cost, before, usage):
    LEDGER.parent.mkdir(parents=True, exist_ok=True)
    with LEDGER.open('a') as f:
        f.write(json.dumps({'time': datetime.datetime.now().isoformat(timespec='seconds'), 'model': model,
                            'name': name, 'estimate': cost, 'usage': usage}) + '\n')
    after = before + cost
    for level in ALERTS:
        if before < BUDGET * level <= after:
            notify(f'{int(level * 100)}% of the ${BUDGET:.0f} Gemini budget used (about ${after:.2f}).')
    print(f'spend:   about ${after:.2f} of ${BUDGET:.2f} (estimate; Google\'s real figure is on the AI Studio Spend page)')


def api_key():
    if os.environ.get('GEMINI_API_KEY'):
        return os.environ['GEMINI_API_KEY']
    r = subprocess.run(['security', 'find-generic-password', '-s', 'gemini-api-key', '-w'],
                       capture_output=True, text=True)
    if r.returncode != 0 or not r.stdout.strip():
        sys.exit('No Gemini key: add Keychain item "gemini-api-key" or set GEMINI_API_KEY.')
    return r.stdout.strip()


def image_part(path):
    mime = mimetypes.guess_type(str(path))[0] or 'image/png'
    return {'inline_data': {'mime_type': mime, 'data': base64.b64encode(Path(path).read_bytes()).decode()}}


def generate(kind, prompt, refs, model):
    parts = [{'text': prompt.strip() + '\n' + COMMON_RULES.format(size=GRID_RULES[kind])}]
    parts += [image_part(STYLE_REFS[kind])] + [image_part(r) for r in refs]
    body = {'contents': [{'parts': parts}],
            'generationConfig': {'responseModalities': ['IMAGE'],
                                 'imageConfig': {'aspectRatio': '1:1' if kind == 'front' else '3:2'}}}
    req = urllib.request.Request(API.format(model=model), data=json.dumps(body).encode(),
                                 headers={'Content-Type': 'application/json', 'x-goog-api-key': api_key()})
    try:
        with urllib.request.urlopen(req, timeout=300) as resp:
            data = json.load(resp)
            generate.usage = data.get('usageMetadata', {})
    except urllib.error.HTTPError as e:
        err = json.loads(e.read() or b'{}').get('error', {})
        sys.exit(f'Gemini API error {e.code} {err.get("status", "")}: {err.get("message", "")[:400]}')
    for cand in data.get('candidates', []):
        for part in cand.get('content', {}).get('parts', []):
            blob = part.get('inlineData') or part.get('inline_data')
            if blob:
                return base64.b64decode(blob['data']), blob.get('mimeType') or blob.get('mime_type')
    reason = (data.get('candidates') or [{}])[0].get('finishReason') or data.get('promptFeedback')
    sys.exit(f'Gemini returned no image (reason: {reason}).')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('kind', nargs='?', choices=['front', 'overworld'])
    ap.add_argument('name', nargs='?', help='output name, e.g. sid_v4')
    ap.add_argument('prompt', nargs='?', help='what to draw (the pixel grid rules are added automatically)')
    ap.add_argument('--spend', action='store_true', help='print the estimated spend so far and exit')
    ap.add_argument('--ref', action='append', default=[], help='extra reference image (repeatable)')
    ap.add_argument('--model', default=DEFAULT_MODEL)
    ap.add_argument('--flip-side', action='store_true', help='overworld: side pose faces right')
    a = ap.parse_args()
    if a.spend:
        print(f'about ${spent():.2f} of ${BUDGET:.2f} spent (estimate)')
        return
    if not (a.kind and a.name and a.prompt):
        ap.error('kind, name and prompt are required')

    raw, gba, prev = (ART / 'gen' / d / f'{a.name}.png' for d in ('raw', 'gba', 'preview'))
    for p in (raw, gba, prev):
        p.parent.mkdir(parents=True, exist_ok=True)
    before, cost = guard(a.model)
    img, mime = generate(a.kind, a.prompt, a.ref, a.model)
    record(a.model, a.name, cost, before, getattr(generate, 'usage', {}))
    if mime and 'png' not in mime:  # the converter reads PNG only
        tmp = raw.with_suffix(mimetypes.guess_extension(mime) or '.img')
        tmp.write_bytes(img)
        subprocess.run(['sips', '-s', 'format', 'png', str(tmp), '--out', str(raw)], check=True, capture_output=True)
        tmp.unlink()
    else:
        raw.write_bytes(img)
    cmd = [sys.executable, str(CONVERTER), a.kind, str(raw), str(gba), '--preview', str(prev)]
    if a.flip_side:
        cmd.append('--flip-side')
    subprocess.run(cmd, check=True)
    print(f'raw:     {raw}\ngba:     {gba}\npreview: {prev}')


if __name__ == '__main__':
    main()
