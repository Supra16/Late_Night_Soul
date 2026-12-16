# Manual theater asset workflow

This workflow makes **no API calls** and does not read an API key.

1. Run:
   ```powershell
   python "C:\Users\supra\workspace\nihaal-pokemon-demo\tools\theater_manual_assets.py" prepare
   ```
2. Open `Desktop\Pokemon Late Night Soul\theater-manual-assets`. For each
   named asset, attach its `*-reference.png` crop and paste its `*-prompt.txt`
   into Gemini. The crop boxes are approximate; attach `movietheater.jpeg` too
   when it helps Gemini understand the overall style.
3. Save the six results as PNG files in `finished-pngs`, with these exact names:

   | File | Target pixel dimensions |
   | --- | --- |
   | `carpet.png` | 16×16 |
   | `concessions.png` | 64×32 |
   | `arcade.png` | 32×32 |
   | `tickets.png` | 48×32 |
   | `hallway.png` | 32×32 |
   | `posters.png` | 16×16 |

   Gemini often returns larger images, imperfect transparency, and inconsistent
   pixel grids despite the prompt. These need inspection and editing; don't
   assume the output is already GBA-ready. Objects should have transparent
   backgrounds, not a painted checkerboard. A carpet tile should cover its
   rectangle and repeat seamlessly.

4. Run:
   ```powershell
   python "C:\Users\supra\workspace\nihaal-pokemon-demo\tools\theater_manual_assets.py" convert
   ```
   The converter creates `packed-draft` containing an indexed tile sheet,
   a JASC palette and a manifest of 8×8 tile grids. It shares 15 opaque colors
   across all six assets, reserves color zero for transparency, deduplicates
   tiles and checks a 512-tile draft limit. It does **not** alter the game.

If the images aren't already the target sizes, `convert --resize-nearest` can
make a rough preview, but automatic resizing may produce bad pixel art.
The 512-tile check alone doesn't guarantee compatibility with the existing
tileset: metatiles, palette banks, field effects, collision, NPCs, and hallways
still need deliberate integration and testing. Tell the assistant when the
PNGs are ready so it can inspect them and integrate the selected assets.
