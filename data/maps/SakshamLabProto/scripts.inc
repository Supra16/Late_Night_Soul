@ Late Night Soul: SAKSHAM LAB prototype, gym 4. LAVARIDGE TOWN's gym door leads here
@ (and the Gym Tester can warp here).
@ One map, four sections from the entrance (bottom) to SAKSHAM (top), split by railings.
@ Each railing has one crate "gate"; solving a section swaps that crate for floor:
@   gate 1 (8,28)  WORDLE terminal              FLAG_LAB_WORDLE_SOLVED
@   gate 2 (12,20) keep all three bottles       FLAG_LAB_BOTTLES_SOLVED
@   gate 3 (7,9)   type ALYSSA at SAKSHAM's door FLAG_LAB_DOOR_OPEN
@ Word scoring and tile buffering live in src/lns_saksham_proto.c.
@ Lines starting with "" are placeholders; the rest are approved (see DIALOGUE.md).

.set LAB_METATILE_FLOOR, 0x2F0

SakshamLabProto_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SakshamLabProto_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SakshamLabProto_OnFrame
	.byte 0

@ SAKSHAM's entrance scene plays once, the moment the player first steps into the lab:
@ he walks down from out of view (7,30) to the player, says his line to their face, then
@ runs back north off screen and is hidden (FLAG_LAB_SAKSHAM_INTRO_GONE). His real
@ battle spot at the top (7,5) is a separate object. The player arrives at (7,37) or
@ (8,37) through LAVARIDGE's gym door, or at (7,36) from the Gym Tester, whose
@ GYM 4: ENTRANCE option resets VAR_LAB_OPENING_PLAYED and the flag to replay it.
SakshamLabProto_OnFrame:
	map_script_2 VAR_LAB_OPENING_PLAYED, 0, SakshamLabProto_EventScript_Opening
	.2byte 0

SakshamLabProto_EventScript_Opening::
	lockall
	setvar VAR_LAB_OPENING_PLAYED, 1
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_ge VAR_0x8005, 37, SakshamLabProto_EventScript_OpeningPlayerStepsIn
	call_if_eq VAR_0x8004, 8, SakshamLabProto_EventScript_OpeningSakshamToColumn8
	applymovement LOCALID_LAB_SAKSHAM_INTRO, SakshamLabProto_Movement_SakshamWalksIn
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox SakshamLabProto_Text_Opening, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAB_SAKSHAM_INTRO, SakshamLabProto_Movement_SakshamRunsOff
	waitmovement 0
	removeobject LOCALID_LAB_SAKSHAM_INTRO
	setflag FLAG_LAB_SAKSHAM_INTRO_GONE
	releaseall
	end

@ From the door mat (row 37), one step in so SAKSHAM can stop right in front.
SakshamLabProto_EventScript_OpeningPlayerStepsIn::
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	return

SakshamLabProto_EventScript_OpeningSakshamToColumn8::
	applymovement LOCALID_LAB_SAKSHAM_INTRO, SakshamLabProto_Movement_SakshamStepRight
	waitmovement 0
	return

SakshamLabProto_Movement_SakshamStepRight:
	walk_right
	step_end

@ Row 30 to row 35, one tile above the player on row 36.
SakshamLabProto_Movement_SakshamWalksIn:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

SakshamLabProto_Movement_SakshamRunsOff:
	face_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

@ setmetatile only changes the loaded map, so redraw every opened gate on each load
@ (the bottle reset warps back into this map).
SakshamLabProto_OnLoad:
	call_if_set FLAG_LAB_WORDLE_SOLVED, SakshamLabProto_EventScript_DrawGate1Open
	call_if_set FLAG_LAB_BOTTLES_SOLVED, SakshamLabProto_EventScript_DrawGate2Open
	call_if_set FLAG_LAB_DOOR_OPEN, SakshamLabProto_EventScript_DrawGate3Open
	end

SakshamLabProto_EventScript_DrawGate1Open::
	setmetatile 8, 28, LAB_METATILE_FLOOR, FALSE
	return

SakshamLabProto_EventScript_DrawGate2Open::
	setmetatile 12, 20, LAB_METATILE_FLOOR, FALSE
	return

SakshamLabProto_EventScript_DrawGate3Open::
	setmetatile 7, 9, LAB_METATILE_FLOOR, FALSE
	return

SakshamLabProto_EventScript_GateSlides::
	msgbox SakshamLabProto_Text_CrateSlides, MSGBOX_DEFAULT
	closemessage
	playse SE_UNLOCK
	special DrawWholeMapView
	waitse
	return

SakshamLabProto_EventScript_WelcomeNote::
	msgbox SakshamLabProto_Text_WelcomeNote, MSGBOX_SIGN
	end

@ ---------------------------------------------------------------- Crates (closed gates)

SakshamLabProto_EventScript_Gate1::
	goto_if_set FLAG_LAB_WORDLE_SOLVED, SakshamLabProto_EventScript_Nothing
	msgbox SakshamLabProto_Text_Gate1, MSGBOX_SIGN
	end

SakshamLabProto_EventScript_Gate2::
	goto_if_set FLAG_LAB_BOTTLES_SOLVED, SakshamLabProto_EventScript_Nothing
	msgbox SakshamLabProto_Text_Gate2, MSGBOX_SIGN
	end

SakshamLabProto_EventScript_Nothing::
	end

@ ---------------------------------------------------------------- RISHI (entrance)
@ The lab's opening trainer. He stands beside the WORDLE terminal facing it, so stepping
@ up to the terminal walks into his sight line. Reuses the never-placed TRAINER_GRUNT_UNUSED.
@ His lines are final (no "").

SakshamLabProto_EventScript_Rishi::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, SakshamLabProto_EventScript_RishiFree
	goto_if_defeated TRAINER_GRUNT_UNUSED, SakshamLabProto_EventScript_RishiRematchDone
	trainerbattle_single TRAINER_GRUNT_UNUSED, SakshamLabProto_Text_RishiIntro, SakshamLabProto_Text_RishiDefeat
	msgbox SakshamLabProto_Text_RishiAfter, MSGBOX_AUTOCLOSE
	release
	end

SakshamLabProto_EventScript_RishiRematchDone:
	msgbox SakshamLabProto_Text_RishiAfter, MSGBOX_AUTOCLOSE
	release
	end

SakshamLabProto_EventScript_RishiFree:
	msgbox SakshamLabProto_Text_RishiFree, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------- Part 1: WORDLE
@ Answer: MENSA. 6 guesses; a guess that isn't 5 letters doesn't count. After 6 misses
@ the counter resets and the player can keep going.

SakshamLabProto_EventScript_Wordle::
	lockall
	goto_if_set FLAG_LAB_WORDLE_SOLVED, SakshamLabProto_EventScript_WordleDone
	msgbox SakshamLabProto_Text_WordleIntro, MSGBOX_DEFAULT
SakshamLabProto_EventScript_WordleAsk:
	buffernumberstring STR_VAR_3, VAR_LAB_WORDLE_GUESSES
	msgbox SakshamLabProto_Text_WordleAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SakshamLabProto_EventScript_TerminalExit
	fadescreen FADE_TO_BLACK
	special EnterCode
	waitstate
	callnative LNS_Lab_WordleGuess
	goto_if_eq VAR_RESULT, 0, SakshamLabProto_EventScript_WordleInvalid
	addvar VAR_LAB_WORDLE_GUESSES, 1
	buffernumberstring STR_VAR_3, VAR_LAB_WORDLE_GUESSES
	msgbox SakshamLabProto_Text_WordleFeedback, MSGBOX_DEFAULT
	goto_if_eq VAR_RESULT, 2, SakshamLabProto_EventScript_WordleSolved
	goto_if_ge VAR_LAB_WORDLE_GUESSES, 6, SakshamLabProto_EventScript_WordleOut
	goto SakshamLabProto_EventScript_WordleAsk

SakshamLabProto_EventScript_WordleInvalid:
	msgbox SakshamLabProto_Text_WordleInvalid, MSGBOX_DEFAULT
	goto SakshamLabProto_EventScript_WordleAsk

SakshamLabProto_EventScript_WordleOut:
	msgbox SakshamLabProto_Text_WordleOut, MSGBOX_DEFAULT
	setvar VAR_LAB_WORDLE_GUESSES, 0
	goto SakshamLabProto_EventScript_WordleAsk

SakshamLabProto_EventScript_WordleSolved:
	playse SE_SUCCESS
	waitse
	setflag FLAG_LAB_WORDLE_SOLVED
	call SakshamLabProto_EventScript_DrawGate1Open
	call SakshamLabProto_EventScript_GateSlides
	releaseall
	end

SakshamLabProto_EventScript_WordleDone:
	msgbox SakshamLabProto_Text_WordleDone, MSGBOX_DEFAULT
	releaseall
	end

SakshamLabProto_EventScript_TerminalExit::
	closemessage
	releaseall
	end

@ ---------------------------------------------------------------- Part 2: bottles
@ SIDDANTH says to toss every bottle. The right answer is to keep all three
@ (SAKSHAM argued against tossing the drinks on the beach house trip, and once dove
@ to catch bottles knocked off a table). Tossing any bottle resets the room.
@ The first time the player crosses row 26 (trigger tiles on every tile but his own),
@ SIDDANTH turns to them and gives his rule; VAR_LAB_SIDDANTH_STOPPED keeps it to once.

SakshamLabProto_EventScript_SiddanthStops::
	lockall
	setvar VAR_LAB_SIDDANTH_STOPPED, 1
	applymovement LOCALID_LAB_SIDDANTH, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LAB_SIDDANTH, Common_Movement_ExclamationMark
	waitmovement 0
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_lt VAR_0x8004, 4, SakshamLabProto_EventScript_PlayerFacesRight
	call_if_gt VAR_0x8004, 4, SakshamLabProto_EventScript_PlayerFacesLeft
	msgbox SakshamLabProto_Text_Siddanth, MSGBOX_DEFAULT
	releaseall
	end

SakshamLabProto_EventScript_PlayerFacesRight::
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	return

SakshamLabProto_EventScript_PlayerFacesLeft::
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	return

SakshamLabProto_EventScript_Siddanth::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, SakshamLabProto_EventScript_SiddanthFree
	goto_if_set FLAG_LAB_BOTTLES_SOLVED, SakshamLabProto_EventScript_SiddanthAfter
	setvar VAR_LAB_SIDDANTH_STOPPED, 1
	msgbox SakshamLabProto_Text_Siddanth, MSGBOX_DEFAULT
	release
	end

SakshamLabProto_EventScript_SiddanthFree:
	msgbox SakshamLabProto_Text_SiddanthFree, MSGBOX_DEFAULT
	release
	end

SakshamLabProto_EventScript_SiddanthAfter:
	msgbox SakshamLabProto_Text_SiddanthAfter, MSGBOX_DEFAULT
	release
	end

SakshamLabProto_EventScript_StickyNote::
	msgbox SakshamLabProto_Text_StickyNote, MSGBOX_SIGN
	end

SakshamLabProto_EventScript_Bottle1::
	lock
	msgbox SakshamLabProto_Text_BottleTossIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SakshamLabProto_EventScript_BottleTossed
	setflag FLAG_LAB_BOTTLE_1_KEPT
	removeobject LOCALID_LAB_BOTTLE_1
	msgbox SakshamLabProto_Text_BottleKept, MSGBOX_DEFAULT
	goto SakshamLabProto_EventScript_CheckBottles

SakshamLabProto_EventScript_Bottle2::
	lock
	msgbox SakshamLabProto_Text_BottleTossIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SakshamLabProto_EventScript_BottleTossed
	setflag FLAG_LAB_BOTTLE_2_KEPT
	removeobject LOCALID_LAB_BOTTLE_2
	msgbox SakshamLabProto_Text_BottleKept, MSGBOX_DEFAULT
	goto SakshamLabProto_EventScript_CheckBottles

@ The one on the table edge flips the question: diving for it keeps it.
SakshamLabProto_EventScript_Bottle3::
	lock
	msgbox SakshamLabProto_Text_BottleTeeters, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SakshamLabProto_EventScript_BottleSmashed
	setflag FLAG_LAB_BOTTLE_3_KEPT
	removeobject LOCALID_LAB_BOTTLE_3
	msgbox SakshamLabProto_Text_BottleCaught, MSGBOX_DEFAULT
	goto SakshamLabProto_EventScript_CheckBottles

SakshamLabProto_EventScript_CheckBottles:
	goto_if_unset FLAG_LAB_BOTTLE_1_KEPT, SakshamLabProto_EventScript_BottlesNotDone
	goto_if_unset FLAG_LAB_BOTTLE_2_KEPT, SakshamLabProto_EventScript_BottlesNotDone
	goto_if_unset FLAG_LAB_BOTTLE_3_KEPT, SakshamLabProto_EventScript_BottlesNotDone
	setflag FLAG_LAB_BOTTLES_SOLVED
	msgbox SakshamLabProto_Text_BottlesAllKept, MSGBOX_DEFAULT
	call SakshamLabProto_EventScript_DrawGate2Open
	call SakshamLabProto_EventScript_GateSlides
	release
	end

SakshamLabProto_EventScript_BottlesNotDone:
	release
	end

SakshamLabProto_EventScript_BottleTossed:
	playse SE_BALL_THROW
	msgbox SakshamLabProto_Text_BottleTossed, MSGBOX_DEFAULT
	goto SakshamLabProto_EventScript_BottleReset

SakshamLabProto_EventScript_BottleSmashed:
	playse SE_BREAKABLE_DOOR
	msgbox SakshamLabProto_Text_BottleSmashed, MSGBOX_DEFAULT
SakshamLabProto_EventScript_BottleReset:
	msgbox SakshamLabProto_Text_BottleReset, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_LAB_BOTTLE_1_KEPT
	clearflag FLAG_LAB_BOTTLE_2_KEPT
	clearflag FLAG_LAB_BOTTLE_3_KEPT
	playse SE_WARP_IN
	@ Just inside gate 1; the reload brings every bottle back.
	warp MAP_SAKSHAM_LAB_PROTO, 8, 27
	waitstate
	release
	end

@ ---------------------------------------------------------------- ALYSSA and NICOLE
@ Both think SAKSHAM asked them to play WORD HUNT. The last fight before SAKSHAM: they
@ stand just inside his door, on either side of (7,8), facing each other; stepping
@ through the door onto that tile starts a double battle against both. Their AI attacks each other instead of the player
@ (LNS_GetInfightingTarget in src/lns_trainer_custom.c). Never-placed trainer slots:
@ ALYSSA is TRAINER_CINDY_2, NICOLE is TRAINER_KAYLEE.

SakshamLabProto_EventScript_DuoTrigger::
	lockall
	call SakshamLabProto_EventScript_DuoBattle
	releaseall
	end

SakshamLabProto_EventScript_Alyssa::
	lock
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, SakshamLabProto_EventScript_AlyssaFree
	goto_if_ne VAR_LAB_DUO_BEATEN, 0, SakshamLabProto_EventScript_AlyssaAfter
	call SakshamLabProto_EventScript_DuoBattle
	release
	end

SakshamLabProto_EventScript_AlyssaAfter:
	faceplayer
	msgbox SakshamLabProto_Text_AlyssaDefeat, MSGBOX_DEFAULT
	release
	end

SakshamLabProto_EventScript_AlyssaFree:
	faceplayer
	msgbox SakshamLabProto_Text_AlyssaFree, MSGBOX_DEFAULT
	release
	end

SakshamLabProto_EventScript_Nicole::
	lock
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, SakshamLabProto_EventScript_NicoleFree
	goto_if_ne VAR_LAB_DUO_BEATEN, 0, SakshamLabProto_EventScript_NicoleAfter
	call SakshamLabProto_EventScript_DuoBattle
	release
	end

SakshamLabProto_EventScript_NicoleAfter:
	faceplayer
	msgbox SakshamLabProto_Text_NicoleDefeat, MSGBOX_DEFAULT
	release
	end

SakshamLabProto_EventScript_NicoleFree:
	faceplayer
	msgbox SakshamLabProto_Text_NicoleFree, MSGBOX_DEFAULT
	release
	end

SakshamLabProto_EventScript_DuoBattle:
	msgbox SakshamLabProto_Text_DuoIntro, MSGBOX_DEFAULT
	@ The battle setup moves the "last talked" object; a step trigger has none, so
	@ point it at ALYSSA.
	setvar VAR_LAST_TALKED, LOCALID_LAB_ALYSSA
	trainerbattle_two_trainers TRAINER_CINDY_2, SakshamLabProto_Text_AlyssaDefeat, TRAINER_KAYLEE, SakshamLabProto_Text_NicoleDefeat
	setvar VAR_LAB_DUO_BEATEN, 1
	return

@ ---------------------------------------------------------------- Part 3: chess tiles
@ Battle a chess piece, win a two-letter tile (gym 2 flipped). The tiles are the
@ trainers' own defeated flags: ROOK SL, BISHOP AY, KNIGHT AS. No tile is an in-order
@ chunk of the word; the six letters rearranged spell ALYSSA. Their class is ROBOT. Each piece walks like its chess
@ piece (MOVEMENT_TYPE_LNS_CHESS_*). They are SAKSHAM's robots, in never-placed trainer
@ slots: ROOK is TRAINER_TERRY, BISHOP TRAINER_LUCAS_2, KNIGHT TRAINER_MIKE_1.

@ Once SAKSHAM is beaten the chess robots shut down like the town bots.
SakshamLabProto_EventScript_RobotOff:
	msgbox SakshamLabProto_Text_RobotOff, MSGBOX_DEFAULT
	end

SakshamLabProto_EventScript_Rook::
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, SakshamLabProto_EventScript_RobotOff
	trainerbattle_single TRAINER_TERRY, SakshamLabProto_Text_RookIntro, SakshamLabProto_Text_RookDefeat, SakshamLabProto_EventScript_RookTile
	msgbox SakshamLabProto_Text_RookDefeat, MSGBOX_AUTOCLOSE
	end

SakshamLabProto_EventScript_RookTile::
	bufferstring STR_VAR_2, SakshamLabProto_Text_TileSL
	goto SakshamLabProto_EventScript_GotTile

SakshamLabProto_EventScript_Bishop::
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, SakshamLabProto_EventScript_RobotOff
	trainerbattle_single TRAINER_LUCAS_2, SakshamLabProto_Text_BishopIntro, SakshamLabProto_Text_BishopDefeat, SakshamLabProto_EventScript_BishopTile
	msgbox SakshamLabProto_Text_BishopDefeat, MSGBOX_AUTOCLOSE
	end

SakshamLabProto_EventScript_BishopTile::
	bufferstring STR_VAR_2, SakshamLabProto_Text_TileAY
	goto SakshamLabProto_EventScript_GotTile

SakshamLabProto_EventScript_Knight::
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, SakshamLabProto_EventScript_RobotOff
	trainerbattle_single TRAINER_MIKE_1, SakshamLabProto_Text_KnightIntro, SakshamLabProto_Text_KnightDefeat, SakshamLabProto_EventScript_KnightTile
	msgbox SakshamLabProto_Text_KnightDefeat, MSGBOX_AUTOCLOSE
	end

SakshamLabProto_EventScript_KnightTile::
	bufferstring STR_VAR_2, SakshamLabProto_Text_TileAS
	goto SakshamLabProto_EventScript_GotTile

SakshamLabProto_EventScript_GotTile:
	playfanfare MUS_OBTAIN_ITEM
	message SakshamLabProto_Text_GotTile
	waitmessage
	waitfanfare
	waitbuttonpress
	callnative LNS_Lab_BufferTiles
	msgbox SakshamLabProto_Text_TilesSoFar, MSGBOX_DEFAULT
	release
	end

SakshamLabProto_EventScript_TileBoard::
	lockall
	callnative LNS_Lab_BufferTiles
	msgbox SakshamLabProto_Text_TileBoard, MSGBOX_DEFAULT
	releaseall
	end

@ SAKSHAM's door: type the word the tiles spell (ALYSSA). Wrong sounds the alarm; retry freely.
SakshamLabProto_EventScript_Door::
	lockall
	goto_if_set FLAG_LAB_DOOR_OPEN, SakshamLabProto_EventScript_DoorIsOpen
	callnative LNS_Lab_BufferTiles
	msgbox SakshamLabProto_Text_DoorKeypad, MSGBOX_DEFAULT
SakshamLabProto_EventScript_DoorAsk:
	msgbox SakshamLabProto_Text_DoorAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SakshamLabProto_EventScript_TerminalExit
	fadescreen FADE_TO_BLACK
	special EnterCode
	waitstate
	callnative LNS_Lab_CheckDoorWord
	goto_if_eq VAR_RESULT, TRUE, SakshamLabProto_EventScript_DoorRight
	playse SE_FAILURE
	msgbox SakshamLabProto_Text_DoorWrong, MSGBOX_DEFAULT
	goto SakshamLabProto_EventScript_DoorAsk

SakshamLabProto_EventScript_DoorRight:
	playse SE_SUCCESS
	setflag FLAG_LAB_DOOR_OPEN
	msgbox SakshamLabProto_Text_DoorRight, MSGBOX_DEFAULT
	closemessage
	call SakshamLabProto_EventScript_DrawGate3Open
	playse SE_UNLOCK
	special DrawWholeMapView
	waitse
	releaseall
	end

SakshamLabProto_EventScript_DoorIsOpen:
	msgbox SakshamLabProto_Text_DoorIsOpen, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- Part 4: SAKSHAM
@ SAKSHAM is gym 4's leader, in Flannery's slot (TRAINER_FLANNERY_1). No badge yet.
@ Unlike the lab's test trainers, he always fields his full six-Pokémon team,
@ ending with ROTOM SAKSHAM, whose send-out line lives in the battle scripts.

SakshamLabProto_EventScript_Saksham::
	trainerbattle_single TRAINER_FLANNERY_1, SakshamLabProto_Text_SakshamIntro, SakshamLabProto_Text_SakshamDefeat, SakshamLabProto_EventScript_SakshamDefeated
	goto SakshamLabProto_EventScript_ProtoOver

SakshamLabProto_EventScript_SakshamDefeated::
	setvar VAR_LAB_SAKSHAM_DEFEATED, 1
	msgbox SakshamLabProto_Text_SakshamAfter, MSGBOX_DEFAULT
	msgbox SakshamLabProto_Text_SakshamPlayerBond, MSGBOX_DEFAULT
	msgbox SakshamLabProto_Text_SakshamAI, MSGBOX_DEFAULT
	msgbox SakshamLabProto_Text_SakshamClaudeMax, MSGBOX_DEFAULT
	msgbox SakshamLabProto_Text_SakshamGallery, MSGBOX_DEFAULT
SakshamLabProto_EventScript_ProtoOver:
	msgbox SakshamLabProto_Text_ProtoOver, MSGBOX_DEFAULT
	msgbox SakshamLabProto_Text_WarpHome, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SakshamLabProto_EventScript_StayHere
	closemessage
	playse SE_WARP_IN
	warp MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 7, 2
	waitstate
	release
	end

SakshamLabProto_EventScript_StayHere:
	release
	end

@ ---------------------------------------------------------------- Text

SakshamLabProto_Text_Opening:
	.string "SAKSHAM: Statistically defending,\n"
	.string "my PAWNS will beat you first.$"

SakshamLabProto_Text_CrateSlides:
	.string "ACCESS GRANTED.\n"
	.string "The crate slides aside.$"

SakshamLabProto_Text_WelcomeNote:
	.string "A note on the table:\p"
	.string "WELCOME TO MY LAB.\n"
	.string "Crack every terminal. - SAKSHAM$"

SakshamLabProto_Text_Gate1:
	.string "A crate blocks the way.\n"
	.string "The WORDLE terminal moves it.$"

SakshamLabProto_Text_Gate2:
	.string "A crate blocks the way.\n"
	.string "Sort out the bottles first.$"

SakshamLabProto_Text_RishiIntro:
	.string "NPC VEMIREDDY: SAKSHAM exiled\n"
	.string "me from the QUANTUM\l"
	.string "COMPUTING CLUB!\p"
	.string "Now I'm in a superposition:\n"
	.string "bitter AND battle-ready!$"

SakshamLabProto_Text_RishiDefeat:
	.string "NPC VEMIREDDY: Double dipped.\n"
	.string "First by SAKSHAM, now by you.$"

SakshamLabProto_Text_RishiAfter:
	.string "NPC VEMIREDDY: I still have\n"
	.string "my 1600.$"

SakshamLabProto_Text_RishiFree:
	.string "NPC VEMIREDDY: SAKSHAM cancelled\n"
	.string "his Claude Max. I heard him.\p"
	.string "No more agents across town.\n"
	.string "My life's harder now. But I'm\l"
	.string "talking to a person again.\p"
	.string "Bitter and human. I'll take it.$"

SakshamLabProto_Text_WordleIntro:
	.string "WORDLE.EXE: Guess the\n"
	.string "5-letter word in 6 tries.\p"
	.string "GREEN + means right spot.\n"
	.string "BLUE ? means wrong spot.\p"
	.string "- means not in the word.$"

SakshamLabProto_Text_WordleAsk:
	.string "Guesses used: {STR_VAR_3}/6.\n"
	.string "Type a guess?$"

SakshamLabProto_Text_WordleInvalid:
	.string "ERROR: A guess needs\n"
	.string "exactly 5 letters.$"

SakshamLabProto_Text_WordleFeedback:
	.string "GUESS {STR_VAR_3}/6:\n"
	.string "{STR_VAR_1}$"

SakshamLabProto_Text_WordleOut:
	.string "Out of guesses!\n"
	.string "WORDLE.EXE reboots…$"

SakshamLabProto_Text_WordleDone:
	.string "WORDLE.EXE: Solved.\n"
	.string "The word was MENSA.$"

SakshamLabProto_Text_Siddanth:
	.string "SKITTISH SIDDANTH: Cops traced\n"
	.string "us from EATONTOWN.\l"
	.string "They're onto us!\p"
	.string "Toss every bottle in the bin!$"

SakshamLabProto_Text_SiddanthAfter:
	.string "SKITTISH SIDDANTH: You kept them\n"
	.string "all? SAKSHAM approves, I guess.$"

SakshamLabProto_Text_SiddanthFree:
	.string "SKITTISH SIDDANTH: The agents\n"
	.string "are gone. All of them.\p"
	.string "If the cops come now, that's\n"
	.string "just my problem to worry about\l"
	.string "myself. Feels… honest.\p"
	.string "Still toss nothing. But now\n"
	.string "it's my call.$"

SakshamLabProto_Text_StickyNote:
	.string "A sticky note:\n"
	.string "NEVER WASTE A DRINK. - S$"

SakshamLabProto_Text_BottleTossIt:
	.string "A sealed bottle. Council rule\n"
	.string "says to toss it.\p"
	.string "Toss it in the bin?$"

SakshamLabProto_Text_BottleKept:
	.string "{PLAYER} kept the bottle.$"

SakshamLabProto_Text_BottleTeeters:
	.string "A bottle teeters on the edge\n"
	.string "of the table imported from\l"
	.string "the POCONOS!\p"
	.string "Dive for it?$"

SakshamLabProto_Text_BottleCaught:
	.string "{PLAYER} dove and caught it!$"

SakshamLabProto_Text_BottleTossed:
	.string "{PLAYER} tossed the bottle\n"
	.string "in the bin.$"

SakshamLabProto_Text_BottleSmashed:
	.string "CRASH! It shattered on\n"
	.string "the floor.$"

SakshamLabProto_Text_BottleReset:
	.string "SAKSHAM (intercom): You WASTED\n"
	.string "it?! Put it in the SPLITWISE!\p"
	.string "Every bottle is back where\n"
	.string "it started.$"

SakshamLabProto_Text_BottlesAllKept:
	.string "SAKSHAM (intercom): You\n"
	.string "kept every bottle? Respect.$"

SakshamLabProto_Text_TileSL:
	.string "SL$"

SakshamLabProto_Text_TileAY:
	.string "AY$"

SakshamLabProto_Text_RobotOff:
	.string "POWERED OFF$"

SakshamLabProto_Text_TileAS:
	.string "AS$"

SakshamLabProto_Text_GotTile:
	.string "{PLAYER} won a tile:\n"
	.string "{STR_VAR_2}!$"

SakshamLabProto_Text_TilesSoFar:
	.string "TILES: {STR_VAR_1}$"

SakshamLabProto_Text_TileBoard:
	.string "TILE BOARD: Beat the ROOK,\n"
	.string "BISHOP and KNIGHT for tiles.\p"
	.string "TILES: {STR_VAR_1}$"

SakshamLabProto_Text_DuoIntro:
	.string "ALYSSA: SAKSHAM asked ME to\n"
	.string "play WORD HUNT.\p"
	.string "NICOLE: Funny. He asked ME.\p"
	.string "ALYSSA: He put his heart in\n"
	.string "the SPLITWISE. Split between us.\p"
	.string "NICOLE: Time to SETTLE UP.\p"
	.string "ALYSSA: Fine, let's DUKE it out!$"

SakshamLabProto_Text_AlyssaDefeat:
	.string "ALYSSA: Goodbye! I'm transferring\n"
	.string "to NYU!$"

@ Both trainers' lines show on the battle screen at the end of a two-trainer battle.
SakshamLabProto_Text_NicoleDefeat:
	.string "NICOLE: He was going to let\n"
	.string "me win anyway.$"

SakshamLabProto_Text_AlyssaFree:
	.string "ALYSSA: He asked us both to\n"
	.string "play WORD HUNT. Classic.\p"
	.string "No agents now. I have to\n"
	.string "actually call NICOLE myself.\p"
	.string "Annoying. And weirdly nice.\n"
	.string "I'll take it.$"

SakshamLabProto_Text_NicoleFree:
	.string "NICOLE: No more SPLITWISE\n"
	.string "for our friendship.\p"
	.string "If we argue, it's face to\n"
	.string "face now. Harder. Better.\p"
	.string "SETTLE UP in person.$"

SakshamLabProto_Text_RookIntro:
	.string "ROOK: SAKSHAM only talks to girls\n"
	.string "when it's about WORD HUNT.$"

SakshamLabProto_Text_RookDefeat:
	.string "ROOK: SAKSHAM pays for YOUTUBE\n"
	.string "MUSIC. On purpose.$"

SakshamLabProto_Text_BishopIntro:
	.string "BISHOP: I only charge\n"
	.string "diagonally. SAKSHAM only\l"
	.string "charges in the paint.$"

SakshamLabProto_Text_BishopDefeat:
	.string "BISHOP: Error 404.\p"
	.string "Your tiles spell a name.\n"
	.string "Type it at his door.$"

SakshamLabProto_Text_KnightIntro:
	.string "KNIGHT: SAKSHAM made me his\n"
	.string "wingman. I can't talk to girls\l"
	.string "either.$"

SakshamLabProto_Text_KnightDefeat:
	.string "KNIGHT: SAKSHAM coded me to\n"
	.string "move in L's. Fitting.$"

SakshamLabProto_Text_DoorKeypad:
	.string "SAKSHAM'S DOOR: The keypad wants\n"
	.string "a 6-letter word.\p"
	.string "TILES: {STR_VAR_1}$"

SakshamLabProto_Text_DoorAsk:
	.string "Enter the word?$"

SakshamLabProto_Text_DoorWrong:
	.string "WRONG WORD! The alarm\n"
	.string "blares: BWEEP! BWEEP!$"

SakshamLabProto_Text_DoorRight:
	.string "ACCESS GRANTED.\n"
	.string "SAKSHAM's door slides open.$"

SakshamLabProto_Text_DoorIsOpen:
	.string "SAKSHAM's door is open.$"

SakshamLabProto_Text_SakshamIntro:
	.string "SAKSHAM: …You're wet, I see.\p"
	.string "Don't be scared. Statistically\n"
	.string "you could never win.$"

SakshamLabProto_Text_SakshamDefeat:
	.string "Checkmate… for me.$"

SakshamLabProto_Text_SakshamAfter:
	.string "SAKSHAM: No… No, no, no.\n"
	.string "That shouldn't be possible.\p"
	.string "I had AI optimally train and\n"
	.string "maximize my whole team.\p"
	.string "Every stat. Every move.\n"
	.string "Every turn was calculated.\p"
	.string "It was supposed to be\n"
	.string "unbeatable!\p"
	.string "What agents are you running?!\n"
	.string "What's your setup?!\p"
	.string "Please, you have to tell me.\n"
	.string "I'm begging you!$"

SakshamLabProto_Text_SakshamPlayerBond:
	.string "{PLAYER}: There's no setup.\n"
	.string "No agents. No prompts.\p"
	.string "It's just me and my POKéMON.\p"
	.string "We trained together. We fought\n"
	.string "together. We trust each other.\p"
	.string "Their bond with me gave us the\n"
	.string "strength to reach our goals.$"

SakshamLabProto_Text_SakshamAI:
	.string "SAKSHAM: A bond…\n"
	.string "No setup… No context window…\p"
	.string "Maybe I overestimated AI.\p"
	.string "I thought enough compute could\n"
	.string "solve anything.\p"
	.string "But there's no substitute for\n"
	.string "human connections. Is there?$"

SakshamLabProto_Text_SakshamClaudeMax:
	.string "SAKSHAM: Every agent in town\n"
	.string "runs on my Claude Max\l"
	.string "subscription.\p"
	.string "I'm cancelling it. Today.\p"
	.string "Lavaridge can talk to each\n"
	.string "other again. Human to human.$"

SakshamLabProto_Text_SakshamGallery:
	.string "SAKSHAM: Before you go…\n"
	.string "THE GALLERY approached me too.\p"
	.string "They offered me a 100-dollar\n"
	.string "bribe to look the other way.\p"
	.string "I refused. I automate everything\n"
	.string "else.\p"
	.string "But I don't sell out\n"
	.string "my friends.\p"
	.string "The admin was named SAI.\n"
	.string "She mentioned a group benefactor.\p"
	.string "That's all I know.\p"
	.string "Whoever they are, they're\n"
	.string "coming for all of us.$"

SakshamLabProto_Text_ProtoOver:
	.string "This is the end of the\n"
	.string "SAKSHAM LAB prototype.$"

SakshamLabProto_Text_WarpHome:
	.string "Warp back to your bedroom?$"
