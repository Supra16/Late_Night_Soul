# First Gallery hit: Scenic Town

The revised chapter takes place in Scenic Town (`OldaleTown`), outside the
existing Nihaal house. The separate yard map/layout/generator are removed.
The original town object IDs, four warps, connections and other events are
retained. The girl in slot 1 is permanently hidden rather than deleting her
slot and renumbering other actors. A three-tile timber back fence uses existing
outdoor art.

## Dialogue and staging

The player notes that the group chat is silent and nobody answers Nihaal's
texts. Nihaal says they must find everyone in person, because it could be
their last bool. Mahika is a mutual, not a member of that friend group.

Nihaal says he is getting a text, then the player asks who it was; Nihaal
identifies Mahika and says she asked him to come outside. There is no separate
“MAHIKA: come outside” textbox.

There is no indoor fade, teleport or doorway staging. Both actors keep the
positions from their conversation. While the interrupted “What? Are you sure
about th--” remains open, Nihaal runs his entire route to `(8,12)` and the
camera follows his sprite, keeping the run visible. The textbox then waits
for a button press, so it cannot disappear unread. The view returns to the
player before Nihaal's exited sprite is removed; “This idiot” also waits for
a button before the player runs the full route from their real position.

A bounded native path planner uses the actual house collision grid and avoids
other active actors, including the stationary player. Movement scripts remain
in EWRAM until each actor finishes; there is no temporary indoor camera object.
Both live positions and movement-start results are checked.

The camera pans up to keep Nihaal, his house and its back fence visible.
His “MAHIKA, where are you?” message requires acknowledgement before a
Magma-grunt placeholder Gallery operative approaches behind the house with
Dugtrio. All other dialogue also uses manual advance, not timed auto-close.
The operative commands Earthquake; the camera shakes, the fence breaks, and
both attackers run away. Immediately afterward, the camera pans back down and
restores normal player follow **before** Nihaal panics or JT approaches. There
is no second downward pan at the end of their conversation.

JT walks up on foot, says he has an explanation and was a second too late,
then explains the Gallery's organized targeting of the group and the bool.
He is an outside operative hunting the Gallery, not a member of the friend
group; that is author context, not a role explanation he says to the player.
His dialogue only says he has been hunting the Gallery and refers to the
group's plans as “your plans,” never “our plans.” The player and Nihaal turn
to face him before his first line.
He does not drive up, scare dogs or repair anything. Nihaal stays home to
repair the fence and offer remote support, urging the player to get to the
others first and head to Dewford to save Sid. Sullivan/Peeko remain the lead
for passage across the water. No sailing progress is granted.

## IDs, persistence and error handling

- Town local IDs 1-4 are unchanged. Appended actors are Nihaal 5, operative 6,
  Dugtrio 7 and JT 8, with unique `LOCALID_SCENIC_GALLERY_*` names.
- Camera ID is the engine's separate `LOCALID_CAMERA`; no template duplicates
  that ID or the player's ID. Script and native-special names are distinct.
- The cast's hide flag is `0x27F`; pending/done/checkpoint retain
  `0x2B9`/`0x2BA`/`0x2BB`. No Surya/Teerth flag allocation is changed.
- `FLAG_HIDE_OLDALE_GIRL` uses `0x27E`. Entry/resume set it, and a checked
  return-to-field cleanup updates only her cached visibility flag and removes
  the active sprite for legacy saves. The four scene actors keep IDs 5-8.
- Cast visibility is armed on transition/resume; sprite allocation happens
  only on the live one-shot field frame. Only appended cached templates 5-8
  are refreshed, preserving existing NPC positions.
- Camera allocation and every actor lookup are checked before applying
  movement. If allocation fails, the script safely releases controls with a
  retry message instead of commanding a missing actor.
- Completion hides/removes the cast, restores player camera follow, and
  preserves the broken fence on re-entry. Ordinary interaction cannot replay.
- The scientist's **NIHAAL STORY SCENE** checkpoint resets only this chapter,
  heals the party and marks the legacy Nihaal encounters complete before
  starting the indoor scene. Other quests and inventory remain untouched.
- Saves made on the removed `(group 1, map 14)` yard slot are redirected
  through normal map loading into Scenic Town **before** looking up the old
  header/layout, rather than restoring old cast objects under new IDs.
  Header queries from the Continue menu also alias the retired slot safely
  to Scenic Town, without registering a separate map.
  That retired slot must not be reused by future maps without migration.

The original beta finale remains unreachable reference code; the current
trainer victory goes directly into this chapter. Previously defeated saves
can start it by talking to Nihaal or using the scientist's checkpoint.

## Checks

`python -m unittest tools.lns.test_nihaal_gallery_scenic` checks dialogue
order/interruption, one-shot/replay guards, original/appended ID ownership,
Magma/Dugtrio graphics, camera/dialogue timing, independent-JT dialogue,
native collision paths, bystander removal, error exits, and retired-map
recovery placement. Native tests inspect compiled map IDs, sprites, script
pointers and special-function pointers, wrong-map guards, bystander cache
migration and full gym exit paths. The planner tests include all adjacent
talking positions, the scientist checkpoint, player running actions,
obstructed routes and insufficient buffer capacity.

These are automated checks, not manual emulator playtesting. They do not
establish the exact cause of a blue-screen popup from the previous build.
