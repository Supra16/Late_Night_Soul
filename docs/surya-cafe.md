# Surya café map foundation

- Enter through Littleroot's right-hand house at `(14, 8)`.
- New appended map: `SuryaCafe`; no existing map IDs were renumbered.
- Both southern exit-mat tiles return through Littleroot warp 0.
- Teerth remains accessible through Petalburg and the bedroom scientist.
- Surya is in the meditation room. His assistant and Ria are in the café;
  Simi is in the soccer tryout room through the lower-left door. Steph and
  Nihaal are behind the loose book in the upper-left corner bookcase.
  The three recruits move into the meditation room as the appointment quest
  progresses. See `docs/surya-meditation.md`, `docs/surya-tryout.md` and
  `docs/surya-calendar.md`.

The compact 19×17 interior follows `cafe_assets/cafe_ref.jpeg`: bookcases and lounge
on the left, one central dining table, and a coffee/pastry counter on the right.
The upper dining set is removed, and the entire counter area and right wall
are shifted three tiles left. Two reachable adjacent tiles at `(8,5)` and
`(9,5)` remain clear between the guitar and counter for future trainers.
The remaining dining table and both chairs block their full visible footprints.
Furniture and decorations are extracted from the seven supplied transparent
asset sheets rather than resizing the reference image into a map.

Regenerate with `python tools/lns/build_surya_cafe.py --source PATH_TO_CAFE_ASSETS`
(Pillow and NumPy required). Generated tiles, palettes, collision map and
metatiles are checked into the source tree, so building the ROM does not
require the external reference files.

Graphics use seven artwork palettes plus an opaque black background palette.
Each is 16-color with 15 opaque GBA-quantized colors. Tile data is split at
Emerald's 512-tile primary/secondary boundary.
The visible furniture has blocked footprints. All four supplied counter sections
join into a closed U against the wall; the player cannot enter the staff area.
The lower corner is butt-joined with matching surface, lip and cabinet heights,
not overlapping counter sprites. Appliances, display case and register are
set back onto the countertops. The lounge,
customer, counter interaction position and both exits are checked for reachability.

Repeatable A-button flavor interactions:

- The guitar's blocked base tiles `(6..7,4)` describe dust collecting on the wood.
- The glass cookie case is inspected from its reachable front-counter edge
  `(12..14,9)`; its actual glass sits inside the closed staff area.
- The laptop table's top/bottom edges `(2..4,8..9)` describe a blank
  `DEEP WORK: DAY ONE` document and an open Beli tab.
- The existing customer describes Surya photographing a matcha five times for
  Beli and leaving without a sip, replacing her books/coffee/Pokémon line.

These are text-only interactions: no flags, items, artwork, collision changes,
or automatic coordinate-triggered popups. The bookshelf and quest remain intact.

Checks:

```text
python tools/lns/test_surya_cafe.py
python tools/lns/test_teerth_entrances.py
python tools/lns/test_teerth_flags.py
python tools/lns/check_scripts.py
make check TESTS="LNS:"
```

These are automated checks, not a claim of manual emulator playtesting.
