# Meditation room and appointment quest

Enter through the visible east-facing doorway on the café's lower-right wall
at `(18,14)`. The entry mat in the meditation room returns to that same café
door; the café's two original exits still return to Littleroot.

`SuryaMeditation` is appended to the existing indoor Littleroot map group.
No existing map or trainer IDs are renumbered. Surya uses his existing
`TRAINER_ROXANNE_1` team, Stone Badge and Rock Tomb rewards.

Start by talking to Surya on the meditation platform. His café assistant gives
an actual appointment-slip key item after the initial dismissal. Returning to
Surya unlocks recruitment of Ria, Simi and Steph Santizo; all three use Beauty
overworld graphics. Ria leaves the café. Simi joins after scoring in all three
goals in the separate soccer time trial. Steph joins after receiving the shared
calendar from the hidden FOLLOW/WAIT study. Each then appears here.
Re-enter with all three recruited and a healthy Pokémon, then walk into the
viewing aisle at row seven to trigger the scene. Entering the doorway alone
does not trigger it. Ria, Simi and Steph speak in order, followed by Surya's
ellipsis, cushion shake and escape dialogue. The girls make room; Surya steps
off his gray cushion and walks up to the player before their exchange and battle.
He stands on the cushion at `(8,4)`, rather than below it. The platform's front
edge has counter interaction so he can still be spoken to before the scene.

Persistent flags `0x2A0–0x2AB` track appointments, recruits, scene completion,
victory, visibility and rematches. Item `877` is the appointment slip; existing
item IDs are unchanged. These flags do not overlap Teerth's reserved range.
The mural is raised eight pixels above its previous position.

The cushion animation is generated from the original artwork, shifting only
the cushion left/right and restoring its exact original metatiles afterward.
Movement is routed around the practice cushions and recruited NPCs.
After losing, Surya remains at the meeting tile `(10,6)` and can be challenged again without
replaying recruitment or the confrontation. Badge progression and the TM are
guarded against duplicate awards, including saves with the original gym beaten.
If the bag is full, talking again retries the missing slip/TM.
After winning, book a rematch with the assistant, then talk to Surya.
The battle command explicitly binds Surya's local object ID, including when
started by the coordinate cutscene with no previously selected NPC.
Receptionist calendar/handoff text uses at most two lines per page and closes
the calendar message before the item-receipt message opens.

Ria is the provisional spelling. The source-script test harness exercises
quest completion, partial recruitment, declines, bag-full recovery, no usable
party, battle loss/retry, and scheduled rematches. It is not emulator playtesting.
Completed-scene saves keep their progress. To replay a revised version of
the cutscene, use a save from before that scene completed.

The room follows `med-room/med-ref.jpeg`, using the six supplied sprite sheets:
timber walls and pale wood floor, round red-tree window, wall fountain,
sword rack, bamboo, central meditation platform with incense/cushion/towel,
bonsai bench, six practice cushions, singing bowl and stone lantern.
Furniture blocks movement; aisles and both return tiles remain connected.
The outside background is opaque black.

The interior is now 17×14 tiles. The compact mural and platform are arranged
so the whole tree mural fits in a native 240×160 view from the platform's
front standing tile `(8,6)`. The fountain and adjacent bamboo sit back against
the rear wall, with only their bases occupying the first floor row.
The timber perimeter is a continuous mitered frame rather than stretched
corner-bearing side strips. The smaller 32×56 fountain begins below the
ceiling beam and retains its wall-adjacent basin position.

Rebuild assets (Pillow and NumPy):

```text
python tools/lns/build_meditation_room.py --source PATH_TO_MED_ROOM
python tools/lns/build_surya_cafe.py
python tools/lns/test_meditation_room.py
python tools/lns/test_surya_cafe.py
python tools/lns/test_surya_quest.py
```

Generated map and tileset files are included so normal ROM builds do not need
the original external artwork. Static checks do not replace emulator playtesting.
