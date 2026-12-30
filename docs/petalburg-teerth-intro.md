# Petalburg: Teerth's parked-car introduction

- Nihaal's Gallery handoff now says **save Sid**, not stop him.
- Teerth's existing `OBJ_EVENT_GFX_TEERTH_DRIVING_RED` is reused outdoors at
  `(13,9)`, directly blocking the left parking entrance. Its original artwork,
  palette and gym team are unchanged.
- The car is appended as local ID **10**; original city actor slots 1–9 remain
  unchanged. Its actual two-by-three-tile footprint is blocked at columns
  13–14, rows 7–9; transparent sprite margins do not block extra tiles.
- A red-and-white barrier closes the right lane at columns 16–17. It uses
  eight previously unreferenced tiles in the existing tilesheet (no VRAM
  growth) and two appended metatiles, with existing primary palette 1.
- Thirteen nearby tiles trigger a collision-checked automatic walk to
  `(14,10)`, facing the car. Dialogue starts only after movement finishes.
  NPC occupancy is checked; an unavailable path aborts safely without
  consuming the one-time scene. All three messages
  advance manually: Teerth says hi, his girlfriend demands his attention,
  and he apologizes and asks the player to come back later.
- `FLAG_TEERTH_PETALBURG_INTRO_DONE = 0x29D` prevents repeated automatic scenes.
  Speaking to the parked car afterward gives the short busy reply. This does
  not battle him, award a badge, or complete any of his gym errands.
- The ordinary parking warp triggers are removed, the old compatibility
  entry script cannot warp, and the center legacy warp tile is blocked.
  Talking to Teerth does not unlock either side. The scientist's explicit
  gym-debug shortcut remains available, and gym-five progression is unchanged.
- The parking gym now returns to `(14,10)`, not beneath the car at `(14,9)`.
  Old outdoor saves standing in the newly blocked entrance recover to the
  same safe tile on the first live field frame.

## Retired Wally / Norman introduction

The city no longer launches Wally's catching tutorial or the follow-up walk.
Their compatibility script labels are harmless cleanup entries. No player
party is swapped, no rental Zigzagoon is loaded, and no tutorial battle starts.
The original gym is no longer connected from the exterior; a legacy save
inside it exits safely to Petalburg `(14,10)` on the first live field frame,
without running a Norman scene.

Map preparation hides the retired Wally/Norman actors and normalizes only the
obsolete city tutorial states 2/4 and gym introduction states 0/1. Later gym
states, badges, trainer victories, Teerth prerequisites and party data are not
modified. On resume, no sprites are spawned until the live field callback;
only the car's cached template is refreshed for old city saves. An already
spawned copy is repositioned if it still occupies the previous location.

## Scientist teleport

The existing menu gains **PETALBURG ENTRANCE** after **NIHAAL STORY SCENE**.
It warps to **Route 102 `(0,8)`**, facing left: one step west enters Petalburg
at `(29,18)` through the east connection. The destination is walkable and not
occupied by a trainer. This option does not reset the car scene or complete
any quests. Existing city, gym-car and Nihaal replay shortcuts are preserved.

## Verification

Python checks cover dialogue order, one-time gating, source/actor reuse,
collision, closed entry lanes and safe returns, retired tutorial hooks and teleport/menu
indices. Engine tests exercise the real migration and cached-template helpers,
verify later progress is untouched, and execute the actual intro-completion
script twice. The real C approach planner is tested from all 13 map triggers,
including collision checks, blocked targets, occupied paths and small buffers.
Automated checks are not manual emulator playtesting.
