LateNight_EventScript_MauvilleScientist::
	lock
	faceplayer
	goto_if_set FLAG_LNS_ELECTIVIRE_GIFT_RECEIVED, LateNight_EventScript_MauvilleWarp
	msgbox LateNight_Text_MauvilleScientist, MSGBOX_DEFAULT
	checkitem ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, TRUE, LateNight_EventScript_ElectivireGiftReady
	checkitemspace ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, FALSE, LateNight_EventScript_NoMegaRingSpace
LateNight_EventScript_ElectivireGiftReady:
	call LateNight_EventScript_GiveElectivireMon
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, LateNight_EventScript_MauvilleGiftDone
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, LateNight_EventScript_MauvilleGiftDone
	msgbox LateNight_Text_MauvilleNoRoom, MSGBOX_DEFAULT
	release
	end

LateNight_EventScript_MauvilleGiftDone:
	setflag FLAG_LNS_ELECTIVIRE_GIFT_RECEIVED
	checkitem ITEM_MEGA_RING
	call_if_eq VAR_RESULT, FALSE, LateNight_EventScript_GiveMegaRing
	msgbox LateNight_Text_MauvilleGift, MSGBOX_DEFAULT
LateNight_EventScript_MauvilleWarp:
	msgbox LateNight_Text_ChooseTeleport, MSGBOX_DEFAULT
	multichoice 0, 0, MULTI_LATE_NIGHT_TELEPORT, FALSE
	goto_if_eq VAR_RESULT, 0, LateNight_EventScript_TeleportPetalburg
	goto_if_eq VAR_RESULT, 1, LateNight_EventScript_TeleportTeerth
	goto_if_eq VAR_RESULT, 2, LateNight_EventScript_TeleportNihaalScene
	goto_if_eq VAR_RESULT, 3, LateNight_EventScript_TeleportPetalburgEntrance
	goto_if_eq VAR_RESULT, 4, LateNight_EventScript_TeleportRustboroGym
	goto_if_eq VAR_RESULT, 5, LateNight_EventScript_TeleportLavaridge
	release
	end

LateNight_EventScript_GiveMegaRing:
	additem ITEM_MEGA_RING
	return

@ Message-free helper, also exercised by the engine party/PC gift tests.
LateNight_EventScript_GiveElectivireMon::
	givemon SPECIES_ELECTIVIRE, 100, item=ITEM_ELECTIVIRITE, move1=MOVE_THUNDER_PUNCH, move2=MOVE_ICE_PUNCH, move3=MOVE_EARTHQUAKE, move4=MOVE_REST
	return

LateNight_EventScript_NoMegaRingSpace:
	msgbox LateNight_Text_NoMegaRingSpace, MSGBOX_DEFAULT
	release
	end

LateNight_EventScript_TeleportPetalburg:
	msgbox LateNight_Text_PetalburgWarp, MSGBOX_DEFAULT
	clearflag FLAG_TEERTH_RETURN_TO_MAUVILLE
	clearflag FLAG_TEERTH_RETURN_TO_PETALBURG
	warp MAP_PETALBURG_CITY, 14, 10
	waitstate
	release
	end

LateNight_EventScript_TeleportTeerth:
	msgbox LateNight_Text_TeerthWarp, MSGBOX_DEFAULT
	setflag FLAG_TEERTH_PROJECTOR_FIXED
	setflag FLAG_TEERTH_GAME_BALL_RECEIVED
	setflag FLAG_TEERTH_HIRSH_DEFEATED
	setflag FLAG_TEERTH_ASHNA_DEFEATED
	setflag FLAG_TEERTH_HIDE_MAGNETON
	setflag FLAG_TEERTH_GUMMIES_RECEIVED
	setflag FLAG_TEERTH_CAR_KEYS_RECEIVED
	setflag FLAG_TEERTH_THEATER_ALERT_DONE
	settrainerflag TRAINER_TEERTH_PROJECTOR_ASHNA
	settrainerflag TRAINER_TEERTH_KUMON_HIRSH
	checkitem ITEM_TEERTH_CAR_KEYS
	goto_if_eq VAR_RESULT, TRUE, LateNight_EventScript_TeerthWarpReady
	additem ITEM_TEERTH_CAR_KEYS
LateNight_EventScript_TeerthWarpReady:
	clearflag FLAG_TEERTH_RETURN_TO_MAUVILLE
	setflag FLAG_TEERTH_RETURN_TO_PETALBURG
	special HealPlayerParty
	warp MAP_TEERTH_PARKING, 23, 15
	waitstate
	applymovement OBJ_EVENT_ID_PLAYER, LateNight_Movement_FaceTeerthCar
	waitmovement 0
	release
	end

LateNight_EventScript_TeleportNihaalScene:
	msgbox LateNight_Text_NihaalSceneWarp, MSGBOX_DEFAULT
	@ Debug checkpoint: only Nihaal's encounters and this story replay.
	call NihaalGallery_EventScript_PrepareCheckpoint
	special HealPlayerParty
	warp MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F, 8, 5
	waitstate
	releaseall
	end

LateNight_Movement_FaceTeerthCar:
	face_right
	step_end

LateNight_EventScript_TeleportPetalburgEntrance:
	msgbox LateNight_Text_PetalburgEntranceWarp, MSGBOX_DEFAULT
	warp MAP_ROUTE102, 0, 8
	waitstate
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	release
	end

LateNight_Text_PetalburgEntranceWarp:
	.string "SCIENTIST: One step from PETALBURG!\n"
	.string "Head left to enter the city.$"

LateNight_EventScript_TeleportRustboroGym:
	msgbox LateNight_Text_RustboroGymWarp, MSGBOX_DEFAULT
	warp MAP_RUSTBORO_CITY, 27, 20
	waitstate
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	release
	end

@ Post-SAKSHAM shortcut for testing the town's new dialogue: puts the game in
@ the state as if SAKSHAM had already been beaten (VAR_LAB_SAKSHAM_DEFEATED),
@ then warps to LAVARIDGE, any time.
LateNight_EventScript_TeleportLavaridge:
	setvar VAR_LAB_SAKSHAM_DEFEATED, 1
	msgbox LateNight_Text_LavaridgeWarp, MSGBOX_DEFAULT
	@ On the path right in front of the GYM entrance.
	warp MAP_LAVARIDGE_TOWN, 18, 17
	waitstate
	release
	end

LateNight_Text_RustboroGymWarp:
	.string "SCIENTIST: Off to RUSTBORO GYM!\n"
	.string "Head inside for the monitor room.$"

LateNight_Text_LavaridgeWarp:
	.string "SCIENTIST: Off to LAVARIDGE TOWN!\n"
	.string "The agents are gone. Enjoy it.$"

LateNight_Text_MauvilleScientist:
	.string "SCIENTIST: I have a powerful partner\n"
	.string "for your trip to PETALBURG CITY!$"
LateNight_Text_MauvilleGift:
	.string "{PLAYER} received a Lv. 100 ELECTIVIRE\n"
	.string "holding ELECTIVIRITE!\p"
	.string "Use its Mega Stone and the MEGA RING\n"
	.string "to Mega Evolve it in battle.$"
LateNight_Text_MauvilleNoRoom:
	.string "There's no room for ELECTIVIRE. Make\n"
	.string "some space, then come back.$"
LateNight_Text_NoMegaRingSpace:
	.string "Make room in your Bag for the\n"
	.string "MEGA RING, then come back.$"
LateNight_Text_PetalburgWarp:
	.string "SCIENTIST: Off to PETALBURG CITY!$"

LateNight_Text_ChooseTeleport:
	.string "SCIENTIST: Where would you like to\n"
	.string "go? The car shortcut completes\l"
	.string "TEERTH's errands for you.$"
LateNight_Text_TeerthWarp:
	.string "SCIENTIST: Your team's healed, and\n"
	.string "TEERTH's prerequisites are met!\p"
	.string "Talk to the red car to battle him.$"

LateNight_Text_NihaalSceneWarp:
	.string "SCIENTIST: Skipping to after the\n"
	.string "BUZZWOLE and GROWLITHE fight!\p"
	.string "NIHAAL's story scene will start.\n"
	.string "This option also lets you replay it.$"

ElectivireTester_EventScript_Battle::
	call ElectivireTester_AskForBattle
	goto_if_eq VAR_RESULT, NO, ElectivireTester_Done
	@ Explicit object binding, force-repeat enabled. Never use local ID 0.
	trainerbattle LOCALID_HOME_ELECTIVIRE_TESTER, TRAINER_ELECTIVIRE_TESTER, NULL, ElectivireTester_Text_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, TRUE, FALSE, FALSE, TRUE
	goto ElectivireTester_AfterBattle

ElectivireTester_EventScript_Bedroom::
	call ElectivireTester_AskForBattle
	goto_if_eq VAR_RESULT, NO, ElectivireTester_Done
	trainerbattle LOCALID_BEDROOM_ELECTIVIRE_TESTER, TRAINER_ELECTIVIRE_TESTER, NULL, ElectivireTester_Text_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, TRUE, FALSE, FALSE, TRUE
ElectivireTester_AfterBattle:
	msgbox ElectivireTester_Text_Rematch, MSGBOX_DEFAULT
ElectivireTester_Done:
	releaseall
	end

ElectivireTester_AskForBattle:
	lockall
	faceplayer
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_eq VAR_RESULT, 0, ElectivireTester_NoPokemon
	msgbox ElectivireTester_Text_Invite, MSGBOX_YESNO
	closemessage
	return

ElectivireTester_NoPokemon:
	msgbox ElectivireTester_Text_NoPokemon, MSGBOX_DEFAULT
	setvar VAR_RESULT, NO
	return

ElectivireTester_Text_Invite:
	.string "MEGA TESTER: Want to see my\n"
	.string "ELECTIVIRE Mega Evolve from the front?\p"
	.string "It only uses CELEBRATE, so take\n"
	.string "your time checking out its new look.$"
ElectivireTester_Text_Defeat:
	.string "How did its new look turn out?$"
ElectivireTester_Text_Rematch:
	.string "Talk to me anytime for another\n"
	.string "Mega Evolution test!$"
ElectivireTester_Text_NoPokemon:
	.string "Bring a healthy POKéMON first,\n"
	.string "then we can test Mega Evolution.$"

LateNight_EventScript_SecretFridge::
	lockall
	goto_if_set FLAG_UNUSED_0x030, LateNight_EventScript_SecretFridgeEmpty
	msgbox LateNight_Text_SecretFridge, MSGBOX_DEFAULT
	givemon SPECIES_MEWTWO, 100, move1=MOVE_PSYCHIC, move2=MOVE_RECOVER, move3=MOVE_BARRIER, move4=MOVE_AMNESIA
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, LateNight_EventScript_SecretMewtwoParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, LateNight_EventScript_SecretMewtwoPC
	msgbox LateNight_Text_SecretMewtwoNoRoom, MSGBOX_DEFAULT
	releaseall
	end

LateNight_EventScript_SecretMewtwoParty::
	setflag FLAG_UNUSED_0x030
	msgbox LateNight_Text_SecretMewtwoParty, MSGBOX_DEFAULT
	releaseall
	end

LateNight_EventScript_SecretMewtwoPC::
	setflag FLAG_UNUSED_0x030
	msgbox LateNight_Text_SecretMewtwoPC, MSGBOX_DEFAULT
	releaseall
	end

LateNight_EventScript_SecretFridgeEmpty::
	msgbox LateNight_Text_SecretFridgeEmpty, MSGBOX_DEFAULT
	releaseall
	end

LateNight_Text_SecretFridge:
	.string "There's a POKé BALL in the fridge!$"
LateNight_Text_SecretMewtwoParty:
	.string "{PLAYER} found a Lv. 100 MEWTWO!$"
LateNight_Text_SecretMewtwoPC:
	.string "{PLAYER} found a Lv. 100 MEWTWO!\p"
	.string "MEWTWO was sent to the PC.$"
LateNight_Text_SecretMewtwoNoRoom:
	.string "There's no room for MEWTWO.\n"
	.string "Come back after making some space.$"
LateNight_Text_SecretFridgeEmpty:
	.string "Just food in the fridge now.$"

LittlerootTown_BrendansHouse_1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, LittlerootTown_BrendansHouse_1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, LittlerootTown_BrendansHouse_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LittlerootTown_BrendansHouse_1F_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, ElectivireTester_OnResume
	.byte 0

Demo_EventScript_Surya::
	goto_if_set FLAG_UNUSED_0x028, Demo_EventScript_SuryaBattle
	msgbox Demo_Text_StarterTeam, MSGBOX_NPC
	givemon SPECIES_TREECKO, 100, ITEM_NONE
	givemon SPECIES_TORCHIC, 100, ITEM_NONE
	givemon SPECIES_MUDKIP, 100, ITEM_NONE
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_UNUSED_0x028
Demo_EventScript_SuryaBattle::
	trainerbattle_single TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxanneIntro, RustboroCity_Gym_Text_RoxanneDefeat, RustboroCity_Gym_EventScript_RoxanneDefeated, NO_MUSIC
	msgbox Demo_Text_AfterBattle, MSGBOX_NPC
	end

Demo_Text_StarterTeam:
	.string "SURYA: Hey! I brought you a team\n"
	.string "so we can battle right away!$"

Demo_Text_AfterBattle:
	.string "SURYA: Thanks for testing my team!$"

Demo_EventScript_MomTreecko::
	msgbox LateNightOpening_Text_MomDirections, MSGBOX_NPC
	end

LateNightOpening_Text_MomDirections:
	.string "MOM: 206 is dangerous. If you're\n"
	.string "going to NIHAAL's house, get a\l"
	.string "POKéMON from the professor first!$"

LittlerootTown_BrendansHouse_1F_OnLoad:
	call_if_lt VAR_LITTLEROOT_INTRO_STATE, 6, LittlerootTown_BrendansHouse_1F_EventScript_SetMovingBoxes
	call_if_set FLAG_RECEIVED_RUNNING_SHOES, LittlerootTown_BrendansHouse_1F_EventScript_CheckShowShoesManual
	end

LittlerootTown_BrendansHouse_1F_EventScript_SetMovingBoxes::
	setmetatile 5, 4, METATILE_BrendansMaysHouse_MovingBox_Open, TRUE
	setmetatile 5, 2, METATILE_BrendansMaysHouse_MovingBox_Closed, TRUE
	return

LittlerootTown_BrendansHouse_1F_EventScript_CheckShowShoesManual::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual
	return

LittlerootTown_BrendansHouse_1F_EventScript_ShowRunningShoesManual::
	setmetatile 3, 7, METATILE_BrendansMaysHouse_BookOnTable, TRUE
	return

LittlerootTown_BrendansHouse_1F_OnTransition:
	setvar VAR_TEMP_2, 0
	call_if_eq VAR_LITTLEROOT_INTRO_STATE, 3, LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToDoor
	call_if_eq VAR_LITTLEROOT_INTRO_STATE, 5, LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToStairs
	call_if_eq VAR_LITTLEROOT_INTRO_STATE, 6, LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToTV
	end

LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToStairs::
	setobjectxyperm LOCALID_PLAYERS_HOUSE_1F_MOM, 8, 4
	setobjectmovementtype LOCALID_PLAYERS_HOUSE_1F_MOM, MOVEMENT_TYPE_FACE_UP
	return

LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToTV::
	setobjectxyperm LOCALID_PLAYERS_HOUSE_1F_MOM, 4, 5
	setobjectmovementtype LOCALID_PLAYERS_HOUSE_1F_MOM, MOVEMENT_TYPE_FACE_UP
	return

LittlerootTown_BrendansHouse_1F_EventScript_MoveMomToDoor::
	setobjectxyperm LOCALID_PLAYERS_HOUSE_1F_MOM, 9, 8
	setobjectmovementtype LOCALID_PLAYERS_HOUSE_1F_MOM, MOVEMENT_TYPE_FACE_UP
	return

@ Many of the below scripts have no gender check because they assume youre in the correct house
@ The below SS Ticket script uses Mays house state by accident(?), but theyre both set identically after the intro
LittlerootTown_BrendansHouse_1F_OnFrame:
	map_script_2 VAR_TEMP_2, 0, ElectivireTester_FirstFrame
	map_script_2 VAR_TEMP_1, 0, LateNightOpening_EventScript_MomDirections
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 3, LittlerootTown_BrendansHouse_1F_EventScript_EnterHouseMovingIn
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 5, LittlerootTown_BrendansHouse_1F_EventScript_GoUpstairsToSetClock
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 6, LittlerootTown_BrendansHouse_1F_EventScript_PetalburgGymReport
	map_script_2 VAR_LITTLEROOT_HOUSES_STATE_MAY, 1, LittlerootTown_BrendansHouse_1F_EventScript_YoureNewNeighbor
	map_script_2 VAR_LITTLEROOT_HOUSES_STATE_MAY, 3, PlayersHouse_1F_EventScript_GetSSTicketAndSeeLatiTV
	.2byte 0

ElectivireTester_OnResume:
	@ Arm a live-field migration; do not allocate sprites during resume.
	setvar VAR_TEMP_2, 0
	end

ElectivireTester_FirstFrame:
	setvar VAR_TEMP_2, 1
	special ElectivireTester_EnsureObject
	end

LateNightOpening_EventScript_MomDirections::
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_UNUSED_0x02D, LateNightOpening_EventScript_MomDirectionsDone
	lockall
	msgbox LateNightOpening_Text_MomDirections, MSGBOX_DEFAULT
	setflag FLAG_UNUSED_0x02D
	releaseall
	end

LateNightOpening_EventScript_MomDirectionsDone::
	end

LittlerootTown_BrendansHouse_1F_EventScript_GoUpstairsToSetClock::
	lockall
	msgbox PlayersHouse_1F_Text_GoSetTheClock, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PushTowardStairs
	applymovement LOCALID_PLAYERS_HOUSE_1F_MOM, LittlerootTown_BrendansHouse_1F_Movement_PushTowardStairs
	waitmovement 0
	warp MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 7, 1
	waitstate
	releaseall
	end

LittlerootTown_BrendansHouse_1F_Movement_PushTowardStairs:
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_EventScript_EnterHouseMovingIn::
	lockall
	setvar VAR_0x8004, LOCALID_PLAYERS_HOUSE_1F_MOM
	setvar VAR_0x8005, MALE
	goto PlayersHouse_1F_EventScript_EnterHouseMovingIn
	end

LittlerootTown_BrendansHouse_1F_EventScript_PetalburgGymReport::
	lockall
	setvar VAR_0x8004, MALE
	setvar VAR_0x8005, LOCALID_PLAYERS_HOUSE_1F_MOM
	goto PlayersHouse_1F_EventScript_PetalburgGymReportMale
	end

LittlerootTown_BrendansHouse_1F_EventScript_YoureNewNeighbor::
	lockall
	playse SE_PIN
	applymovement LOCALID_RIVALS_HOUSE_1F_MOM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RIVALS_HOUSE_1F_MOM, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_RIVALS_HOUSE_1F_MOM, LittlerootTown_BrendansHouse_1F_Movement_RivalMomApproach
	waitmovement 0
	special GetRivalSonDaughterString
	msgbox RivalsHouse_1F_Text_OhYoureTheNewNeighbor, MSGBOX_DEFAULT
	setflag FLAG_MET_RIVAL_MOM
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2
	releaseall
	end

LittlerootTown_BrendansHouse_1F_Movement_RivalMomApproach:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

LittlerootTown_BrendansHouse_1F_EventScript_GoSeeRoom::
	lockall
	setvar VAR_0x8004, LOCALID_PLAYERS_HOUSE_1F_MOM
	setvar VAR_0x8005, MALE
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto PlayersHouse_1F_EventScript_MomGoSeeRoom
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival0::
	lockall
	setvar VAR_0x8008, 0
	goto LittlerootTown_BrendansHouse_1F_EventScript_MeetRival
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival1::
	lockall
	setvar VAR_0x8008, 1
	goto LittlerootTown_BrendansHouse_1F_EventScript_MeetRival
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival2::
	lockall
	setvar VAR_0x8008, 2
	goto LittlerootTown_BrendansHouse_1F_EventScript_MeetRival
	end

LittlerootTown_BrendansHouse_1F_EventScript_MeetRival::
	playse SE_EXIT
	delay 10
	addobject LOCALID_RIVALS_HOUSE_1F_RIVAL
	delay 30
	playse SE_PIN
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, Common_Movement_Delay48
	waitmovement 0
	call_if_ne VAR_0x8008, 1, LittlerootTown_BrendansHouse_1F_EventScript_PlayerFaceBrendan
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	call_if_eq VAR_0x8008, 0, LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer0
	call_if_eq VAR_0x8008, 1, LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer1
	call_if_eq VAR_0x8008, 2, LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer2
	msgbox RivalsHouse_1F_Text_BrendanWhoAreYou, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs0
	call_if_eq VAR_0x8008, 1, LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs1
	call_if_eq VAR_0x8008, 2, LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs2
	playse SE_EXIT
	removeobject LOCALID_RIVALS_HOUSE_1F_RIVAL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_BRENDAN
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	delay 30
	setvar VAR_LITTLEROOT_RIVAL_STATE, 3
	setvar VAR_LITTLEROOT_TOWN_STATE, 1
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LittlerootTown_BrendansHouse_1F_EventScript_PlayerFaceBrendan::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer0::
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer0
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer1::
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer1
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanApproachPlayer2::
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer2
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer0:
	walk_in_place_faster_left
	walk_left
	walk_in_place_faster_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer1:
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanApproachPlayer2:
	walk_in_place_faster_right
	walk_right
	walk_in_place_faster_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs0::
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit0
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs0
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs1::
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit1
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs1
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_EventScript_BrendanGoUpstairs2::
	applymovement LOCALID_PLAYER, LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit2
	applymovement LOCALID_RIVALS_HOUSE_1F_RIVAL, LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs2
	waitmovement 0
	return

LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit0:
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit1:
	delay_16
	delay_8
	walk_in_place_faster_right
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_PlayerWatchBrendanExit2:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs0:
	walk_in_place_faster_right
	walk_right
	walk_in_place_faster_up
	walk_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs1:
	walk_in_place_faster_right
	walk_right
	walk_in_place_faster_up
	walk_up
	walk_up
	walk_in_place_faster_left
	walk_left
	walk_in_place_faster_up
	walk_up
	step_end

LittlerootTown_BrendansHouse_1F_Movement_BrendanGoUpstairs2:
	walk_in_place_faster_left
	walk_left
	walk_in_place_faster_up
	walk_up
	walk_up
	step_end

PlayersHouse_1F_Text_IsntItNiceInHere:
	.string "MOM: See, {PLAYER}?\n"
	.string "Isn't it nice in here, too?$"

PlayersHouse_1F_Text_MoversPokemonGoSetClock:
	.string "The mover's POKéMON do all the work\n"
	.string "of moving us in and cleaning up after.\l"
	.string "This is so convenient!\p"
	.string "{PLAYER}, your room is upstairs.\n"
	.string "Go check it out, dear!\p"
	.string "DAD bought you a new clock to mark\n"
	.string "our move here.\l"
	.string "Don't forget to set it!$"

PlayersHouse_1F_Text_ArentYouInterestedInRoom:
	.string "MOM: Well, {PLAYER}?\p"
	.string "Aren't you interested in seeing your\n"
	.string "very own room?$"

PlayersHouse_1F_Text_GoSetTheClock:
	.string "MOM: {PLAYER}.\p"
	.string "Go set the clock in your room, honey.$"

PlayersHouse_1F_Text_OhComeQuickly:
	.string "MOM: Oh! {PLAYER}, {PLAYER}!\n"
	.string "Quick! Come quickly!$"

PlayersHouse_1F_Text_MaybeDadWillBeOn:
	.string "MOM: Look! It's PETALBURG GYM!\n"
	.string "Maybe DAD will be on!$"

PlayersHouse_1F_Text_ItsOverWeMissedHim:
	.string "MOM: Oh… It's over.\p"
	.string "I think DAD was on, but we missed him.\n"
	.string "Too bad.$"

PlayersHouse_1F_Text_GoIntroduceYourselfNextDoor:
	.string "Oh, yes.\n"
	.string "One of DAD's friends lives in town.\p"
	.string "PROF. RAMA BULUSU is his name.\p"
	.string "He lives right next door, so you should\n"
	.string "go over and introduce yourself.$"

PlayersHouse_1F_Text_SeeYouHoney:
	.string "MOM: See you, honey!$"

PlayersHouse_1F_Text_DidYouMeetProfBirch:
	.string "MOM: Did you introduce yourself to\n"
	.string "PROF. RAMA BULUSU?$"

PlayersHouse_1F_Text_YouShouldRestABit:
	.string "MOM: How are you doing, {PLAYER}?\n"
	.string "You look a little tired.\p"
	.string "I think you should rest a bit.$"

PlayersHouse_1F_Text_TakeCareHoney:
	.string "MOM: Take care, honey!$"

PlayersHouse_1F_Text_GotDadsBadgeHeresSomethingFromMom:
	.string "MOM: Oh? Did DAD give you that BADGE?\p"
	.string "Then here's something from your MOM!$"

PlayersHouse_1F_Text_DontPushYourselfTooHard:
	.string "Don't push yourself too hard, dear.\n"
	.string "You can always come home.\p"
	.string "Go for it, honey!$"

PlayersHouse_1F_Text_IsThatAPokenav:
	.string "MOM: What is that, honey? A POKéNAV?\n"
	.string "Someone from DEVON gave it to you?\p"
	.string "Well, honey, how about registering\n"
	.string "your mom?\p"
	.string "… … …$"

PlayersHouse_1F_Text_RegisteredMom:
	.string "Registered MOM\n"
	.string "in the POKéNAV.$"

PlayersHouse_1F_Text_Vigoroth1:
	.string "Fugiiiiih!$"

PlayersHouse_1F_Text_Vigoroth2:
	.string "Huggoh, uggo uggo…$"

PlayersHouse_1F_Text_ReportFromPetalburgGym:
	.string "INTERVIEWER: …We brought you this\n"
	.string "report from in front of PETALBURG GYM.$"

PlayersHouse_1F_Text_TheresAMovieOnTV:
	.string "There is a movie on TV.\p"
	.string "Two men are dancing on a big piano\n"
	.string "keyboard.\p"
	.string "Better get going!$"

PlayersHouse_1F_Text_RunningShoesManual:
	.string "It's the instruction booklet for the\n"
	.string "RUNNING SHOES.\p"
	.string "“Press the B Button to run while\n"
	.string "wearing your RUNNING SHOES.\p"
	.string "“Lace up your RUNNING SHOES and hit\n"
	.string "the road running!”$"

PlayersHouse_1F_Text_TicketFromBrineyCameForYou:
	.string "DAD: Hm?\p"
	.string "Hey, it's {PLAYER}!\p"
	.string "It's been a while since I saw you,\n"
	.string "but you look…stronger, somehow.\p"
	.string "That's the impression I get.\n"
	.string "But your old man hasn't given up yet!\p"
	.string "Oh, yes, I have something for you.\n"
	.string "This came to you from someone named\l"
	.string "SULLIVAN.$"

PlayersHouse_1F_Text_PortsInSlateportLilycove:
	.string "DAD: Hm, a TICKET for a ferry?\p"
	.string "If I recall, there are ferry ports in\n"
	.string "SLATEPORT and LILYCOVE.$"

PlayersHouse_1F_Text_BetterGetBackToGym:
	.string "I'd better get back to PETALBURG GYM.\p"
	.string "MOM, thanks for looking after the house\n"
	.string "while I'm away.$"

PlayersHouse_1F_Text_DadShouldStayLonger:
	.string "MOM: That DAD of yours…\p"
	.string "He comes home for the first time in a\n"
	.string "while, but all he talks about is POKéMON.\p"
	.string "He should relax and stay a little longer.$"

PlayersHouse_1F_Text_IsThatABreakingStory:
	.string "MOM: Is that a breaking news story?$"

PlayersHouse_1F_Text_LatiEmergencyNewsFlash:
	.string "We bring you this emergency\n"
	.string "news flash!\p"
	.string "In various HOENN locales, there have\n"
	.string "been reports of a BZZT…colored\l"
	.string "POKéMON in flight.\p"
	.string "The identity of this POKéMON is\n"
	.string "currently unknown.\p"
	.string "We now return you to the regular\n"
	.string "movie program.$"

PlayersHouse_1F_Text_WhatColorDidTheySay:
	.string "MOM: {PLAYER}, did you catch that?\p"
	.string "What color did the announcer say\n"
	.string "that POKéMON was?$"

PlayersHouse_1F_Text_StillUnknownPokemon:
	.string "MOM: Well, isn't that something!\n"
	.string "There are still unknown POKéMON.$"
