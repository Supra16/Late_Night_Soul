# Teerth gym flags

The integration branch reserves `0x280–0x29F` for Teerth. The first 30 flags
are allocated below; `0x29E–0x29F` remain reserved for future quest steps.
These IDs were unused in both branches before integration.

Main's Saksham lab (`0x031–0x03F`) and Sid gym (`0x040–0x04F`) assignments
are unchanged. All Teerth scripts, object visibility flags, the scientist's
shortcut, the Magneton challenge, and its tests use `FLAG_TEERTH_*` names.

| Old ID in Teerth-only builds | New ID | `FLAG_TEERTH_` suffix |
| --- | --- | --- |
| `0x034` | `0x280` | `GUMMIES_RECEIVED_LEGACY` |
| `0x035` | `0x281` | `HIDE_LEADER` |
| `0x036` | `0x282` | `HIDE_PARTNER` |
| `0x037` | `0x283` | `DEFEATED` |
| `0x038` | `0x284` | `HIDE_THEATER_GIRL` |
| `0x039` | `0x285` | `HIDE_PARKING_TRAINER_1` |
| `0x03A` | `0x286` | `HIDE_PARKING_TRAINER_2` |
| `0x03B` | `0x287` | `HIDE_MEW` |
| `0x03C` | `0x288` | `MEW_DEFEATED` |
| `0x040` | `0x289` | `PROJECTOR_FIXED` |
| `0x041` | `0x28A` | `GAME_BALL_RECEIVED` |
| `0x042` | `0x28B` | `HIRSH_DEFEATED` |
| `0x043` | `0x28C` | `ASHNA_DEFEATED` |
| `0x044` | `0x28D` | `HIDE_MAGNETON` |
| `0x045` | `0x28E` | `USHER_SCENE_DONE` |
| `0x046` | `0x28F` | `PROJECTIONIST_SHOUT_DONE` |
| `0x047` | `0x290` | `STEEB_DISTRACTED` |
| `0x048` | `0x291` | `ALCREMIE_CLEARED` |
| `0x049` | `0x292` | `PIZZA_PREPARED` |
| `0x04A` | `0x293` | `HIDE_ALCREMIE` |
| `0x04B` | `0x294` | `HIDE_PIZZA_WORKER` |
| `0x04C` | `0x295` | `NEED_UNIBROW` |
| `0x04D` | `0x296` | `UNIBROW_DRAWN` |
| `0x04E` | `0x297` | `GUMMIES_RECEIVED` |
| `0x04F` | `0x298` | `CAR_KEYS_RECEIVED` |
| `0x054` | `0x299` | `THEATER_ALERT_DONE` |
| `0x055` | `0x29A` | `MEWTWO_GIFT_RECEIVED` |
| `0x068` | `0x29B` | `RETURN_TO_MAUVILLE` |
| New | `0x29C` | `RETURN_TO_PETALBURG` |
| New | `0x29D` | `PETALBURG_INTRO_DONE` |

The scientist's direct-to-car shortcut uses the Petalburg return flag.
Normal city access is currently closed for the Teerth car introduction:
his car blocks the left entrance, and a striped gate blocks the right.
The testing shortcut still returns safely outside at `(14,10)`.
Mauville's arch is retired:
its gym exterior and original interior warp are restored. The old Mauville
return flag remains reserved and redirects older in-gym saves to Petalburg.
The Littleroot shortcut retains its own return destination. Teerth now awards
the fifth gym badge (`FLAG_BADGE05_GET`); the Leash icon occupies trainer-card
slot five, not slot three. Existing earned badge flags are not cleared.

## Existing saves

No automatic flag migration is performed. The old IDs are ambiguous: the
same bits mean different things in main and Teerth-only ROMs. Copying or
clearing them automatically could corrupt Sid's or the lab's progress.

- Original saves are not modified by this source change.
- Test the eventual merged ROM with a fresh save, or a separately backed-up
  save known to come from main. Teerth starts with new quest flags.
- To skip the quest for testing, the scientist's Teerth shortcut sets the
  **new** prerequisite flags.
- A pre-merge Teerth-only save needs a separately reviewed migration on a
  copy before being used with the merged game. Do not overwrite its original.
- Use an in-game save rather than an old emulator save state.

## Check allocation

```sh
python3 tools/lns/test_teerth_flags.py
```

These static checks can run before the remaining merge conflicts are resolved;
they do not replace a full build and emulator test of the merged game.
