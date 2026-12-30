# Simi: The Final Tryout — two-minute time trial

Enter through the café's **lower-left side door** (soccer-ball mat).
The lower-right doorway still leads to the meditation room.

Both minigames unlock only after receiving the appointment slip and revisiting
Surya to hear his **perfect focus** excuse. A slip alone is insufficient.
The soccer room can be explored earlier, but Simi, the ball, scoreboard and
reset button cannot start an attempt. Scripts and native movement/timer code
both enforce this gate; previously earned completion/recruitment is retained.

After unlocking, talk to Simi, or interact with the ball, scoreboard or red
reset button, to start a run. Face the ball and **press A** to push it one tile. The player
steps forward behind it; there is no pulling, Strength/HM or badge requirement.

Push the **same ball into goals 1, 2 and 3 in order within two minutes**.
The ball and player do not relocate after goals one or two. Those goals play
a chime without a dialogue pause. There is no timer or goal-counter HUD.
After one minute, a normal field text box says **"60 seconds left!"** once.
The goals have space behind them, so a ball that scores can be pushed onward.
Benches and cones block movement; the bench background uses the pitch's turf.

Simi introduces Surya's claim that he played varsity soccer but left for
higher-level pursuits. Her entire rules explanation is one two-line page:
**"You've got 2 minutes to score in goals 1, 2, and 3, in that order."**
It is followed by **"Ready to start?"** (YES/NO).
After the approving nod on victory, she reveals that he was dropped after
freshman year and agrees to go bother him. That reveal is not in her opening.

Running out of time automatically restarts the entire attempt at goal one
with two fresh minutes. The red reset button does the same after confirmation.
Leaving/re-entering or loading an in-game save ends the unfinished attempt.
There is no saved partial-goal progress.

Resets use a **normal same-map warp**, not live object teleports. This rebuilds
the camera origin and sprite offsets together, then explicitly follows the
player sprite. A saved player/ball spawn overlap is resolved through the same
safe warp path. The timer uses VBlank elapsed frames, including time in menus;
expiry waits for scripts/menus/movement to finish before starting the reset.
No custom windows, character blocks, VRAM copies or HUD text printers are used
by the timer, avoiding the old overlay's corruption of field graphics.

The notebook contains Surya's unhelpful "Visualize scoring" training plan.
After a successful run, Simi says the player actually follows through and
joins the meditation group if Surya's perfect-focus excuse has been unlocked.
If cleared earlier, talk to her again after that story step.
Existing Simi recruitment/completion remains intact, and completed saves can
replay the trial using the ball/reset button without losing their rewards.

Flags `0x2AC–0x2AE` are legacy round flags; all are set only upon a full win.
`0x2AF` is cleared so the ball stays available for practice. No IDs change.

Rebuild and checks:

```text
python tools/lns/build_surya_tryout.py
python tools/lns/build_surya_cafe.py
python tools/lns/test_surya_tryout.py
python tools/lns/test_surya_quest.py
```

The continuous ordered puzzle is independently solved against the actual
collision map, with a native movement-frame budget below one minute.
Reset/exit reachability is checked for every legal ball position. Native
tests check exact two-minute expiry, the one-shot halfway notice, frame-counter
wrap, completion and ball graphics.
These checks do not replace manual emulator playtesting.
