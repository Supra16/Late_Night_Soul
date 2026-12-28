# Steph's shared-calendar study

Interact with the **upper-left corner bookcase** in the café from below.
Declining the loose-book prompt changes nothing. Accepting fades out, opens
a real doorway in the bookcase, fades back and announces the secret room.
The reveal is permanent, including on re-entry. Walk into the passage or
interact with it again to enter the new study.

Steph (Beauty sprite) and Nihaal (existing custom sprite) are inside.
Steph already knows Surya's prom rumors and has snuck in to find evidence
against them. Nihaal is jealous about rumors that his husband Surya is
cheating, and wants the shared calendar to prove those rumors false.

The room can be discovered and explored early, but FOLLOW/WAIT, switches,
crate pushes, resets and calendar collection remain locked until the player
has received the appointment slip **and** revisited Surya to hear his perfect
focus excuse. Scripts and native code share that requirement. Existing
earned gates, the calendar and recruitment flags are never erased.

Once unlocked, talk to Nihaal and choose **FOLLOW** or **WAIT**.
His following is confined to this room:
no global follower setting or saveblock layout is changed.

- **Teach:** lead him onto either red plate; step beside him, select WAIT,
  and stand on the other red plate. The first gate latches open.
- **Separate:** bring him east and leave him waiting on the blue plate
  `(11,11)`. That holds the temporary bridge at `(14,8)`. Cross alone and
  operate the blue lever `(20,3)` on the far bank. It opens a permanent
  crossing `(20,8)` and the eastern doorway `(23,5)`. Return for Nihaal,
  select FOLLOW, and take him through that permanent route.
- **Recombine:** the crate, Nihaal, and player each occupy any one of the
  three gold pressure plates `(26,6)`, `(30,9)`, `(26,13)`. All six assignments
  are accepted; there is no designated crate plate. Crate pushes use A and
  obey the same collision. All three plates must be held simultaneously,
  then the calendar gate `(28,4)` latches.
- Reach the shared calendar on the desk at `(28,2)`.
- Take it to Steph by the entrance. The prom-night entry is
  **"Strategic solitude."** With the gym recruitment step unlocked, she
  accepts the evidence and heads to the meditation room.

Earned shortcuts never close; the blue bridge alone retracts when Nihaal
leaves his plate. It cannot retract beneath a walking actor.
Red reset panels are reachable in all three sections. Before the blue lever,
reset returns the player and Nihaal to the entrance. After the lever, reset
returns both to the final room and restores the crate to its starting tile.
Neither reset loses opened gates, recruitment, or the calendar. Reset uses a
same-map warp rather than teleporting the live player/camera.
Nihaal starts each room visit in WAIT mode. Menus/scripts pause his local
movement; he cannot walk through props or leave the map.
Nihaal and the crate remain loaded offscreen in this map only, so holding
the bridge doesn't depend on the camera. Crate pushes respect walls and
actors, cannot leave the final room, and update its saved template position.

Flags `0x2B0–0x2B5` hold reveal, three gates, calendar collection and intro state.
Flag `0x2B7` records Nihaal's one-time final-room observation; `0x2B6` belongs
to Oldale's roadblock cleanup.
Key item `878` is the shared calendar; all previous item/map IDs are preserved.
Bag-full attempts can be retried and the calendar cannot be given twice.
Previously recruited Steph stays recruited in older saves. The original
entrance, Nihaal/Steph local IDs, and first-stage coordinates are unchanged.
Older saves gain the appended crate template; saves standing in the new pit
reload safely at the entrance. Previously earned gates/calendar remain earned.

```text
python tools/lns/build_surya_calendar.py
python tools/lns/build_surya_cafe.py
python tools/lns/test_surya_calendar.py
python tools/lns/test_surya_quest.py
```

The staged solver models FOLLOW/WAIT, the bridge separation/reunion, and crate
pushes against the actual collision map, including a waiting Nihaal as an
obstacle. It solves all six player/partner/crate assignments, including the
longer route to the upper plate, plus accessible resets and the route back out.
Native tests verify the red pair, bridge-holder rule, all final assignments,
rejected overlaps/off-plate occupants, hint timing and linked special-function
pointers. These are automated checks, not manual
emulator playtesting.

FOLLOW/WAIT command script labels use a `Command` suffix so they cannot shadow
the native functions referenced by the special table. A native regression test
checks the linked table entries against those functions; the previous shared
names made the CPU execute script bytes and freeze. The revealed café entrance
is a dark passage without a welcome mat.

## Study art and re-entry cleanup

`render_surya_study.py` reuses the user's café floor, bookcases, shelf,
plants and wall pictures. Continuous timber partitions, opaque black outside
borders, and warm plaster trim match the surrounding interiors. Red/blue/gold
controls have separate palette banks to retain their contrasting colors.
Boot icons mark the first two sections' actor plates. The three final gold
plates share an identical neutral pressure-disc design and opaque mount,
so their appearance does not imply different roles.
Reset pedestals have a circular arrow, the bridge lever has a blue handle,
and the calendar has white pages and a red header. Plates can also be examined
with A for a short explanation. The two open trench crossings use wooden
bridge planks; the eastern doorway opens onto normal matching floor.
Every original puzzle collision cell and saved gate/recruitment flag remains
unchanged.

Resume and return-to-field callbacks now only arm the one-shot frame script.
They must not create NPCs while the previous field's object IDs still exist
but its sprite data has been reset. Startup additionally requires the normal
overworld callback and a live player sprite. Cast-shadow field effects are
disabled in this indoor study only, removing weather-palette rings underneath
actors without altering their graphics or shadows elsewhere.

Automated checks cover the exact old collision footprint, reconstructed native
palette colors, black borders, distinct control metatiles, examine prompts,
deferred initialization and compiled early-resume/shadow allocation guards.
These checks do not constitute manual emulator playtesting of re-entry.

## Behind-the-player following

FOLLOW records the player's departed tiles into a bounded, room-local
breadcrumb queue, including turns made while running or while Nihaal finishes
an animation. Nihaal follows those tiles in order rather than pathfinding
toward the player's current square and cutting across sideways movement.
He always animates normal-speed walking steps, even with a longer pending
trail; there is no fast catch-up or snap-to-position movement. Running ahead
leaves him walking along the same route until he catches up naturally. He never
selects the player's occupied square as his destination. Idle facing changes
do not reposition him.
The existing bounded pathfinder is used only to join a vacated trail tile.

While following, the player can reverse through Nihaal for a normal follower
swap, and Nihaal can enter the player's vacated previous tile while that
walking reservation finishes. These exceptions apply only to this actor pair
in this room during ordinary free movement. WAIT, scripts, the crate, Steph,
walls, and all other maps retain normal collision. WAIT/reset/exit clears
pending steps, and FOLLOW starts a fresh trail. No live player teleports,
camera changes, global follower setting, or saveblock changes are involved.

Native tests exercise queued corners, sideways movement, reversals, idle
facing, capacity/wrap, warp reset, and collision exceptions in FOLLOW versus
WAIT. The staged puzzle solver uses the same tile-synchronized trailing/swap
rules to verify all three stages still work.

## Minimal player guidance

The initial explanation only asks the player to work with Nihaal to activate
the pressure plates and reach the calendar. First-gate feedback no longer
explains the bridge solution. The blue lever's message stops after asking the
player to bring Nihaal through the east door; there is no final-room walkthrough.

Once both partners reach the final chamber at a safe stationary field moment,
Nihaal observes: "Three plates? We'll need something else here for the third."
This short observation is gated by quest readiness, the second shortcut, and
persistent `FLAG_SURYA_CALENDAR_FINAL_HINT`. It does not repeat after resets or
re-entry and is skipped for already completed rooms. No always-running map
script locks the player's controls.

Examinable plates describe their links/weight response without prescribing
positions; failed crate pushes only report that the direction is blocked.
