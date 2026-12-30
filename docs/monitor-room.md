# Rustboro monitor room

## Scope

Rustboro's existing gym entrance now leads into a 20×30 industrial monitor
room, adapted from the user's `References/Monitor/monitor-ref.jpeg` and five
transparent asset sheets in the same folder. The exterior building is unchanged.

The room contains a cyan surveillance wall/world display, curved command
console, seated operator, desk, four guards, raised command-deck railing and
central stairs, server banks, floor cabling, power coils, drums, terminals,
vents and entry gates. The cast is **visual staging only**: no new dialogue,
trainer battles, alarm logic or Gallery story progression has been invented.

Surya's café/meditation quest, team, badge, rewards and earned save flags are
unchanged. Legacy Rustboro battle/reward/call labels remain linked because
other demo scripts reference them, but no monitor-room event invokes them.

## Access

- Rustboro exterior warp 0 remains at `(27,19)`.
- The bedroom scientist's shared menu appends **RUSTBORO GYM** at index 4.
  It teleports to exterior tile `(27,20)`, faces north, and leaves progression
  alone. Walk up into the existing entrance.
- Indices 0–3 retain their previous destinations; Cancel moves to index 5.
  Both bedroom scientists already share this script/menu.
- Interior exit slots 0 and 1 remain, moved to `(9,29)` and `(10,29)`;
  both return through exterior warp 0. New arrivals stand at `(9,28)`.

## Assets and allocations

`tools/lns/build_monitor_room.py` owns the generated tilesets, map blockdata,
border, manifest and two static actor images. Do not edit those outputs alone.

```powershell
python tools/lns/build_monitor_room.py --preview "C:\Users\supra\AppData\Local\Temp\opencode\monitor-room-check.png"
```

The optional `--source` overrides the Desktop asset directory. Standard ROM
builds require only checked-in generated assets, not the Desktop originals.
The builder never modifies supplied artwork.

- Existing `MAP_RUSTBORO_CITY_GYM` and `LAYOUT_RUSTBORO_CITY_GYM` IDs retained.
  No new map group/slot, flag, trainer, item or species allocation.
- Dedicated `monitor_room` primary and secondary tilesets; no shared gym,
  café, town or Petalburg tileset is overwritten.
- Currently 486 distinct 8×8 tiles and 159 primary metatiles.
  Assertions enforce 1,024 total tiles and 512 primary metatiles.
- Five 15-opaque-color palette banks preserve steel, cyan screens and
  orange/green detail. Color index 0 remains transparent.
- `OBJ_EVENT_GFX_MONITOR_GUARD` and `OBJ_EVENT_GFX_MONITOR_OPERATOR` append
  after the soccer ball, preserving every previous graphics ID.
- Shared object palette tag `0x114E`, between soccer `0x114D` and the
  existing ball-palette range starting at `0x1150`.
- Guards and operator are masked from the supplied room reference. They
  deliberately have static frames, not fabricated directional animations.
- Five original object slots are deliberately repurposed, in place:
  operator 1, upper guards 2/3, entrance guards 4/5. No automatic trainers.
- Stair visuals use ordinary walkable floor behavior. The raised deck is
  an artwork illusion, with railing/furniture collision; no new elevation
  or camera machinery is added.

The exact floorplan, footprints and source SHA-256 hashes are recorded in
`data/layouts/RustboroCity_Gym/monitor-assets.json`.

## Save handling

`src/monitor_room.c` verifies the current map group, map number, layout and
five sequential template IDs before refreshing **only those five templates**.
It does not reset flags, inventory, Pokémon, trainers or unrelated map actors.

Transition/resume scripts only arm initialization. A live-field frame
replaces obsolete gym actors with the new staging sprites. If a player saved
on a tile that is now solid furniture, or on an actor's new tile, a normal
same-map warp recovers them to `(9,28)`, without separately moving the camera.
Players already standing on valid open floor retain their location.

## Verification

- `tools/lns/test_monitor_room.py`: identity/warps, complete floor connectivity
  with guards, furniture collision, graphics budgets/exit behavior, static
  cast, non-progressing scientist teleport and scoped resume initialization.
- `test/lns/lns_monitor_room.c`: linked map/warp data, actual graphics records,
  no trainer triggers, repeat-safe template refresh and rejection of mismatched
  map/header state.
- Existing merge-ID tests now explicitly check the two appended graphics IDs,
  retaining previous ID-order checks.

Generated previews are **not emulator captures**. Manual acceptance still
needs the actual newly delivered ROM:

1. Use the scientist's RUSTBORO GYM option; arrive outside, facing the door.
2. Enter, walk through server aisles and climb the central stairs.
3. Inspect screen, server, railing and actor alignment at normal GBA scale.
4. Check both exit columns and re-entry.
5. Load an old in-game save inside the previous gym, including a coordinate
   now occupied by furniture, and confirm safe recovery.
6. Confirm old Surya progress, badges and other quests are retained.

## Build isolation

An unrelated Dreamer's Courage ability task was editing battle files and
using `/root/nihaal-pokemon-demo-build` during this work. Those source edits
were left untouched. The monitor build uses a separate Linux source snapshot
rather than writing into that active build tree. A build made from the shared
Windows working tree can include those pre-existing concurrent source edits.

## Delivered build and actual checks

- ROM: `C:\Users\supra\Desktop\Late Night roms\late-night-rustboro-monitor-room.gba`
- Size: 33,554,432 bytes.
- SHA-256: `307c5bec8563509371e3ab52122b6cb590c33ff50640c2742a847705a00a5e85`
- Python regressions: **148 passed**.
- `tools/lns/check_scripts.py`: passed.
- Compiled `LNS:` suite: **83 passed**, including the three monitor-room tests.
- Repeat asset generation: all 16 generated outputs byte-identical.
- `git diff --check`: passed.
- No manual emulator playtesting performed.
- Preview: `Desktop\Pokemon Late Night Soul\Previews\monitor-room-preview-20261227.png`
  (also retained in `Previews\Current Maps`).
- Isolated Linux tree: `/root/lns-monitor-room-20261227-build`.
- Build log: `/root/monitor-room-20261227-build.log`.
- Final passing test log: `/root/monitor-room-20261227-tests-final.log`.

The initial full-suite run captured unfinished concurrent ability tests and
failed there; all monitor-room tests already passed. The other task finalized
its test fixtures without changing the gameplay source in this snapshot.
After copying those existing finalized fixtures, the complete suite passed.
The delivered ROM includes the concurrent Electivire ability/balance source,
not a rollback to the older published build. Existing ROMs and save files
were not moved, overwritten or copied.
