MauvilleCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FireStation_ApparatusBay_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, FireStation_ApparatusBay_OnLoad
	.byte 0

FireStation_ApparatusBay_OnTransition:
	setflag FLAG_HIDE_FIRE_STATION_ADHYA
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_lt VAR_0x8005, 7, FireStation_QueueHideoutSmoke
	goto_if_set FLAG_FIRE_STATION_ADHYA_REMATCH_WON, FireStation_NoPoleAmbush
	goto_if_defeated TRAINER_NIPUN, FireStation_NoPoleAmbush
	goto_if_not_defeated TRAINER_ADHYA, FireStation_NoPoleAmbush
	goto_if_ne VAR_0x8004, 11, FireStation_NoPoleAmbush
	goto_if_ne VAR_0x8005, 2, FireStation_NoPoleAmbush
	setvar VAR_TEMP_0, 1
FireStation_NoPoleAmbush:
	end

FireStation_QueueHideoutSmoke:
	@ Use the light underwater preset of the horizontal cave fog texture.
	@ This preset does not carry weather effects into battle.
	setweather WEATHER_UNDERWATER
	setvar VAR_TEMP_1, 1
	return

FireStation_EventScript_HideoutSmoke::
	call FireStation_QueueHideoutSmoke
	doweather
	end

FireStation_EventScript_ClearBaySmoke::
	resetweather
	doweather
	setvar VAR_TEMP_1, 0
	end

FireStation_EventScript_AdhyaFollows::
	setvar VAR_TEMP_0, 0
	lockall
	playse SE_FALL
	clearflag FLAG_HIDE_FIRE_STATION_ADHYA
	addobject LOCALID_FIRE_STATION_ADHYA_HIDEOUT
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 10, FireStation_AdhyaStepsAroundPlayer
	call_if_ne VAR_0x8004, 10, FireStation_AdhyaApproachesNipun
	applymovement LOCALID_FIRE_STATION_NIPUN, FireStation_Movement_NipunNoticesAdhya
	waitmovement LOCALID_FIRE_STATION_ADHYA_HIDEOUT
	waitmovement LOCALID_FIRE_STATION_NIPUN
	msgbox FireStation_Text_AdhyaConfrontsNipun, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 10, FireStation_AdhyaShortCharge
	call_if_eq VAR_0x8004, 11, FireStation_AdhyaChargeSouth
	call_if_eq VAR_0x8004, 12, FireStation_AdhyaChargeEast
	waitmovement LOCALID_FIRE_STATION_ADHYA_HIDEOUT
	goto FireStation_StartAdhyaRematch

FireStation_AdhyaStepsAroundPlayer:
	applymovement LOCALID_FIRE_STATION_ADHYA_HIDEOUT, FireStation_Movement_AdhyaEntersAroundPlayer
	return

FireStation_AdhyaApproachesNipun:
	applymovement LOCALID_FIRE_STATION_ADHYA_HIDEOUT, FireStation_Movement_AdhyaEnters
	return

FireStation_AdhyaShortCharge:
	applymovement LOCALID_FIRE_STATION_ADHYA_HIDEOUT, FireStation_Movement_AdhyaShortCharge
	return

FireStation_AdhyaChargeSouth:
	applymovement LOCALID_FIRE_STATION_ADHYA_HIDEOUT, FireStation_Movement_AdhyaChargeSouth
	return

FireStation_AdhyaChargeEast:
	applymovement LOCALID_FIRE_STATION_ADHYA_HIDEOUT, FireStation_Movement_AdhyaChargeEast
	return

FireStation_EventScript_AdhyaRematch::
	lockall
	msgbox FireStation_Text_AdhyaTryAgain, MSGBOX_DEFAULT
FireStation_StartAdhyaRematch:
	setwildbattle SPECIES_RATICATE_ALOLA, 23, ITEM_FOCUS_SASH
	special FireStation_PrepareAdhya
	totemboost_atk1 B_POSITION_OPPONENT_LEFT
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, FireStation_EventScript_AdhyaRematchWon
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FireStation_EventScript_AdhyaRematchWon
	releaseall
	end

FireStation_EventScript_AdhyaRematchWon:
	lockall
	setflag FLAG_FIRE_STATION_ADHYA_REMATCH_WON
	msgbox FireStation_Text_AdhyaConfession, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FIRE_STATION_ADHYA_HIDEOUT, FireStation_Movement_AdhyaLeaves
	waitmovement LOCALID_FIRE_STATION_ADHYA_HIDEOUT
	playse SE_FALL
	removeobject LOCALID_FIRE_STATION_ADHYA_HIDEOUT
	setflag FLAG_HIDE_FIRE_STATION_ADHYA
	msgbox FireStation_Text_NipunAfterAdhya, MSGBOX_DEFAULT
	releaseall
	end

FireStation_Movement_AdhyaEnters:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_left
	step_end

FireStation_Movement_AdhyaEntersAroundPlayer:
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	face_left
	step_end

FireStation_Movement_NipunNoticesAdhya:
	face_right
	emote_exclamation_mark
	step_end

FireStation_Movement_AdhyaShortCharge:
	walk_faster_right
	jump_in_place_right
	step_end

FireStation_Movement_AdhyaChargeSouth:
	walk_faster_right
	walk_faster_right
	walk_faster_right
	jump_in_place_down
	step_end

FireStation_Movement_AdhyaChargeEast:
	walk_faster_right
	walk_faster_right
	walk_faster_right
	jump_in_place_right
	step_end

FireStation_Movement_AdhyaLeaves:
	jump_in_place_up
	step_end

FireStation_Text_AdhyaConfrontsNipun:
	.string "ADHYA: Nipun, I'm pregnant.\p"
	.string "NIPUN: WHAT? I'm too fried for ts…\p"
	.string "Can you battle her for me? I need\n"
	.string "a minute to process that.\p"
	.string "ADHYA: Fine. But when I'm done,\n"
	.string "you're picking up your phone.$"

FireStation_Text_AdhyaTryAgain:
	.string "ADHYA: I'm still waiting.$"

FireStation_Text_AdhyaConfession:
	.string "ADHYA: Okay, fine. It was just a\n"
	.string "scare. You can stop panicking.\p"
	.string "And Nipun? Text me back.$"

FireStation_Text_NipunAfterAdhya:
	.string "NIPUN: Gaddamn, I love that rodent…\p"
	.string "Get ready and talk to me when\n"
	.string "you want to battle.$"

FireStation_ApparatusBay_OnLoad:
	call_if_defeated TRAINER_NIPUN, FireStation_LiftBarrier
	end

FireStation_LiftBarrier:
	setmetatileinrange 6, 7, 8, 7, METATILE_MauvilleGym_OpenBarrier, FALSE, 3
	return

FireStation_EventScript_Sign::
	msgbox FireStation_Text_Sign, MSGBOX_SIGN
	end

FireStation_EventScript_Chief::
	goto_if_defeated TRAINER_NIPUN, FireStation_EventScript_ChiefAfter
	msgbox FireStation_Text_Chief, MSGBOX_NPC
	end

FireStation_EventScript_ChiefAfter:
	msgbox FireStation_Text_ChiefAfter, MSGBOX_NPC
	end

FireStation_EventScript_Yamper::
	lock
	faceplayer
	playmoncry SPECIES_YAMPER, CRY_MODE_NORMAL
	msgbox FireStation_Text_Yamper, MSGBOX_DEFAULT
	release
	end

FireStation_EventScript_Bong::
	msgbox FireStation_Text_Bong, MSGBOX_SIGN
	end

FireStation_EventScript_Climb::
	lockall
	warp MAP_MAUVILLE_CITY_GYM_CREW_QUARTERS, 13, 35
	waitstate
	releaseall
	end

FireStation_Text_Sign:
	.string "FIRE STATION 46$"

FireStation_Text_Chief:
	.string "Chief Dan Labos, Station 46.\p"
	.string "GYM LEADER NIPUN's gone into\n"
	.string "hiding! His exes are closing in!\p"
	.string "Check upstairs. Take the ladder\n"
	.string "on the right.$"

FireStation_Text_ChiefAfter:
	.string "Chief Dan Labos here. Thanks for\n"
	.string "getting that bay door open!\p"
	.string "My crew can finally get the trucks\n"
	.string "out and do their jobs.$"

FireStation_Text_Yamper:
	.string "(He's moving strangely… Did he\n"
	.string "get into NIPUN's edibles?)$"

FireStation_Text_Bong:
	.string "It smells rancid. Wonder when\n"
	.string "it was last cleaned…$"

FireStation_EventScript_Nipun::
	goto_if_unset FLAG_HIDE_FIRE_STATION_ADHYA, FireStation_EventScript_AdhyaRematch
	goto_if_defeated TRAINER_NIPUN, FireStation_EventScript_NipunAlreadyDefeated
	trainerbattle_single TRAINER_NIPUN, FireStation_Text_NipunIntro, FireStation_Text_NipunDefeat, FireStation_EventScript_NipunDefeated, NO_MUSIC

FireStation_EventScript_NipunAlreadyDefeated:
	lock
	faceplayer
	goto_if_unset FLAG_DEFEATED_MAUVILLE_GYM, FireStation_EventScript_NipunDefeated
	goto_if_set FLAG_FIRE_STATION_BRACE_COLLECTED, FireStation_EventScript_NipunBrace
	msgbox FireStation_Text_NipunAfter, MSGBOX_DEFAULT
	release
	end

FireStation_EventScript_NipunBrace:
	msgbox FireStation_Text_NipunBrace, MSGBOX_DEFAULT
	release
	end

FireStation_EventScript_ClimbPole::
	goto_if_not_defeated TRAINER_NIPUN, FireStation_EventScript_PoleTooSlick
	lockall
	warp MAP_MAUVILLE_CITY_GYM_CREW_QUARTERS, 12, 2
	waitstate
	releaseall
	end

FireStation_EventScript_PoleTooSlick:
	msgbox FireStation_Text_PoleTooSlick, MSGBOX_SIGN
	end

FireStation_EventScript_NipunDefeated:
	msgbox FireStation_Text_QuoteOfTheDay, MSGBOX_DEFAULT
	closemessage
	playse SE_SWITCH
	call FireStation_LiftBarrier
	special DrawWholeMapView
	msgbox FireStation_Text_CrewPutsOutFires, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_M_HYDRO_PUMP
	waitse
	delay 20
	fadescreen FADE_FROM_BLACK
	msgbox FireStation_Text_NipunMeetAtBool, MSGBOX_DEFAULT
	msgbox FireStation_Text_ExesUpstairs, MSGBOX_DEFAULT
	msgbox FireStation_Text_BarrierLifted, MSGBOX_DEFAULT
	goto_if_set FLAG_DEFEATED_MAUVILLE_GYM, FireStation_EventScript_NipunDone
	setflag FLAG_DEFEATED_MAUVILLE_GYM
	setflag FLAG_BADGE03_GET
	setvar VAR_SLATEPORT_OUTSIDE_MUSEUM_STATE, 3
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	message FireStation_Text_Badge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	waitbuttonpress
FireStation_EventScript_NipunDone:
	release
	end

FireStation_Text_NipunIntro:
	.string "NIPUN: Anyways…\n"
	.string "You ready for a battle?$"

FireStation_Text_NipunDefeat:
	.string "Damn. Good battle.$"

FireStation_Text_NipunAfter:
	.string "NIPUN: I'm gonna chill here.\n"
	.string "My knee's fucked up.\p"
	.string "I've got a brace for it, but I\n"
	.string "left it in a locker upstairs.\p"
	.string "Oh well. I get around fine\n"
	.string "without it anyway.\p"
	.string "Btw… fuck {UNDERSCORE}{UNDERSCORE}{UNDERSCORE}{UNDERSCORE} Tatum.$"

FireStation_Text_NipunBrace:
	.string "NIPUN: Oh, you found my brace?\n"
	.string "It's fine, man. Keep it.\p"
	.string "The za numbs the pain anyway.$"

FireStation_Text_PoleTooSlick:
	.string "The pole is too slick to climb\n"
	.string "while it's still spinning.$"

FireStation_Text_Badge:
	.string "{PLAYER} received the SMOKE\n"
	.string "BADGE from NIPUN!$"

FireStation_Text_BarrierLifted:
	.string "The bay barrier rolls up!\n"
	.string "You can walk out the front door.$"

FireStation_Text_QuoteOfTheDay:
	.string "{PLAYER}: So you tryna bool?\p"
	.string "NIPUN: Maybe… I might have to go\n"
	.string "to Florida, might be needed in\l"
	.string "Ohio, and at the same time I\l"
	.string "kinda just wanna stay home.\p"
	.string "I have no clue what the right\n"
	.string "thing to do is.\p"
	.string "{PLAYER}: Quote of the day:\n"
	.string "“If you always try to say the\l"
	.string "right answer, then your whole\l"
	.string "life becomes a test.”\p"
	.string "NIPUN: Kanye?\p"
	.string "{PLAYER}: Kanye.\p"
	.string "NIPUN: Fuck it, I'm down.\p"
	.string "Lemme tell the crew to put out\n"
	.string "these fires first tho.$"

FireStation_Text_CrewPutsOutFires:
	.string "NIPUN: Station 46, roll out!\n"
	.string "Hit the town fires now!$"

FireStation_Text_NipunMeetAtBool:
	.string "NIPUN: Alright, the crew's got\n"
	.string "the fires covered.\p"
	.string "I'm gonna stay behind to finish\n"
	.string "my shift, then I'll meet you at\l"
	.string "the bool.$"

FireStation_Text_ExesUpstairs:
	.string "{PLAYER}: Ananya and Antra are\n"
	.string "still upstairs, by the way.\p"
	.string "NIPUN: Both of them? Man, I'ma\n"
	.string "just chill down here…$"
