TeerthParking_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TeerthParking_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TeerthParking_OnFrame
	.byte 0

TeerthParking_OnTransition:
	setflag FLAG_TEERTH_HIDE_LEADER
	setflag FLAG_TEERTH_HIDE_PARTNER
	setflag FLAG_TEERTH_HIDE_THEATER_GIRL
	setflag FLAG_TEERTH_HIDE_PARKING_TRAINER_1
	setflag FLAG_TEERTH_HIDE_PARKING_TRAINER_2
	setflag FLAG_TEERTH_HIDE_MEW
	end

TeerthParking_OnFrame:
	map_script_2 VAR_TEMP_1, 0, TeerthParking_EventScript_PizzaExitScene
	.2byte 0

TeerthParking_EventScript_PizzaExitScene:
	setvar VAR_TEMP_1, 1
	goto_if_unset FLAG_TEERTH_GAME_BALL_RECEIVED, TeerthParking_EventScript_SceneEnd
	goto_if_set FLAG_TEERTH_THEATER_ALERT_DONE, TeerthParking_EventScript_SceneEnd
	goto_if_set FLAG_TEERTH_CAR_KEYS_RECEIVED, TeerthParking_EventScript_SceneEnd
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 23, TeerthParking_EventScript_SceneEnd
	goto_if_ne VAR_0x8005, 9, TeerthParking_EventScript_SceneEnd
	lockall
	fadescreen FADE_TO_BLACK
	clearflag FLAG_TEERTH_HIDE_THEATER_GIRL
	addobject 14
	applymovement OBJ_EVENT_ID_PLAYER, TeerthParking_Movement_FaceLeft
	waitmovement 0
	fadescreen FADE_FROM_BLACK
	msgbox TeerthParking_Text_TheaterGirl, MSGBOX_DEFAULT
	closemessage
	applymovement 14, TeerthParking_Movement_GirlToTheater
	waitmovement 0
	removeobject 14
	setflag FLAG_TEERTH_HIDE_THEATER_GIRL
	setflag FLAG_TEERTH_THEATER_ALERT_DONE
	releaseall
TeerthParking_EventScript_SceneEnd:
	end

TeerthParking_EventScript_TheaterGirl::
	msgbox TeerthParking_Text_TheaterGirl, MSGBOX_NPC
	end

TeerthParking_Movement_FaceLeft:
	face_left
	step_end

TeerthParking_Movement_GirlToTheater:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

TeerthParking_EventScript_Exit::
	lockall
	goto_if_set FLAG_TEERTH_RETURN_TO_PETALBURG, TeerthParking_EventScript_ReturnToPetalburg
	@ Redirect saves that entered through the retired Mauville arch.
	goto_if_set FLAG_TEERTH_RETURN_TO_MAUVILLE, TeerthParking_EventScript_ReturnToPetalburg
	warp MAP_LITTLEROOT_TOWN, 14, 9
	waitstate
	releaseall
	end

TeerthParking_EventScript_ReturnToPetalburg:
	clearflag FLAG_TEERTH_RETURN_TO_PETALBURG
	clearflag FLAG_TEERTH_RETURN_TO_MAUVILLE
	warp MAP_PETALBURG_CITY, 14, 10
	waitstate
	releaseall
	end

TeerthParking_EventScript_Guide::
	lock
	faceplayer
	goto_if_set FLAG_TEERTH_DEFEATED, TeerthParking_EventScript_GuideVictory
	msgbox TeerthParking_Text_Guide, MSGBOX_DEFAULT
	release
	end

TeerthParking_EventScript_GuideVictory:
	call_if_unset FLAG_BADGE05_GET, TeerthParking_EventScript_GiveLeashBadge
	msgbox TeerthParking_Text_GuideVictory, MSGBOX_DEFAULT
	release
	end

TeerthParking_EventScript_EnterCinema::
	lockall
	warp MAP_TEERTH_CINEMA, 15, 15
	waitstate
	releaseall
	end

TeerthParking_EventScript_EnterPizza::
	lockall
	warp MAP_TEERTH_PIZZA, 8, 15
	waitstate
	releaseall
	end

TeerthParking_EventScript_EnterKumon::
	lockall
	warp MAP_TEERTH_KUMON, 5, 9
	waitstate
	releaseall
	end

TeerthParking_EventScript_BossCar::
	lockall
	goto_if_set FLAG_TEERTH_DEFEATED, TeerthParking_EventScript_BossDone
	goto_if_unset FLAG_TEERTH_PROJECTOR_FIXED, TeerthParking_EventScript_BossLocked
	goto_if_unset FLAG_TEERTH_GAME_BALL_RECEIVED, TeerthParking_EventScript_BossLocked
	goto_if_unset FLAG_TEERTH_HIRSH_DEFEATED, TeerthParking_EventScript_BossLocked
	goto_if_unset FLAG_TEERTH_CAR_KEYS_RECEIVED, TeerthParking_EventScript_BossLocked
	msgbox TeerthParking_Text_Interrupted, MSGBOX_DEFAULT
	fadescreenswapbuffers FADE_TO_BLACK
	delay 45
	setobjectxyperm LOCALID_TEERTH_BOSS, 27, 15
	setobjectxyperm LOCALID_TEERTH_PARTNER, 28, 15
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8005, 15, TeerthParking_EventScript_RevealBoss
	goto_if_eq VAR_0x8004, 27, TeerthParking_EventScript_MoveBossAside
	goto_if_ne VAR_0x8004, 28, TeerthParking_EventScript_RevealBoss
TeerthParking_EventScript_MoveBossAside:
	setobjectxyperm LOCALID_TEERTH_BOSS, 27, 16
	setobjectxyperm LOCALID_TEERTH_PARTNER, 28, 16
TeerthParking_EventScript_RevealBoss:
	clearflag FLAG_TEERTH_HIDE_LEADER
	clearflag FLAG_TEERTH_HIDE_PARTNER
	addobject LOCALID_TEERTH_BOSS
	addobject LOCALID_TEERTH_PARTNER
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox TeerthParking_Text_BossIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_TEERTH, TeerthParking_Text_BossDefeat
	setflag FLAG_TEERTH_DEFEATED
	call TeerthParking_EventScript_GiveLeashBadge
	releaseall
	end

TeerthParking_EventScript_GiveLeashBadge:
	msgbox TeerthParking_Text_PartnerBadge, MSGBOX_DEFAULT
	setflag FLAG_BADGE05_GET
	setflag FLAG_DEFEATED_PETALBURG_GYM
	message TeerthParking_Text_ReceivedLeashBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	waitbuttonpress
	closemessage
	return

TeerthParking_EventScript_BossLocked::
	msgbox TeerthParking_Text_BossLocked, MSGBOX_DEFAULT
	goto_if_unset FLAG_TEERTH_THEATER_ALERT_DONE, TeerthParking_EventScript_BossLockedEnd
	goto_if_set FLAG_TEERTH_CAR_KEYS_RECEIVED, TeerthParking_EventScript_BossLockedEnd
	msgbox TeerthParking_Text_CheckTheater, MSGBOX_DEFAULT
TeerthParking_EventScript_BossLockedEnd:
	releaseall
	end

TeerthParking_EventScript_BossDone::
	call_if_unset FLAG_BADGE05_GET, TeerthParking_EventScript_GiveLeashBadge
	msgbox TeerthParking_Text_BossDone, MSGBOX_DEFAULT
	releaseall
	end

TeerthParking_EventScript_MythTruck::
	lockall
	goto_if_set FLAG_TEERTH_MEW_DEFEATED, TeerthParking_EventScript_MewAlreadyDefeated
	msgbox TeerthParking_Text_MythTruck, MSGBOX_DEFAULT
	closemessage
	setobjectxyperm LOCALID_TEERTH_MYTH_MEW, 30, 28
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 30, TeerthParking_EventScript_RevealMew
	goto_if_ne VAR_0x8005, 28, TeerthParking_EventScript_RevealMew
	setobjectxyperm LOCALID_TEERTH_MYTH_MEW, 34, 28
TeerthParking_EventScript_RevealMew::
	clearflag FLAG_TEERTH_HIDE_MEW
	addobject LOCALID_TEERTH_MYTH_MEW
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
	waitmoncry
	msgbox TeerthParking_Text_Mew, MSGBOX_DEFAULT
	setflag FLAG_TEMP_6
	setwildbattle SPECIES_MEW, 20
	dowildbattle
	clearflag FLAG_TEMP_6
	specialvar VAR_RESULT, GetBattleOutcome
	setflag FLAG_TEERTH_HIDE_MEW
	removeobject LOCALID_TEERTH_MYTH_MEW
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, TeerthParking_EventScript_MewDone
	setflag FLAG_TEERTH_MEW_DEFEATED
	msgbox TeerthParking_Text_MewDefeated, MSGBOX_DEFAULT
TeerthParking_EventScript_MewDone::
	releaseall
	end

TeerthParking_EventScript_MewAlreadyDefeated::
	msgbox TeerthParking_Text_EmptyTruck, MSGBOX_DEFAULT
	releaseall
	end

TeerthParking_EventScript_ParkedCar::
	msgbox TeerthParking_Text_ParkedCar, MSGBOX_SIGN
	end

TeerthParking_EventScript_CinemaSign::
	msgbox TeerthParking_Text_CinemaSign, MSGBOX_SIGN
	end

TeerthParking_EventScript_PizzaSign::
	msgbox TeerthParking_Text_PizzaSign, MSGBOX_SIGN
	end

TeerthParking_EventScript_KumonSign::
	msgbox TeerthParking_Text_KumonSign, MSGBOX_SIGN
	end

TeerthParking_EventScript_Mew::
	msgbox TeerthParking_Text_Mew, MSGBOX_DEFAULT
	end

TeerthParking_Text_Guide:
	.string "TEERTH's in the parked red car near\n"
	.string "the top right of the parking lot.\p"
	.string "Maybe his treasured game ball could\n"
	.string "help you get his attention.\p"
	.string "I hear COACH STEEB has it. Try\n"
	.string "looking around for him!$"

TeerthParking_Text_GuideVictory:
	.string "Congratulations, champ! You beat\n"
	.string "TEERTH and earned the LEASH BADGE!\p"
	.string "That's a victory worth celebrating!$"

TeerthParking_Text_TheaterGirl:
	.string "GIRL: Hurry! Something's wrong at\n"
	.string "the theater! Come quickly!$"

TeerthParking_Text_CheckTheater:
	.string "{PLAYER}: I better go check out\n"
	.string "what's wrong with the theater.$"

TeerthParking_Text_TrainerEmerges:
	.string "A TRAINER steps out of the car!$"

TeerthParking_Text_SteebDefeat:
	.string "I'll never make it out of my mom's\n"
	.string "basement at this rate!$"

TeerthParking_Text_AshnaDefeat:
	.string "Maybe if I weren't so dry, I'd be\n"
	.string "the one in the car with Teerth\l"
	.string "right now.$"

TeerthParking_Text_TrainerDefeat:
	.string "You got me!$"

TeerthParking_Text_CarDone:
	.string "There's nothing else in this car.$"

TeerthParking_Text_FoundGummies:
	.string "Here, take TEERTH's missing\n"
	.string "gummies. They might come in handy.$"

TeerthParking_Text_BossLocked:
	.string "TEERTH: MMMMMHHH, AAAAHHHH!\n"
	.string "Keep goiiiinnnggg!\p"
	.string "GIRL: Yeah, you like that,\n"
	.string "don't you?\p"
	.string "The car is locked, but it's\n"
	.string "probably better that way.$"

TeerthParking_Text_Interrupted:
	.string "{PLAYER}: AAGH! This seems reversed!\p"
	.string "What's that thing on her waist??$"

TeerthParking_Text_BossIntro:
	.string "GIRL: How rude! You could have\n"
	.string "knocked first!\p"
	.string "We're going to have to battle you\n"
	.string "to teach you some manners!\p"
	.string "Isn't that right, TEERTH?\p"
	.string "TEERTH: Yes, Mommy.\p"
	.string "TEERTH: You helped all three shops?\n"
	.string "Fine, let's battle!$"

TeerthParking_Text_BossDefeat:
	.string "TEERTH: Whoa… nice battle.$"

TeerthParking_Text_PartnerBadge:
	.string "GIRL: Ughhh! I can't take this!\n"
	.string "Here you go. Take the badge!$"

TeerthParking_Text_ReceivedLeashBadge:
	.string "{PLAYER} received the LEASH BADGE\n"
	.string "from TEERTH's girlfriend!$"

TeerthParking_Text_BossDone:
	.string "TEERTH: Thanks for finding those.$"

TeerthParking_Text_MythTruck:
	.string "Something is hiding under the truck…$"

TeerthParking_Text_Mew:
	.string "MEW popped out from under the truck!\p"
	.string "MEW: Mew!$"

TeerthParking_Text_MewDefeated:
	.string "MEW slipped away after the battle.$"

TeerthParking_Text_EmptyTruck:
	.string "There's nothing under the truck now.$"

TeerthParking_Text_ParkedCar:
	.string "It's an unattended parked car.$"

TeerthParking_Text_CinemaSign:
	.string "MONTGOMERY CINEMAS$"

TeerthParking_Text_PizzaSign:
	.string "BENIAMINO'S CUCINA & PIZZA$"

TeerthParking_Text_KumonSign:
	.string "KUMON$"
