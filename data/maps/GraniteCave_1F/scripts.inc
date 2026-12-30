GraniteCave_1F_MapScripts::
	.byte 0

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedFlash
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLASH
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedFlash::
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hey, you.\n"
	.string "It gets awfully dark ahead.\l"
	.string "It'll be tough trying to explore.\p"
	.string "That guy who came by earlier…\n"
	.string "STEVEN, I think it was.\p"
	.string "He knew how to use FLASH, so he ought\n"
	.string "to be all right, but…\p"
	.string "Well, for us HIKERS, helping out those\n"
	.string "that we meet is our motto.\p"
	.string "Here you go, I'll pass this on to you.$"

GraniteCave_1F_Text_ExplainFlash:
	.string "Teach that hidden move FLASH to\n"
	.string "a POKéMON and use it.\p"
	.string "It lights up even the inky darkness\n"
	.string "of caves.\p"
	.string "But, to use it, you need the GYM BADGE\n"
	.string "from DEWFORD's POKéMON GYM.$"


GraniteCave_1F_EventScript_GalleryScout::
	trainerbattle_single TRAINER_GALLERY_GRANITE_SCOUT, GraniteCave_1F_Text_ScoutIntro, GraniteCave_1F_Text_ScoutDefeat, GraniteCave_1F_EventScript_ScoutLeaves
	release
	end

GraniteCave_1F_EventScript_ScoutLeaves:
	msgbox GraniteCave_1F_Text_ScoutAfter, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
	goto_if_eq VAR_TEMP_1, 34, GraniteCave_1F_EventScript_ScoutStepDown
	applymovement LOCALID_GRANITE_CAVE_SCOUT, GraniteCave_1F_Movement_ScoutStepEast
	waitmovement 0
	goto GraniteCave_1F_EventScript_ScoutRunsOut

GraniteCave_1F_EventScript_ScoutStepDown:
	applymovement LOCALID_GRANITE_CAVE_SCOUT, GraniteCave_1F_Movement_ScoutStepDown
	waitmovement 0

GraniteCave_1F_EventScript_ScoutRunsOut:
	applymovement LOCALID_GRANITE_CAVE_SCOUT, GraniteCave_1F_Movement_ScoutRunsOut
	waitmovement 0
	removeobject LOCALID_GRANITE_CAVE_SCOUT
	setflag FLAG_GALLERY_SCOUT_LEFT
	release
	end

GraniteCave_1F_Movement_ScoutStepEast:
	walk_fast_right
	walk_fast_down
	step_end

GraniteCave_1F_Movement_ScoutStepDown:
	walk_fast_down
	walk_fast_right
	step_end

GraniteCave_1F_Movement_ScoutRunsOut:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

GraniteCave_1F_EventScript_WatcherMark::
	msgbox GraniteCave_1F_Text_WatcherMark, MSGBOX_SIGN
	end

GraniteCave_1F_EventScript_WatcherMark2::
	msgbox GraniteCave_1F_Text_WatcherMark2, MSGBOX_SIGN
	end

GraniteCave_1F_Text_ScoutIntro:
	.string "GALLERY SCOUT: Lower your voice.\n"
	.string "I'm mapping the cave.\p"
	.string "A mark for each spot where we can\n"
	.string "watch people come and go.\p"
	.string "That includes you, by the way.$"

GraniteCave_1F_Text_ScoutDefeat:
	.string "Great. Now I'll have to explain\n"
	.string "why the map's half finished.$"

GraniteCave_1F_Text_ScoutAfter:
	.string "I'm off duty. The Gallery can\n"
	.string "finish mapping this cave itself.$"

GraniteCave_1F_Text_WatcherMark:
	.string "A chalk eye has been drawn on the\n"
	.string "rock. There's a tally beneath it.$"

GraniteCave_1F_Text_WatcherMark2:
	.string "Another chalk eye faces the cave\n"
	.string "entrance. The mark is still fresh.$"
