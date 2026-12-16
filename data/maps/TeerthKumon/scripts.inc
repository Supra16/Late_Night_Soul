TeerthKumon_MapScripts::
	.byte 0

TeerthKumon_EventScript_Exit::
	lockall
	warp MAP_TEERTH_PARKING, 32, 9
	waitstate
	releaseall
	end

TeerthKumon_EventScript_Hirsh::
	lock
	faceplayer
	goto_if_set FLAG_TEERTH_HIRSH_DEFEATED, TeerthKumon_EventScript_HirshCompleted
	goto_if_set FLAG_TEERTH_GUMMIES_RECEIVED, TeerthKumon_EventScript_HirshRematch
	goto_if_set FLAG_TEERTH_UNIBROW_DRAWN, TeerthKumon_EventScript_HirshDisguise
TeerthKumon_EventScript_AskIdentity:
	message TeerthKumon_Text_AskIdentity
	waitmessage
	multichoice 0, 0, MULTI_TEERTH_KUMON_IDENTITY, FALSE
	switch VAR_RESULT
	case 0, TeerthKumon_EventScript_ClaimTeerth
	case 1, TeerthKumon_EventScript_ClaimMahika
	case 2, TeerthKumon_EventScript_ClaimGoku
	case MULTI_B_PRESSED, TeerthKumon_EventScript_HirshExit
	end

TeerthKumon_EventScript_ClaimMahika:
	msgbox TeerthKumon_Text_Mahika, MSGBOX_DEFAULT
	goto TeerthKumon_EventScript_AskIdentity

TeerthKumon_EventScript_ClaimGoku:
	msgbox TeerthKumon_Text_Goku, MSGBOX_DEFAULT
	goto TeerthKumon_EventScript_AskIdentity

TeerthKumon_EventScript_ClaimTeerth:
	msgbox TeerthKumon_Text_NoUnibrow, MSGBOX_DEFAULT
	msgbox TeerthKumon_Text_MarkerThought, MSGBOX_DEFAULT
	setflag FLAG_TEERTH_NEED_UNIBROW
	release
	end

TeerthKumon_EventScript_HirshExit:
	closemessage
	release
	end

TeerthKumon_EventScript_HirshDisguise:
	msgbox TeerthKumon_Text_Disguise, MSGBOX_DEFAULT
	setflag FLAG_TEERTH_GUMMIES_RECEIVED_LEGACY
	setflag FLAG_TEERTH_GUMMIES_RECEIVED
	msgbox TeerthKumon_Text_Realization, MSGBOX_DEFAULT
	goto TeerthKumon_EventScript_HirshBattle

TeerthKumon_EventScript_HirshRematch:
	msgbox TeerthKumon_Text_Rematch, MSGBOX_DEFAULT
TeerthKumon_EventScript_HirshBattle:
	trainerbattle_no_intro TRAINER_TEERTH_KUMON_HIRSH, TeerthKumon_Text_HirshDefeated
	setflag FLAG_TEERTH_HIRSH_DEFEATED
	release
	end

TeerthKumon_EventScript_HirshDone:
	msgbox TeerthKumon_Text_HirshDone, MSGBOX_DEFAULT
	release
	end

@ Saves that completed the older Kumon task can still obtain the new quest item.
TeerthKumon_EventScript_HirshCompleted:
	goto_if_set FLAG_TEERTH_GUMMIES_RECEIVED, TeerthKumon_EventScript_HirshDone
	msgbox TeerthKumon_Text_PreviousTaskGummies, MSGBOX_DEFAULT
	setflag FLAG_TEERTH_GUMMIES_RECEIVED_LEGACY
	setflag FLAG_TEERTH_GUMMIES_RECEIVED
	release
	end

TeerthKumon_EventScript_Marker::
	lockall
	goto_if_set FLAG_TEERTH_UNIBROW_DRAWN, TeerthKumon_EventScript_MarkerUsed
	goto_if_unset FLAG_TEERTH_NEED_UNIBROW, TeerthKumon_EventScript_MarkerNoticed
	msgbox TeerthKumon_Text_FoundMarker, MSGBOX_DEFAULT
	setflag FLAG_TEERTH_UNIBROW_DRAWN
	releaseall
	end

TeerthKumon_EventScript_MarkerNoticed:
	msgbox TeerthKumon_Text_MarkerNoticed, MSGBOX_DEFAULT
	releaseall
	end

TeerthKumon_EventScript_MarkerUsed:
	msgbox TeerthKumon_Text_MarkerUsed, MSGBOX_DEFAULT
	releaseall
	end

TeerthKumon_EventScript_Student::
	msgbox TeerthKumon_Text_Student, MSGBOX_NPC
	end

TeerthKumon_Text_AskIdentity:
	.string "HIRSH: Hey, looking for gummies?\n"
	.string "I might have what you need.\p"
	.string "But first, tell me who you are.$"

TeerthKumon_Text_Mahika:
	.string "HIRSH: Yeah, right. I'd never\n"
	.string "mistake the love of my life for you.$"

TeerthKumon_Text_Goku:
	.string "HIRSH: NO WAY! GOKU would never\n"
	.string "do drugs!$"

TeerthKumon_Text_NoUnibrow:
	.string "HIRSH: Sure, man, I got you.\p"
	.string "...\p"
	.string "Wait, you can't be TEERTH. Where's\n"
	.string "your unibrow?$"

TeerthKumon_Text_FoundMarker:
	.string "{PLAYER} found a black marker among\n"
	.string "the KUMON supplies!\p"
	.string "{PLAYER} draws a unibrow on their\n"
	.string "face. That should fool HIRSH!$"

TeerthKumon_Text_MarkerThought:
	.string "{PLAYER}: (If I had a marker, I\n"
	.string "could draw on a unibrow...\p"
	.string "That might be enough to trick\n"
	.string "HIRSH into thinking I'm TEERTH!)$"

TeerthKumon_Text_MarkerNoticed:
	.string "Markers and worksheets are neatly\n"
	.string "arranged on the desk.$"

TeerthKumon_Text_MarkerUsed:
	.string "The black marker is back with the\n"
	.string "other supplies.$"

TeerthKumon_Text_Disguise:
	.string "HIRSH: Oh, hey, TEERTH! How've you\n"
	.string "been?\p"
	.string "Here are the gummies you wanted.\p"
	.string "{PLAYER} received the gummies!$"

TeerthKumon_Text_Realization:
	.string "HIRSH: Wait a second...\p"
	.string "That unibrow is drawn on with\n"
	.string "marker!\p"
	.string "You tricked me! Hand those back!$"

TeerthKumon_Text_Rematch:
	.string "HIRSH: You're still not TEERTH!\n"
	.string "Give those gummies back!$"

TeerthKumon_Text_HirshDefeated:
	.string "Damn. It's okay--CAPPY will buy me\n"
	.string "more gummies later.$"

TeerthKumon_Text_HirshDone:
	.string "HIRSH: CAPPY will come through.\n"
	.string "He always does.$"

TeerthKumon_Text_PreviousTaskGummies:
	.string "HIRSH: You already helped out here.\n"
	.string "Take these gummies for TEERTH.\p"
	.string "{PLAYER} received the gummies!$"

TeerthKumon_Text_Student:
	.string "HIRSH sells gummies to students.\n"
	.string "He calls it his business-major\l"
	.string "side hustle.$"
