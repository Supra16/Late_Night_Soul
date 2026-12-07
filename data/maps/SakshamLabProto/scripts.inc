@ Late Night Soul: SAKSHAM LAB prototype (throwaway spike, reached from the Gym Tester).
@ One map, five sections from the entrance (bottom) to SAKSHAM (top), split by railings.
@ Each railing has one crate "gate"; solving a section swaps that crate for floor:
@   gate 1 (8,34)  WORDLE terminal              FLAG_LAB_WORDLE_SOLVED
@   gate 2 (3,28)  WORD HUNT terminal           FLAG_LAB_WORDHUNT_SOLVED
@   gate 3 (12,20) keep all three bottles       FLAG_LAB_BOTTLES_SOLVED
@   gate 4 (7,9)   type CHESS at SAKSHAM's door FLAG_LAB_DOOR_OPEN
@ Word scoring and letter buffering live in src/lns_saksham_proto.c.
@ Every line here is a placeholder, so every message starts with "(TBD) ".

.set LAB_METATILE_FLOOR, 0x2F0

SakshamLabProto_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SakshamLabProto_OnLoad
	.byte 0

@ setmetatile only changes the loaded map, so redraw every opened gate on each load
@ (the bottle reset warps back into this map).
SakshamLabProto_OnLoad:
	call_if_set FLAG_LAB_WORDLE_SOLVED, SakshamLabProto_EventScript_DrawGate1Open
	call_if_set FLAG_LAB_WORDHUNT_SOLVED, SakshamLabProto_EventScript_DrawGate2Open
	call_if_set FLAG_LAB_BOTTLES_SOLVED, SakshamLabProto_EventScript_DrawGate3Open
	call_if_set FLAG_LAB_DOOR_OPEN, SakshamLabProto_EventScript_DrawGate4Open
	end

SakshamLabProto_EventScript_DrawGate1Open::
	setmetatile 8, 34, LAB_METATILE_FLOOR, FALSE
	return

SakshamLabProto_EventScript_DrawGate2Open::
	setmetatile 3, 28, LAB_METATILE_FLOOR, FALSE
	return

SakshamLabProto_EventScript_DrawGate3Open::
	setmetatile 12, 20, LAB_METATILE_FLOOR, FALSE
	return

SakshamLabProto_EventScript_DrawGate4Open::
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
	goto_if_set FLAG_LAB_WORDHUNT_SOLVED, SakshamLabProto_EventScript_Nothing
	msgbox SakshamLabProto_Text_Gate2, MSGBOX_SIGN
	end

SakshamLabProto_EventScript_Gate3::
	goto_if_set FLAG_LAB_BOTTLES_SOLVED, SakshamLabProto_EventScript_Nothing
	msgbox SakshamLabProto_Text_Gate3, MSGBOX_SIGN
	end

SakshamLabProto_EventScript_Nothing::
	end

@ ---------------------------------------------------------------- Part 1: WORDLE
@ Answer: BLITZ. 6 guesses; a guess that isn't 5 letters doesn't count. After 6 misses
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

@ ---------------------------------------------------------------- Part 2: WORD HUNT
@ Grid (shown in a small window while the terminal is open):
@   K N I G
@   R O H T
@   O O K S
@   P A W N
@ Find 4 of the words listed in src/lns_saksham_proto.c (4+ letters, touching tiles,
@ diagonals allowed, no tile twice). Found words are a bitmask, so repeats don't count.

SakshamLabProto_EventScript_WordHunt::
	lockall
	goto_if_set FLAG_LAB_WORDHUNT_SOLVED, SakshamLabProto_EventScript_WordHuntDone
	callnative LNS_Lab_ShowWordHuntGrid
	msgbox SakshamLabProto_Text_WordHuntIntro, MSGBOX_DEFAULT
SakshamLabProto_EventScript_WordHuntAsk:
	callnative LNS_Lab_ShowWordHuntGrid
	callnative LNS_Lab_WordHuntCount
	buffernumberstring STR_VAR_1, VAR_0x8005
	msgbox SakshamLabProto_Text_WordHuntAsk, MSGBOX_YESNO
	callnative LNS_Lab_HideWordHuntGrid
	goto_if_eq VAR_RESULT, NO, SakshamLabProto_EventScript_TerminalExit
	fadescreen FADE_TO_BLACK
	special EnterCode
	waitstate
	callnative LNS_Lab_WordHuntCheck
	call_if_eq VAR_RESULT, 0, SakshamLabProto_EventScript_WordHuntNotOnList
	call_if_eq VAR_RESULT, 1, SakshamLabProto_EventScript_WordHuntNewWord
	call_if_eq VAR_RESULT, 2, SakshamLabProto_EventScript_WordHuntRepeat
	call_if_eq VAR_RESULT, 3, SakshamLabProto_EventScript_WordHuntTooShort
	goto_if_ge VAR_0x8005, 4, SakshamLabProto_EventScript_WordHuntSolved
	goto SakshamLabProto_EventScript_WordHuntAsk

SakshamLabProto_EventScript_WordHuntNotOnList:
	msgbox SakshamLabProto_Text_WordHuntNotOnList, MSGBOX_DEFAULT
	return

SakshamLabProto_EventScript_WordHuntNewWord:
	playse SE_SUCCESS
	msgbox SakshamLabProto_Text_WordHuntNewWord, MSGBOX_DEFAULT
	return

SakshamLabProto_EventScript_WordHuntRepeat:
	msgbox SakshamLabProto_Text_WordHuntRepeat, MSGBOX_DEFAULT
	return

SakshamLabProto_EventScript_WordHuntTooShort:
	msgbox SakshamLabProto_Text_WordHuntTooShort, MSGBOX_DEFAULT
	return

SakshamLabProto_EventScript_WordHuntSolved:
	setflag FLAG_LAB_WORDHUNT_SOLVED
	msgbox SakshamLabProto_Text_WordHuntSolved, MSGBOX_DEFAULT
	call SakshamLabProto_EventScript_DrawGate2Open
	call SakshamLabProto_EventScript_GateSlides
	releaseall
	end

SakshamLabProto_EventScript_WordHuntDone:
	msgbox SakshamLabProto_Text_WordHuntDone, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- Part 3: bottles
@ The LAB AIDE says to toss every bottle. The right answer is to keep all three
@ (SAKSHAM argued against tossing the drinks on the beach house trip, and once dove
@ to catch bottles knocked off a table). Tossing any bottle resets the room.

SakshamLabProto_EventScript_LabAide::
	lock
	faceplayer
	goto_if_set FLAG_LAB_BOTTLES_SOLVED, SakshamLabProto_EventScript_LabAideAfter
	msgbox SakshamLabProto_Text_LabAide, MSGBOX_DEFAULT
	release
	end

SakshamLabProto_EventScript_LabAideAfter:
	msgbox SakshamLabProto_Text_LabAideAfter, MSGBOX_DEFAULT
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
	call SakshamLabProto_EventScript_DrawGate3Open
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
	@ Just inside gate 2; the reload brings every bottle back.
	warp MAP_SAKSHAM_LAB_PROTO, 3, 27
	waitstate
	release
	end

@ ---------------------------------------------------------------- Part 4: letter tiles
@ Battle a trainer, win a letter tile (gym 2 flipped). The tiles are the trainers' own
@ defeated flags. In trainer order they read S E C S H: CHESS, scrambled.
@ Reused Mauville Gym trainers, with their own parties.

SakshamLabProto_EventScript_Trainer1::
	trainerbattle_single TRAINER_KIRK, SakshamLabProto_Text_Trainer1Intro, SakshamLabProto_Text_Trainer1Defeat, SakshamLabProto_EventScript_Tile1
	msgbox SakshamLabProto_Text_Trainer1After, MSGBOX_AUTOCLOSE
	end

SakshamLabProto_EventScript_Tile1::
	bufferstring STR_VAR_2, SakshamLabProto_Text_LetterS
	goto SakshamLabProto_EventScript_GotTile

SakshamLabProto_EventScript_Trainer2::
	trainerbattle_single TRAINER_SHAWN, SakshamLabProto_Text_Trainer2Intro, SakshamLabProto_Text_Trainer2Defeat, SakshamLabProto_EventScript_Tile2
	msgbox SakshamLabProto_Text_Trainer2After, MSGBOX_AUTOCLOSE
	end

SakshamLabProto_EventScript_Tile2::
	bufferstring STR_VAR_2, SakshamLabProto_Text_LetterE
	goto SakshamLabProto_EventScript_GotTile

SakshamLabProto_EventScript_Trainer3::
	trainerbattle_single TRAINER_BEN, SakshamLabProto_Text_Trainer3Intro, SakshamLabProto_Text_Trainer3Defeat, SakshamLabProto_EventScript_Tile3
	msgbox SakshamLabProto_Text_Trainer3After, MSGBOX_AUTOCLOSE
	end

SakshamLabProto_EventScript_Tile3::
	bufferstring STR_VAR_2, SakshamLabProto_Text_LetterC
	goto SakshamLabProto_EventScript_GotTile

SakshamLabProto_EventScript_Trainer4::
	trainerbattle_single TRAINER_VIVIAN, SakshamLabProto_Text_Trainer4Intro, SakshamLabProto_Text_Trainer4Defeat, SakshamLabProto_EventScript_Tile4
	msgbox SakshamLabProto_Text_Trainer4After, MSGBOX_AUTOCLOSE
	end

SakshamLabProto_EventScript_Tile4::
	bufferstring STR_VAR_2, SakshamLabProto_Text_LetterS
	goto SakshamLabProto_EventScript_GotTile

SakshamLabProto_EventScript_Trainer5::
	trainerbattle_single TRAINER_ANGELO, SakshamLabProto_Text_Trainer5Intro, SakshamLabProto_Text_Trainer5Defeat, SakshamLabProto_EventScript_Tile5
	msgbox SakshamLabProto_Text_Trainer5After, MSGBOX_AUTOCLOSE
	end

SakshamLabProto_EventScript_Tile5::
	bufferstring STR_VAR_2, SakshamLabProto_Text_LetterH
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

@ SAKSHAM's door: type the word the tiles spell. Wrong sounds the alarm; retry freely.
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
	call SakshamLabProto_EventScript_DrawGate4Open
	playse SE_UNLOCK
	special DrawWholeMapView
	waitse
	releaseall
	end

SakshamLabProto_EventScript_DoorIsOpen:
	msgbox SakshamLabProto_Text_DoorIsOpen, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------- Part 5: SAKSHAM
@ Placeholder battle: Wattson's leader slot and party. No badge.

SakshamLabProto_EventScript_Saksham::
	trainerbattle_single TRAINER_WATTSON_1, SakshamLabProto_Text_SakshamIntro, SakshamLabProto_Text_SakshamDefeat, SakshamLabProto_EventScript_SakshamDefeated
	goto SakshamLabProto_EventScript_ProtoOver

SakshamLabProto_EventScript_SakshamDefeated::
	msgbox SakshamLabProto_Text_SakshamAfter, MSGBOX_DEFAULT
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

SakshamLabProto_Text_CrateSlides:
	.string "(TBD) ACCESS GRANTED.\n"
	.string "The crate slides aside.$"

SakshamLabProto_Text_WelcomeNote:
	.string "(TBD) A note on the table:\p"
	.string "WELCOME TO MY LAB.\n"
	.string "Crack every terminal. -SAKSHAM$"

SakshamLabProto_Text_Gate1:
	.string "(TBD) A crate blocks the way.\n"
	.string "The WORDLE terminal moves it.$"

SakshamLabProto_Text_Gate2:
	.string "(TBD) A crate blocks the way.\n"
	.string "Beat WORD HUNT to move it.$"

SakshamLabProto_Text_Gate3:
	.string "(TBD) A crate blocks the way.\n"
	.string "Sort out the bottles first.$"

SakshamLabProto_Text_WordleIntro:
	.string "(TBD) WORDLE.EXE: Guess the\n"
	.string "5-letter word in 6 tries.\p"
	.string "GREEN + means right spot.\n"
	.string "BLUE ? means wrong spot.\p"
	.string "- means not in the word.$"

SakshamLabProto_Text_WordleAsk:
	.string "(TBD) Guesses used: {STR_VAR_3}/6.\n"
	.string "Type a guess?$"

SakshamLabProto_Text_WordleInvalid:
	.string "(TBD) ERROR: A guess needs\n"
	.string "exactly 5 letters.$"

SakshamLabProto_Text_WordleFeedback:
	.string "(TBD) GUESS {STR_VAR_3}/6:\n"
	.string "{STR_VAR_1}$"

SakshamLabProto_Text_WordleOut:
	.string "(TBD) Out of guesses!\n"
	.string "WORDLE.EXE reboots…$"

SakshamLabProto_Text_WordleDone:
	.string "(TBD) WORDLE.EXE: Solved.\n"
	.string "The word was BLITZ.$"

SakshamLabProto_Text_WordHuntIntro:
	.string "(TBD) WORD HUNT: Find words in\n"
	.string "the grid. Tiles must touch,\l"
	.string "diagonals count.\p"
	.string "No tile twice. 4+ letters.\n"
	.string "Find 4 words to pass.\p"
	.string "K  N  I  G\n"
	.string "R  O  H  T\p"
	.string "O  O  K  S\n"
	.string "P  A  W  N$"

SakshamLabProto_Text_WordHuntAsk:
	.string "(TBD) Words found: {STR_VAR_1}/4.\n"
	.string "Type a word?$"

SakshamLabProto_Text_WordHuntNotOnList:
	.string "(TBD) {STR_VAR_2}?\n"
	.string "Not a word in this grid.$"

SakshamLabProto_Text_WordHuntNewWord:
	.string "(TBD) {STR_VAR_2}! Nice find.$"

SakshamLabProto_Text_WordHuntRepeat:
	.string "(TBD) You already found\n"
	.string "{STR_VAR_2}.$"

SakshamLabProto_Text_WordHuntTooShort:
	.string "(TBD) Words need 4+ letters.$"

SakshamLabProto_Text_WordHuntSolved:
	.string "(TBD) 4 words! WORD HUNT\n"
	.string "cleared.$"

SakshamLabProto_Text_WordHuntDone:
	.string "(TBD) WORD HUNT: Cleared.$"

SakshamLabProto_Text_LabAide:
	.string "(TBD) LAB AIDE: Rule one: no\n"
	.string "drinks near the computers!\p"
	.string "Toss every bottle you find\n"
	.string "in the bin.$"

SakshamLabProto_Text_LabAideAfter:
	.string "(TBD) LAB AIDE: You kept them\n"
	.string "all? SAKSHAM approves, I guess.$"

SakshamLabProto_Text_StickyNote:
	.string "(TBD) A sticky note:\n"
	.string "NEVER WASTE A DRINK. -S$"

SakshamLabProto_Text_BottleTossIt:
	.string "(TBD) A sealed bottle. Lab\n"
	.string "rules say to toss it.\p"
	.string "Toss it in the bin?$"

SakshamLabProto_Text_BottleKept:
	.string "(TBD) {PLAYER} kept the bottle.$"

SakshamLabProto_Text_BottleTeeters:
	.string "(TBD) A bottle teeters on the\n"
	.string "edge of the table!\p"
	.string "Dive for it?$"

SakshamLabProto_Text_BottleCaught:
	.string "(TBD) {PLAYER} dove and caught it!$"

SakshamLabProto_Text_BottleTossed:
	.string "(TBD) {PLAYER} tossed the bottle\n"
	.string "in the bin.$"

SakshamLabProto_Text_BottleSmashed:
	.string "(TBD) CRASH! It shattered on\n"
	.string "the floor.$"

SakshamLabProto_Text_BottleReset:
	.string "(TBD) SAKSHAM (intercom): You\n"
	.string "WASTED it?! Put it all back!\p"
	.string "Every bottle is back where\n"
	.string "it started.$"

SakshamLabProto_Text_BottlesAllKept:
	.string "(TBD) SAKSHAM (intercom): You\n"
	.string "kept every bottle? Respect.$"

SakshamLabProto_Text_LetterS:
	.string "S$"

SakshamLabProto_Text_LetterE:
	.string "E$"

SakshamLabProto_Text_LetterC:
	.string "C$"

SakshamLabProto_Text_LetterH:
	.string "H$"

SakshamLabProto_Text_GotTile:
	.string "(TBD) {PLAYER} won a letter tile:\n"
	.string "{STR_VAR_2}!$"

SakshamLabProto_Text_TilesSoFar:
	.string "(TBD) TILES: {STR_VAR_1}$"

SakshamLabProto_Text_TileBoard:
	.string "(TBD) TILE BOARD: Beat the lab\n"
	.string "crew to win letter tiles.\p"
	.string "TILES: {STR_VAR_1}$"

SakshamLabProto_Text_Trainer1Intro:
	.string "(TBD) Want a letter tile?\n"
	.string "Beat me first!$"

SakshamLabProto_Text_Trainer1Defeat:
	.string "(TBD) Fine, take it.$"

SakshamLabProto_Text_Trainer1After:
	.string "(TBD) Letters make words.\n"
	.string "Words open doors.$"

SakshamLabProto_Text_Trainer2Intro:
	.string "(TBD) SAKSHAM says no free\n"
	.string "letters!$"

SakshamLabProto_Text_Trainer2Defeat:
	.string "(TBD) Ugh, checkmated.$"

SakshamLabProto_Text_Trainer2After:
	.string "(TBD) Try unscrambling them.$"

SakshamLabProto_Text_Trainer3Intro:
	.string "(TBD) Spell your way past me!$"

SakshamLabProto_Text_Trainer3Defeat:
	.string "(TBD) Spelled it out…$"

SakshamLabProto_Text_Trainer3After:
	.string "(TBD) SAKSHAM loves word games.$"

SakshamLabProto_Text_Trainer4Intro:
	.string "(TBD) My tile is the best one.$"

SakshamLabProto_Text_Trainer4Defeat:
	.string "(TBD) Take my tile…$"

SakshamLabProto_Text_Trainer4After:
	.string "(TBD) Five tiles, one word.$"

SakshamLabProto_Text_Trainer5Intro:
	.string "(TBD) Last tile! The door is\n"
	.string "right behind me.$"

SakshamLabProto_Text_Trainer5Defeat:
	.string "(TBD) The keypad is yours.$"

SakshamLabProto_Text_Trainer5After:
	.string "(TBD) Unscramble the tiles.$"

SakshamLabProto_Text_DoorKeypad:
	.string "(TBD) SAKSHAM'S DOOR: The\n"
	.string "keypad wants a 5-letter word.\p"
	.string "TILES: {STR_VAR_1}$"

SakshamLabProto_Text_DoorAsk:
	.string "(TBD) Enter the word?$"

SakshamLabProto_Text_DoorWrong:
	.string "(TBD) WRONG WORD! The alarm\n"
	.string "blares: BWEEP! BWEEP!$"

SakshamLabProto_Text_DoorRight:
	.string "(TBD) ACCESS GRANTED.\n"
	.string "SAKSHAM's door slides open.$"

SakshamLabProto_Text_DoorIsOpen:
	.string "(TBD) SAKSHAM's door is open.$"

SakshamLabProto_Text_SakshamIntro:
	.string "(TBD) SAKSHAM: You got through\n"
	.string "my whole lab?\p"
	.string "I planned twelve moves ahead.\n"
	.string "Let's see you plan thirteen.$"

SakshamLabProto_Text_SakshamDefeat:
	.string "(TBD) Checkmate… for me.$"

SakshamLabProto_Text_SakshamAfter:
	.string "(TBD) SAKSHAM: Fine. You win\n"
	.string "this game. Rematch later.$"

SakshamLabProto_Text_ProtoOver:
	.string "(TBD) This is the end of the\n"
	.string "SAKSHAM LAB prototype.$"

SakshamLabProto_Text_WarpHome:
	.string "(TBD) Warp back to your bedroom?$"
