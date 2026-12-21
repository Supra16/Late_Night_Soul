MauvilleCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, MauvilleCity_OnLoad
	.byte 0

MauvilleCity_OnTransition:
	@ Temporarily clear the gym approach for Fire Station 46 playtesting.
	setflag FLAG_HIDE_MAUVILLE_CITY_WALLY
	setflag FLAG_HIDE_MAUVILLE_CITY_WALLYS_UNCLE
	setflag FLAG_VISITED_MAUVILLE_CITY
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_POPULATION
	setflag FLAG_SYS_TV_START
	clearflag FLAG_MAUVILLE_GYM_BARRIERS_STATE
	setvar VAR_MAUVILLE_GYM_STATE, 0
	call_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_MoveWattsonBackToGym
	call_if_not_defeated TRAINER_NIPUN, MauvilleCity_QueueFireSmoke
	end

MauvilleCity_QueueFireSmoke:
	setweather WEATHER_UNDERWATER
	return

MauvilleCity_OnLoad:
	@ Apply Mauville's artwork and fire state after loading.
	setmetatile 5, 1, 0x322, TRUE
	setmetatile 6, 1, 0x323, TRUE
	setmetatile 7, 1, 0x324, TRUE
	setmetatile 8, 1, 0x325, TRUE
	setmetatile 9, 1, 0x326, TRUE
	setmetatile 10, 1, 0x327, TRUE
	setmetatile 5, 2, 0x328, TRUE
	setmetatile 6, 2, 0x329, TRUE
	setmetatile 7, 2, 0x32A, TRUE
	setmetatile 8, 2, 0x32B, TRUE
	setmetatile 9, 2, 0x32C, TRUE
	setmetatile 10, 2, 0x32D, TRUE
	setmetatile 5, 3, 0x32E, TRUE
	setmetatile 6, 3, 0x32F, TRUE
	setmetatile 7, 3, 0x330, TRUE
	setmetatile 8, 3, 0x331, TRUE
	setmetatile 9, 3, 0x332, TRUE
	setmetatile 10, 3, 0x333, TRUE
	setmetatile 5, 4, 0x334, TRUE
	setmetatile 6, 4, 0x335, TRUE
	setmetatile 7, 4, 0x336, TRUE
	setmetatile 8, 4, 0x337, TRUE
	setmetatile 9, 4, 0x338, TRUE
	setmetatile 10, 4, 0x339, TRUE
	setmetatile 5, 5, 0x33A, TRUE
	setmetatile 6, 5, 0x33B, TRUE
	setmetatile 7, 5, 0x33C, TRUE
	setmetatile 8, 5, METATILE_MauvilleFireStation_Door | 0x400, FALSE
	setmetatile 9, 5, 0x33E, TRUE
	setmetatile 10, 5, 0x33F, TRUE
	call MauvilleCity_ApplyStorefronts
	call MauvilleCity_ApplyAirstrip
	call MauvilleCity_ApplyHalterAndKalshi
	call_if_not_defeated TRAINER_NIPUN, MauvilleCity_LightTownFires
	end

MauvilleCity_ApplyStorefronts:
	setmetatileinrange 20, 2, 20, 2, 0x300, FALSE, 3
	setmetatileinrange 21, 2, 21, 2, 0x301, FALSE, 3
	setmetatileinrange 22, 2, 22, 2, 0x302, FALSE, 3
	setmetatileinrange 23, 2, 23, 2, 0x303, FALSE, 3
	setmetatileinrange 24, 2, 24, 2, 0x304 | 0x400, FALSE, 0
	setmetatileinrange 20, 3, 20, 3, 0x305 | 0x400, FALSE, 0
	setmetatileinrange 21, 3, 21, 3, 0x306 | 0x400, FALSE, 0
	setmetatileinrange 22, 3, 22, 3, 0x307 | 0x400, FALSE, 0
	setmetatileinrange 23, 3, 23, 3, 0x308 | 0x400, FALSE, 0
	setmetatileinrange 24, 3, 24, 3, 0x309 | 0x400, FALSE, 0
	setmetatileinrange 20, 4, 20, 4, 0x30A | 0x400, FALSE, 0
	setmetatileinrange 21, 4, 21, 4, 0x30B | 0x400, FALSE, 0
	setmetatileinrange 22, 4, 22, 4, 0x30C | 0x400, FALSE, 0
	setmetatileinrange 23, 4, 23, 4, 0x30D | 0x400, FALSE, 0
	setmetatileinrange 24, 4, 24, 4, 0x30E | 0x400, FALSE, 0
	setmetatileinrange 20, 5, 20, 5, 0x30F | 0x400, FALSE, 0
	setmetatileinrange 21, 5, 21, 5, 0x310 | 0x400, FALSE, 0
	setmetatileinrange 22, 5, 22, 5, METATILE_MauvilleFireStation_Door_Wawa | 0x400, FALSE, 0
	setmetatileinrange 23, 5, 23, 5, 0x312 | 0x400, FALSE, 0
	setmetatileinrange 24, 5, 24, 5, 0x313 | 0x400, FALSE, 0
	setmetatileinrange 22, 11, 22, 11, 0x314, FALSE, 3
	setmetatileinrange 23, 11, 23, 11, 0x315, FALSE, 3
	setmetatileinrange 24, 11, 24, 11, 0x316, FALSE, 3
	setmetatileinrange 25, 11, 25, 11, 0x317, FALSE, 3
	setmetatileinrange 26, 11, 26, 11, 0x318 | 0x400, FALSE, 0
	setmetatileinrange 22, 12, 22, 12, 0x319 | 0x400, FALSE, 0
	setmetatileinrange 23, 12, 23, 12, 0x31A | 0x400, FALSE, 0
	setmetatileinrange 24, 12, 24, 12, 0x31B | 0x400, FALSE, 0
	setmetatileinrange 25, 12, 25, 12, 0x31C | 0x400, FALSE, 0
	setmetatileinrange 26, 12, 26, 12, 0x31D | 0x400, FALSE, 0
	setmetatileinrange 22, 13, 22, 13, 0x31E | 0x400, FALSE, 0
	setmetatileinrange 23, 13, 23, 13, 0x31F | 0x400, FALSE, 0
	setmetatileinrange 24, 13, 24, 13, 0x38A | 0x400, FALSE, 0
	setmetatileinrange 25, 13, 25, 13, 0x38B | 0x400, FALSE, 0
	setmetatileinrange 26, 13, 26, 13, 0x38C | 0x400, FALSE, 0
	setmetatileinrange 22, 14, 22, 14, 0x38D | 0x400, FALSE, 0
	setmetatileinrange 23, 14, 23, 14, 0x38E | 0x400, FALSE, 0
	setmetatileinrange 24, 14, 24, 14, METATILE_MauvilleFireStation_Door_PotionKing | 0x400, FALSE, 0
	setmetatileinrange 25, 14, 25, 14, 0x390 | 0x400, FALSE, 0
	setmetatileinrange 26, 14, 26, 14, 0x391 | 0x400, FALSE, 0
	return

MauvilleCity_ApplyAirstrip:
	setmetatile 26, 5, 0x340, FALSE
	setmetatile 27, 5, 0x341, FALSE
	setmetatile 28, 5, 0x342, FALSE
	setmetatile 29, 5, 0x343, FALSE
	setmetatile 30, 5, 0x344, FALSE
	setmetatile 31, 5, 0x345, FALSE
	setmetatile 32, 5, 0x346, FALSE
	setmetatile 26, 6, 0x347, FALSE
	setmetatile 27, 6, 0x348, FALSE
	setmetatile 28, 6, 0x349, FALSE
	setmetatile 29, 6, 0x34A, FALSE
	setmetatile 30, 6, 0x34B, FALSE
	setmetatile 31, 6, 0x34D, TRUE
	setmetatile 32, 6, 0x34E, TRUE
	setmetatile 27, 7, 0x34F, FALSE
	setmetatile 30, 7, 0x354, FALSE
	setmetatile 31, 7, 0x355, TRUE
	setmetatile 32, 7, 0x356, TRUE
	return

MauvilleCity_ApplyHalterAndKalshi:
	setmetatileinrange 34, 2, 34, 2, 0x200 | 0x400, FALSE, 0
	setmetatileinrange 35, 2, 35, 2, 0x201 | 0x400, FALSE, 0
	setmetatileinrange 36, 2, 36, 2, 0x203 | 0x400, FALSE, 0
	setmetatileinrange 37, 2, 37, 2, 0x205 | 0x400, FALSE, 0
	setmetatileinrange 38, 2, 38, 2, 0x207 | 0x400, FALSE, 0
	setmetatileinrange 34, 3, 34, 3, 0x208 | 0x400, FALSE, 0
	setmetatileinrange 35, 3, 35, 3, 0x20a | 0x400, FALSE, 0
	setmetatileinrange 36, 3, 36, 3, 0x20b | 0x400, FALSE, 0
	setmetatileinrange 37, 3, 37, 3, 0x20c | 0x400, FALSE, 0
	setmetatileinrange 38, 3, 38, 3, 0x20e | 0x400, FALSE, 0
	setmetatileinrange 34, 4, 34, 4, 0x20f | 0x400, FALSE, 0
	setmetatileinrange 35, 4, 35, 4, 0x210 | 0x400, FALSE, 0
	setmetatileinrange 36, 4, 36, 4, 0x211 | 0x400, FALSE, 0
	setmetatileinrange 37, 4, 37, 4, 0x212 | 0x400, FALSE, 0
	setmetatileinrange 38, 4, 38, 4, 0x213 | 0x400, FALSE, 0
	setmetatileinrange 34, 5, 34, 5, 0x214 | 0x400, FALSE, 0
	setmetatileinrange 35, 5, 35, 5, METATILE_MauvilleFireStation_Door_HaltersCycles | 0x400, FALSE, 0
	setmetatileinrange 36, 5, 36, 5, 0x216 | 0x400, FALSE, 0
	setmetatileinrange 37, 5, 37, 5, 0x217 | 0x400, FALSE, 0
	setmetatileinrange 38, 5, 38, 5, 0x218 | 0x400, FALSE, 0
	setmetatileinrange 36, 6, 36, 6, 0x219 | 0x400, FALSE, 3
	setmetatileinrange 37, 6, 37, 6, 0x21a | 0x400, FALSE, 3
	setmetatileinrange 38, 6, 38, 6, 0x21b | 0x400, FALSE, 3
	setmetatileinrange 7, 11, 7, 11, 0x21c | 0x400, FALSE, 0
	setmetatileinrange 8, 11, 8, 11, 0x21e | 0x400, FALSE, 0
	setmetatileinrange 9, 11, 9, 11, 0x221 | 0x400, FALSE, 0
	return

MauvilleCity_LightTownFires:
	setmetatile 6, 2, 0x357, TRUE
	setmetatile 9, 2, 0x359, TRUE
	setmetatile 32, 12, 0x361, TRUE
	setmetatile 34, 12, 0x362, TRUE
	setmetatile 10, 11, 0x364, TRUE
	setmetatile 19, 12, 0x365, TRUE
	setmetatile 20, 12, 0x366, TRUE
	setmetatile 5, 2, 0x367, TRUE
	setmetatile 8, 3, 0x368, TRUE
	setmetatile 10, 3, 0x369, TRUE
	setmetatile 5, 4, 0x36A, TRUE
	setmetatile 10, 4, 0x36B, TRUE
	setmetatile 31, 12, 0x375, TRUE
	setmetatile 33, 13, 0x376, TRUE
	setmetatile 6, 11, 0x377, TRUE
	setmetatile 6, 12, 0x37A, TRUE
	setmetatile 10, 12, 0x37B, TRUE
	setmetatile 18, 12, 0x37C, TRUE
	setmetatile 21, 12, 0x37D, TRUE
	setmetatile 20, 13, 0x37E, TRUE
	setmetatile 7, 2, 0x37F, TRUE
	setmetatile 33, 12, 0x383, TRUE
	setmetatile 4, 7, 0x384, TRUE
	setmetatile 18, 10, 0x385, TRUE
	setmetatile 30, 10, 0x386, TRUE
	setmetatile 37, 7, 0x387, TRUE
	setmetatile 20, 17, 0x388, TRUE
	setmetatile 4, 10, 0x389, TRUE
	setmetatile 21, 3, 0x392, TRUE
	setmetatile 24, 3, 0x393, TRUE
	setmetatile 22, 4, 0x394, TRUE
	setmetatile 23, 12, 0x395, TRUE
	setmetatile 25, 12, 0x396, TRUE
	setmetatile 23, 13, 0x397, TRUE
	setmetatile 35, 2, 0x202 | 0x400, FALSE
	setmetatile 36, 2, 0x204 | 0x400, FALSE
	setmetatile 37, 2, 0x206 | 0x400, FALSE
	setmetatile 34, 3, 0x209 | 0x400, FALSE
	setmetatile 37, 3, 0x20d | 0x400, FALSE
	setmetatile 7, 11, 0x21d | 0x400, FALSE
	setmetatile 8, 11, 0x220 | 0x400, FALSE
	setmetatile 9, 11, 0x222 | 0x400, FALSE
	return

MauvilleCity_EventScript_MoveWattsonBackToGym::
	clearflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
	setflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	setflag FLAG_WATTSON_REMATCH_AVAILABLE
	return

MauvilleCity_EventScript_Boy::
	goto_if_defeated TRAINER_NIPUN, MauvilleCity_EventScript_BoyAfterFire
	msgbox MauvilleCity_Text_BoyFire, MSGBOX_NPC
	end

MauvilleCity_EventScript_BoyAfterFire:
	msgbox MauvilleCity_Text_BoyAfterFire, MSGBOX_NPC
	end

MauvilleCity_EventScript_Maniac::
	goto_if_defeated TRAINER_NIPUN, MauvilleCity_EventScript_ManiacAfterFire
	msgbox MauvilleCity_Text_ManiacFire, MSGBOX_NPC
	end

MauvilleCity_EventScript_ManiacAfterFire:
	msgbox MauvilleCity_Text_ManiacAfterFire, MSGBOX_NPC
	end

MauvilleCity_EventScript_Woman::
	goto_if_defeated TRAINER_NIPUN, MauvilleCity_EventScript_WomanAfterFire
	msgbox MauvilleCity_Text_WomanFire, MSGBOX_NPC
	end

MauvilleCity_EventScript_WomanAfterFire:
	msgbox MauvilleCity_Text_WomanAfterFire, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoy::
	goto_if_defeated TRAINER_NIPUN, MauvilleCity_EventScript_RichBoyAfterFire
	msgbox MauvilleCity_Text_RichBoyFire, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoyAfterFire:
	msgbox MauvilleCity_Text_RichBoyAfterFire, MSGBOX_NPC
	end

MauvilleCity_EventScript_CitySign::
	msgbox MauvilleCity_Text_CitySign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GymSign::
	msgbox MauvilleCity_Text_GymSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_BikeShopSign::
	msgbox MauvilleCity_Text_BikeShopSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GameCornerSign::
	msgbox MauvilleCity_Text_GameCornerSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_SchoolKidM::
	lock
	faceplayer
	goto_if_set FLAG_TV_EXPLAINED, MauvilleCity_EventScript_TVExplained
	msgbox MauvilleCity_Text_ExplainTV, MSGBOX_DEFAULT
	setflag FLAG_TV_EXPLAINED
	release
	end

MauvilleCity_EventScript_TVExplained::
	msgbox MauvilleCity_Text_BeenCheckingOutTV, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallysUncle::
	lock
	faceplayer
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_UncleAskPlayerToBattleWally
	msgbox MauvilleCity_Text_UncleHesTooPeppy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_UncleAskPlayerToBattleWally::
	msgbox MauvilleCity_Text_UncleCanYouBattleWally, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_Wally::
	lockall
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_WallyRequestBattleAgain
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWantToChallengeGym, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_UncleYourePushingIt, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_WallyWeCanBeatAnyone, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_Delay48
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWillYouBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_EventScript_BattleWallyPrompt::
	call_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_BattleWally
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_DeclineWallyBattle
	closemessage
	switch VAR_FACING
	case DIR_NORTH, MauvilleCity_EventScript_WallyAndUncleExitNorth
	case DIR_EAST, MauvilleCity_EventScript_WallyAndUncleExitEast
	end

MauvilleCity_EventScript_WallyAndUncleExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth1
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerFaceUncleNorth
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerNorth
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_WallyAndUncleExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast1
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerEast
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_DefeatedWally::
	removeobject LOCALID_MAUVILLE_WALLY
	removeobject LOCALID_MAUVILLE_WALLYS_UNCLE
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLYS_UNCLE
	setflag FLAG_DEFEATED_WALLY_MAUVILLE
	setvar VAR_WALLY_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottApproachPlayerNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottApproachPlayerEast
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MauvilleCity_Text_ScottYouDidntHoldBack, MSGBOX_DEFAULT
	closemessage
	addvar VAR_SCOTT_STATE, 1
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottExitNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottExitEast
	removeobject LOCALID_MAUVILLE_SCOTT
	releaseall
	end

MauvilleCity_EventScript_ScottApproachPlayerNorth::
	addobject LOCALID_MAUVILLE_SCOTT
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottApproachPlayerEast::
	setobjectxyperm LOCALID_MAUVILLE_SCOTT, 12, 13
	addobject LOCALID_MAUVILLE_SCOTT
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerEast
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitNorth
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitEast
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitEast
	waitmovement 0
	return

MauvilleCity_EventScript_BattleWally::
	msgbox MauvilleCity_Text_WallyHereICome, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_MAUVILLE, MauvilleCity_Text_WallyDefeat
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyIllGoBackToVerdanturf, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_ThankYouNotEnoughToBattle, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_UncleNoNeedToBeDown, MSGBOX_DEFAULT
	return

MauvilleCity_EventScript_DeclineWallyBattle::
	setflag FLAG_DECLINED_WALLY_BATTLE_MAUVILLE
	msgbox MauvilleCity_Text_WallyMyUncleWontKnowImStrong, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallyRequestBattleAgain::
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_WallyPleaseBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_Movement_WallyExitNorth1:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	step_end

MauvilleCity_Movement_WallyExitEast1:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallyExitNorth2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_WallyExitEast2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth2:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast2:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitNorth:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitEast:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast1:
	delay_16
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth1:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_WallysUncleExitNorth1:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

MauvilleCity_Movement_WallysUncleExitEast1:
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_PlayerFaceUncleNorth:
	delay_16
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerNorth:
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerEast:
	walk_right
	walk_up
	step_end

MauvilleCity_Movement_WallysUncleExitNorth2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallysUncleExitEast2:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_ScottApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

MauvilleCity_Movement_ScottExitNorth:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottExitEast:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_EventScript_Wattson::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_ReceivedThunderbolt
	goto_if_eq VAR_NEW_MAUVILLE_STATE, 2, MauvilleCity_EventScript_CompletedNewMauville
	goto_if_set FLAG_GOT_BASEMENT_KEY_FROM_WATTSON, MauvilleCity_EventScript_BegunNewMauville
	msgbox MauvilleCity_Text_WattsonNeedFavorTakeKey, MSGBOX_DEFAULT
	giveitem ITEM_BASEMENT_KEY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_BASEMENT_KEY_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_BegunNewMauville::
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_CompletedNewMauville::
	msgbox MauvilleCity_Text_WattsonThanksTakeTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_THUNDERBOLT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ReceivedThunderbolt::
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_RegisterWallyCall::
	lockall
	pokenavcall MauvilleCity_Text_WallyPokenavCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MauvilleCity_Text_RegisteredWally, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WALLY_MATCH_CALL
	clearflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	releaseall
	end

MauvilleCity_Text_UncleHesTooPeppy:
	.string "UNCLE: It's because of POKéMON that\n"
	.string "this boy's got more pep, I suppose…\l"
	.string "But he's become a bit too peppy…$"

MauvilleCity_Text_WallyWantToChallengeGym:
	.string "WALLY: Aww, UNCLE, please?\p"
	.string "I want to challenge this GYM and see\n"
	.string "how much better I've become.\p"
	.string "Please? May I, please?$"

MauvilleCity_Text_UncleYourePushingIt:
	.string "UNCLE: Now hold on, WALLY.\p"
	.string "Since you started living with POKéMON,\n"
	.string "you have grown quite a lot stronger.\p"
	.string "But don't you think you're pushing it\n"
	.string "to suddenly challenge a GYM?$"

MauvilleCity_Text_WallyWeCanBeatAnyone:
	.string "WALLY: I'm not pushing it.\p"
	.string "If I combine forces with RALTS,\n"
	.string "we can beat anyone!$"

MauvilleCity_Text_WallyWillYouBattleMe:
	.string "WALLY: Oh! Hi, {PLAYER}!\p"
	.string "I've gotten a lot stronger since\n"
	.string "we met.\p"
	.string "{PLAYER}, I want you and my UNCLE to\n"
	.string "understand that.\p"
	.string "{PLAYER}, please, will you have\n"
	.string "a battle with me?$"

MauvilleCity_Text_WallyMyUncleWontKnowImStrong:
	.string "WALLY: Oh… If you won't battle me,\n"
	.string "{PLAYER}, my UNCLE won't know that I've\l"
	.string "become really strong.$"

MauvilleCity_Text_UncleCanYouBattleWally:
	.string "UNCLE: {PLAYER}{KUN}, was it?\n"
	.string "On WALLY's behalf, can I ask you to\l"
	.string "battle with him just this once?\p"
	.string "I don't think he's going to listen to\n"
	.string "any reason the way he is now.$"

MauvilleCity_Text_WallyPleaseBattleMe:
	.string "WALLY: {PLAYER}, please!\n"
	.string "Battle with me, please.$"

MauvilleCity_Text_WallyHereICome:
	.string "WALLY: {PLAYER}, thank you.\p"
	.string "Okay… Here I come!$"

MauvilleCity_Text_WallyDefeat:
	.string "WALLY: … … … … … … …\p"
	.string "… … … … … … … …\p"
	.string "I lost…$"

MauvilleCity_Text_WallyIllGoBackToVerdanturf:
	.string "WALLY: UNCLE…\n"
	.string "I'll go back to VERDANTURF…$"

MauvilleCity_Text_ThankYouNotEnoughToBattle:
	.string "{PLAYER}, thank you.\n"
	.string "Being a TRAINER is tough, isn't it?\p"
	.string "It's not enough just to have POKéMON\n"
	.string "and make them battle. That isn't what\l"
	.string "being a real TRAINER is about.$"

MauvilleCity_Text_UncleNoNeedToBeDown:
	.string "UNCLE: WALLY, there's no need to be so\n"
	.string "down on yourself.\p"
	.string "Why, what's keeping you from becoming\n"
	.string "stronger and stronger?\p"
	.string "Come on, let's go home.\n"
	.string "Everyone's waiting for you.$"

MauvilleCity_Text_UncleVisitUsSometime:
	.string "UNCLE: {PLAYER}{KUN}, it just dawned on me\n"
	.string "that you must be the TRAINER who kept\l"
	.string "an eye out for WALLY when he caught\l"
	.string "his POKéMON.\p"
	.string "Why don't you visit us in VERDANTURF\n"
	.string "sometime?\l"
	.string "I'm sure WALLY would enjoy it.$"


MauvilleCity_Text_WallyPokenavCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "WALLY: Oh, hello, {PLAYER}!\p"
	.string "I just wanted to tell you that\n"
	.string "my uncle bought me a POKéNAV!\p"
	.string "Now I can get in touch with you\n"
	.string "anytime, {PLAYER}!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

MauvilleCity_Text_RegisteredWally:
	.string "Registered WALLY\n"
	.string "in the POKéNAV.$"

MauvilleCity_Text_ScottYouDidntHoldBack:
	.string "SCOTT: Hehe…\n"
	.string "I was watching that match!\p"
	.string "You're friends with that boy WALLY,\n"
	.string "aren't you?\p"
	.string "But you didn't hold anything back\n"
	.string "and beat him impressively.\p"
	.string "Yeah! That's what a real POKéMON\n"
	.string "battle is all about!\p"
	.string "I idolize TRAINERS like that!\p"
	.string "… … … … … …\n"
	.string "I'll be cheering for you!$"

MauvilleCity_Text_WattsonNeedFavorTakeKey:
	.string "WATTSON: Oh, {PLAYER}{KUN}!\n"
	.string "You look like you have a lot of zip!\l"
	.string "That's a good thing, wahahahaha!\p"
	.string "Fine! I've decided!\n"
	.string "I need a favor, {PLAYER}{KUN}!\p"
	.string "MAUVILLE CITY has an underground\n"
	.string "sector called NEW MAUVILLE.\p"
	.string "{PLAYER}{KUN}, I'd like you to go there and\n"
	.string "switch off the GENERATOR.\p"
	.string "The GENERATOR has been running a bit\n"
	.string "haywire. It's getting unsafe.\p"
	.string "Here, this is the KEY to get into\n"
	.string "NEW MAUVILLE.$"

MauvilleCity_Text_WattsonWontBeChallenge:
	.string "WATTSON: Don't you worry about it.\n"
	.string "It won't be a challenge to you.\p"
	.string "The entrance to NEW MAUVILLE is just\n"
	.string "a short SURF away from ROUTE 110.\p"
	.string "That's it, then, you have my trust!\n"
	.string "Wahahahaha!$"

MauvilleCity_Text_WattsonThanksTakeTM:
	.string "WATTSON: Wahahahaha!\p"
	.string "I knew it, {PLAYER}{KUN}! I knew I'd made\n"
	.string "the right choice asking you!\p"
	.string "This is my thanks--a TM containing\n"
	.string "THUNDERBOLT!\p"
	.string "Go on, you've earned it!$"

MauvilleCity_Text_WattsonYoungTakeCharge:
	.string "WATTSON: Wahahahaha!\p"
	.string "It pleases me to no end to see\n"
	.string "the young step up and take charge!$"

MauvilleCity_Text_BoyFire:
	.string "Every time I look up, another\n"
	.string "roof's on fire.\p"
	.string "Where are the fire trucks?$"

MauvilleCity_Text_BoyAfterFire:
	.string "I saw the fire trucks roll out!\p"
	.string "Thanks for getting Station 46\n"
	.string "back up and running.$"

MauvilleCity_Text_ManiacFire:
	.string "I heard a bunch of shouting\n"
	.string "upstairs at Station 46.\p"
	.string "Whatever's going on in there,\n"
	.string "the trucks haven't moved.$"

MauvilleCity_Text_ManiacAfterFire:
	.string "Sounds like the chief finally got\n"
	.string "his trucks out. Good looking out.\p"
	.string "Kinda miss getting high off the\n"
	.string "smoke, though.$"

MauvilleCity_Text_WomanFire:
	.string "Chief Labos has been looking for\n"
	.string "Nipun all day. Nobody's seen him.\p"
	.string "There's smoke coming out of the\n"
	.string "station, too. What's going on?$"

MauvilleCity_Text_WomanAfterFire:
	.string "I can finally open my windows\n"
	.string "again. Thanks for helping the\l"
	.string "chief get the station running!$"

MauvilleCity_Text_RichBoyFire:
	.string "I biked over to Station 46 to see\n"
	.string "if anyone was coming.\p"
	.string "The crew's in there, but something\n"
	.string "has the whole bay blocked.$"

MauvilleCity_Text_RichBoyAfterFire:
	.string "The trucks made it all the way\n"
	.string "over to the bike shop.\p"
	.string "Thanks for getting them out\n"
	.string "before the tires melted.$"

MauvilleCity_Text_CitySign:
	.string "MAUVILLE CITY\n"
	.string "“The bright and shiny city of fun!”$"

MauvilleCity_Text_GymSign:
	.string "MAUVILLE CITY POKéMON GYM\n"
	.string "LEADER: WATTSON\l"
	.string "“The cheerfully electrifying man!”$"

MauvilleCity_Text_BikeShopSign:
	.string "“Ride in gravel and shake up your\n"
	.string "soul!”\l"
	.string "HALTER'S CYCLES$"

MauvilleCity_Text_GameCornerSign:
	.string "“The play spot for all!”\n"
	.string "KALSHI GAME CORNER$"

MauvilleCity_Text_ExplainTV:
	.string "Hi, do you check out TV at all?\p"
	.string "They've added a bunch of cool new\n"
	.string "shows recently.\p"
	.string "TV is so cool. I've seen my friends on\n"
	.string "TV just out of the blue.\p"
	.string "And, sometimes, they even put you on TV\n"
	.string "without telling you.\p"
	.string "I wish I would be on TV sometime.\p"
	.string "That's why I think you should check\n"
	.string "out TVs whenever you can.$"

MauvilleCity_Text_BeenCheckingOutTV:
	.string "Hi, have you been checking out TVs?$"

MauvilleCity_EventScript_BraveBirdTM::
	finditem ITEM_TM_BRAVE_BIRD
	end

MauvilleCity_EventScript_WawaSign::
	msgbox MauvilleCity_Text_WawaSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_PotionKingSign::
	msgbox MauvilleCity_Text_PotionKingSign, MSGBOX_SIGN
	end

MauvilleCity_Text_WawaSign:
	.string "WAWA\n"
	.string "POKéMON CENTER$"

MauvilleCity_Text_PotionKingSign:
	.string "POTION KING\n"
	.string "Everything your POKéMON need!$"
