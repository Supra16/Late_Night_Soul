SupraGymCouch_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Supra_CouchOnTransition
	map_script MAP_SCRIPT_ON_LOAD, Supra_CouchOnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Supra_CouchOnFrame
	.byte 0

Supra_CouchOnTransition:
	setvar VAR_TEMP_E, 2
	end

Supra_CouchOnFrame:
	map_script_2 VAR_TEMP_E, 0, Supra_ReloadCouchRoom
	map_script_2 VAR_TEMP_E, 1, Supra_ReloadCouchRoom
	.2byte 0

Supra_ReloadCouchRoom:
	lockall
	warpsilent MAP_SUPRA_GYM_COUCH, 8, 16
	waitstate
	releaseall
	end

Supra_CouchOnLoad:
	call_if_set FLAG_SUPRA_COUCH_SOLVED, Supra_OpenCouchDoor
	end

Supra_OpenCouchDoor:
	setmetatileinrange 8, 4, 8, 4, 0x22B, FALSE, 3
	setmetatileinrange 7, 6, 7, 6, 0x239, TRUE, 3
	setmetatileinrange 8, 6, 8, 6, 0x23A, TRUE, 3
	setmetatileinrange 9, 6, 9, 6, 0x23B, TRUE, 3
	setmetatileinrange 7, 7, 9, 8, 0x23C, TRUE, 3
	return

Supra_EventScript_CouchIntro::
	setvar VAR_TEMP_0, 1
	goto_if_set FLAG_SUPRA_COUCH_SOLVED, Supra_NoScene
	lockall
	msgbox Supra_Text_CouchShout, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_SUPRA_COUCH9
	playse SE_M_STRENGTH
	applymovement LOCALID_SUPRA_COUCH9, Supra_Movement_CouchSlips
	waitmovement LOCALID_SUPRA_COUCH9
	setobjectxyperm LOCALID_SUPRA_COUCH9, 13, 11
	msgbox Supra_Text_CouchSlips, MSGBOX_DEFAULT
	msgbox Supra_Text_CouchInstructions, MSGBOX_DEFAULT
	releaseall
	end

Supra_NoScene:
	end

Supra_Movement_CouchSlips:
	walk_right
	step_end

Supra_EventScript_CouchCheck::
	lockall
	goto_if_set FLAG_SUPRA_COUCH_SOLVED, Supra_CouchAlreadySolved
	callnative Supra_CheckCouchLayout, TRUE
	goto_if_eq VAR_RESULT, 9, Supra_CouchOpen
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox Supra_Text_CouchCount, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_CouchReset::
	lockall
	goto_if_set FLAG_SUPRA_COUCH_SOLVED, Supra_CouchAlreadySolved
	callnative Supra_CheckCouchLayout, TRUE
	goto_if_eq VAR_RESULT, 9, Supra_CouchOpen
	msgbox Supra_Text_CouchReset, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Supra_CouchExitScript
	closemessage
	warpsilent MAP_SUPRA_GYM_COUCH, 8, 16
	waitstate
Supra_CouchExitScript:
	releaseall
	end

Supra_CouchOpen:
	setflag FLAG_SUPRA_COUCH_SOLVED
	removeobject LOCALID_SUPRA_COUCH1
	removeobject LOCALID_SUPRA_COUCH2
	removeobject LOCALID_SUPRA_COUCH3
	removeobject LOCALID_SUPRA_COUCH4
	removeobject LOCALID_SUPRA_COUCH5
	removeobject LOCALID_SUPRA_COUCH6
	removeobject LOCALID_SUPRA_COUCH7
	removeobject LOCALID_SUPRA_COUCH8
	removeobject LOCALID_SUPRA_COUCH9
	call Supra_OpenCouchDoor
	special DrawWholeMapView
	playse SE_SWITCH
	msgbox Supra_Text_CouchSolved, MSGBOX_DEFAULT
	releaseall
	end

Supra_CouchAlreadySolved:
	msgbox Supra_Text_CouchSolved, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_CouchBoss::
	lock
	faceplayer
	msgbox Supra_Text_CouchBoss, MSGBOX_DEFAULT
	release
	end

Supra_EventScript_Sarah::
	lockall
	faceplayer
	msgbox Supra_Text_SarahIntro, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SUPRA_SARAH, Supra_Movement_SarahFaceSupra
	applymovement LOCALID_SUPRA_COUCH_BOSS, Supra_Movement_SupraFaceSarah
	waitmovement LOCALID_SUPRA_SARAH
	waitmovement LOCALID_SUPRA_COUCH_BOSS
	msgbox Supra_Text_SarahRant, MSGBOX_DEFAULT
	msgbox Supra_Text_SupraDismissal, MSGBOX_DEFAULT
	closemessage
	faceplayer
	msgbox Supra_Text_SarahChallenge, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_GREEDENT, 49, ITEM_SITRUS_BERRY
	bufferstring STR_VAR_1, Supra_Text_SarahName
	setvar VAR_0x8004, 0
	callnative LNS_NameWildMon
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Supra_SarahWon
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Supra_SarahWon
	releaseall
	end

Supra_SarahWon:
	addobject LOCALID_SUPRA_COUCH_BOSS
	setflag FLAG_SUPRA_SARAH_WON
	applymovement LOCALID_SUPRA_SARAH, Supra_Movement_CouchFacePlayer
	waitmovement LOCALID_SUPRA_SARAH
	msgbox Supra_Text_SarahDefeat, MSGBOX_DEFAULT
	closemessage
	callnative Supra_StartDeparture, TRUE
	.byte LOCALID_SUPRA_SARAH, 1, 3
	call_if_eq VAR_RESULT, TRUE, Supra_WaitForDeparture
	removeobject LOCALID_SUPRA_SARAH
	applymovement LOCALID_SUPRA_COUCH_BOSS, Supra_Movement_CouchFacePlayer
	waitmovement LOCALID_SUPRA_COUCH_BOSS
	msgbox Supra_Text_CouchThanks, MSGBOX_DEFAULT
	closemessage
	@ The projector aisle and the row below it both reach the stairs.
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8005, 2, Supra_CouchStepAround
	applymovement LOCALID_SUPRA_COUCH_BOSS, Supra_Movement_CouchLeave
	waitmovement LOCALID_SUPRA_COUCH_BOSS
	call_if_eq VAR_0x8005, 2, Supra_CouchStepBackToStairs
	applymovement LOCALID_SUPRA_COUCH_BOSS, Supra_Movement_CouchStepUp
	waitmovement LOCALID_SUPRA_COUCH_BOSS
	removeobject LOCALID_SUPRA_COUCH_BOSS
	releaseall
	end

Supra_CouchStepAround:
	applymovement LOCALID_SUPRA_COUCH_BOSS, Supra_Movement_CouchStepDown
	waitmovement LOCALID_SUPRA_COUCH_BOSS
	return

Supra_CouchStepBackToStairs:
	applymovement LOCALID_SUPRA_COUCH_BOSS, Supra_Movement_CouchStepUp
	waitmovement LOCALID_SUPRA_COUCH_BOSS
	return

Supra_WaitForDeparture::
	waitmovement VAR_0x8004
	return

Supra_Movement_SarahFaceSupra:
	face_left
	step_end

Supra_Movement_SupraFaceSarah:
	face_right
	step_end

Supra_Movement_CouchFacePlayer:
	face_player
	step_end

Supra_Movement_CouchStepDown:
	walk_fast_down
	step_end

Supra_Movement_CouchStepUp:
	walk_fast_up
	step_end

Supra_Movement_CouchLeave:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	face_up
	step_end

Supra_EventScript_CouchSeam::
	goto_if_unset FLAG_SUPRA_COUCH_SOLVED, Supra_NoScene
	lockall
	goto_if_unset FLAG_SUPRA_BADGE_WON, Supra_CouchSeamBeforeBadge
	goto_if_set FLAG_SUPRA_GENGARITE_FOUND, Supra_CouchSeamEmpty
	msgbox Supra_Text_CouchGengarite, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_GENGARITE
	goto_if_eq VAR_RESULT, FALSE, Supra_CouchSeamNoRoom
	setflag FLAG_SUPRA_GENGARITE_FOUND
	releaseall
	end

Supra_CouchSeamBeforeBadge:
	msgbox Supra_Text_CouchSeamBeforeBadge, MSGBOX_DEFAULT
	releaseall
	end

Supra_CouchSeamEmpty:
	msgbox Supra_Text_CouchSeamEmpty, MSGBOX_DEFAULT
	releaseall
	end

Supra_CouchSeamNoRoom:
	msgbox Supra_Text_CouchSeamNoRoom, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_EntryUp::
	lockall
	warp MAP_SUPRA_GYM_ENTRY, 11, 3
	waitstate
	releaseall
	end

Supra_EventScript_HotelDown::
	lockall
	goto_if_unset FLAG_SUPRA_SARAH_WON, Supra_HotelDownBlocked
	warp MAP_SUPRA_GYM_HOTEL, 15, 22
	waitstate
	releaseall
	end

Supra_HotelDownBlocked:
	msgbox Supra_Text_HotelDownBlocked, MSGBOX_DEFAULT
	releaseall
	end

Supra_Text_CouchShout:
	.string "SARAH: You ditched me at prom,\n"
	.string "Supra! And you never apologized!$"

Supra_Text_CouchSlips:
	.string "SUPRA: Now look. The couch is\n"
	.string "walking out on you too.$"

Supra_Text_CouchInstructions:
	.string "The sectional blocks the hall.\p"
	.string "Push the left corner, middle\n"
	.string "backrest and right corner into\l"
	.string "their slots across the top.\p"
	.string "Any square cushion fits the\n"
	.string "two rows below the backrest.\p"
	.string "Press A on a seat or the sign\n"
	.string "to check or reset the layout.$"

Supra_Text_CouchReset:
	.string "Reset the couch puzzle?$"

Supra_Text_CouchCount:
	.string "{STR_VAR_1} of 9 pieces fit the layout.\p"
	.string "Match each piece to its outline.\n"
	.string "Then check the sign again.$"

Supra_Text_CouchSolved:
	.string "The sectional is in place.\n"
	.string "The hall door is open.$"

Supra_Text_CouchBoss:
	.string "SUPRA: Can you give me a hand\n"
	.string "here? She's just going on and\l"
	.string "on. Where's her off button?$"

Supra_Text_SarahIntro:
	.string "SARAH ALANKARA: You LEFT ME\n"
	.string "and went off to bool with your\l"
	.string "loser friends!$"

Supra_Text_SarahRant:
	.string "SARAH: This is so disrespectful.\n"
	.string "This is no way to treat your date.\p"
	.string "I stood by the photo booth so\n"
	.string "long they thought I worked there.\p"
	.string "I texted you six times. You sent\n"
	.string "back a picture of the boys.\p"
	.string "And then I had to explain to my\n"
	.string "mom why the only photo I had\l"
	.string "was me next to a cardboard…$"

Supra_Text_SupraDismissal:
	.string "SUPRA: I ain't reading allat.$"

Supra_Text_SarahChallenge:
	.string "SARAH: And now you're sending\n"
	.string "someone else to deal with me?\p"
	.string "Fine. Let's battle.$"

Supra_Text_SarahName:
	.string "Sarah$"

Supra_Text_SarahDefeat:
	.string "SARAH: Ugh… I'm blocking you.\n"
	.string "You owe me an apology before\l"
	.string "I do, though.$"

Supra_Text_CouchThanks:
	.string "SUPRA: Thanks. I do owe her\n"
	.string "an apology. Not going to give\l"
	.string "it though.\p"
	.string "I've got another move downstairs.\n"
	.string "Meet me when you're ready.$"

Supra_Text_HotelDownBlocked:
	.string "Supra and Sarah are still\n"
	.string "arguing. Talk to Sarah first.$"


Supra_Text_CouchSeamBeforeBadge:
	.string "One of the seams is coming loose.$"

Supra_Text_CouchGengarite:
	.string "Something glints in the seam\n"
	.string "between the cushions.$"

Supra_Text_CouchSeamEmpty:
	.string "There's nothing else in there.$"

Supra_Text_CouchSeamNoRoom:
	.string "Make room in your BAG first.$"
