@ Gym Tester: a development NPC in the player's bedroom (the New Game start).
@ Each gym adds checkpoints here so playtesters can jump straight to a section
@ on any build and any fresh save. Remove the NPC from the bedroom map for release.

GymTester_EventScript_Tester::
	lock
	faceplayer
	msgbox GymTester_Text_Intro, MSGBOX_DEFAULT
	dynmultipush GymTester_Text_Route111Brushfire, 19
	dynmultipush GymTester_Text_Route110Surya, 18
	dynmultipush GymTester_Text_Todd, 17
	dynmultipush GymTester_Text_AahilAmbush, 16
	dynmultipush GymTester_Text_TitosDeli, 15
	dynmultipush GymTester_Text_Supra, 14
	dynmultipush GymTester_Text_Flygon, 13
	dynmultipush GymTester_Text_Gym1Entrance, 3
	dynmultipush GymTester_Text_Gym1BeforeNihaal, 8
	dynmultipush GymTester_Text_Gym2Entrance, 0
	dynmultipush GymTester_Text_Gym2BeforeSid, 1
	dynmultipush GymTester_Text_Gym2SkyBird, 4
	dynmultipush GymTester_Text_Gym3Outside, 10
	dynmultipush GymTester_Text_Gym3Entrance, 11
	dynmultipush GymTester_Text_Gym3BeforeNipun, 12
	dynmultipush GymTester_Text_SakshamLab, 5
	dynmultipush GymTester_Text_SakshamBeforeBoss, 9
	dynmultipush GymTester_Text_SkyBirdRide, 7
	dynmultipush GymTester_Text_Cancel, 2
	dynmultistack 0, 0, FALSE, 6, FALSE, 19, NULL
	switch VAR_RESULT
	case 19, GymTester_EventScript_Route111Brushfire
	case 18, GymTester_EventScript_Route110Surya
	case 17, GymTester_EventScript_Todd
	case 16, GymTester_EventScript_AahilAmbush
	case 15, GymTester_EventScript_TitosDeli
	case 14, GymTester_EventScript_Supra
	case 13, GymTester_EventScript_Flygon
	case 3, GymTester_EventScript_Gym1Entrance
	case 8, GymTester_EventScript_Gym1BeforeNihaal
	case 0, GymTester_EventScript_Gym2Entrance
	case 1, GymTester_EventScript_Gym2BeforeSid
	case 4, GymTester_EventScript_Gym2SkyBird
	case 10, GymTester_EventScript_Gym3Outside
	case 11, GymTester_EventScript_Gym3Entrance
	case 12, GymTester_EventScript_Gym3BeforeNipun
	case 5, GymTester_EventScript_SakshamLab
	case 9, GymTester_EventScript_SakshamBeforeBoss
	case 7, GymTester_EventScript_SkyBirdRide
	release
	end

GymTester_EventScript_Route111Brushfire:
	getpartysize
	call_if_eq VAR_RESULT, 0, GymTester_EventScript_GiveRoute110Flygon
	settrainerflag TRAINER_NIPUN
	clearflag FLAG_ROUTE111_BRUSHFIRE_CLEARED
	cleartrainerflag TRAINER_GALLERY_ROUTE111_1
	cleartrainerflag TRAINER_GALLERY_ROUTE111_2
	setvar VAR_TEMP_4, 0
	special HealPlayerParty
	warp MAP_ROUTE111, 18, 105
	waitstate
	turnobject LOCALID_PLAYER, DIR_NORTH
	release
	end

GymTester_EventScript_Route110Surya:
	getpartysize
	call_if_eq VAR_RESULT, 0, GymTester_EventScript_GiveRoute110Flygon
	setvar VAR_STARTER_MON, 0
	setvar VAR_UNUSED_0x40F7, SPECIES_TRAPINCH
	special HealPlayerParty
	clearflag FLAG_HIDE_ROUTE_110_RIVAL
	setvar VAR_ROUTE110_STATE, 0
	warp MAP_ROUTE110, 34, 57
	waitstate
	turnobject LOCALID_PLAYER, DIR_NORTH
	release
	end

GymTester_EventScript_GiveRoute110Flygon:
	givemon SPECIES_VIBRAVA, 24, move1=MOVE_DRAGON_BREATH, move2=MOVE_BULLDOZE, move3=MOVE_BUG_BITE, move4=MOVE_ROCK_SLIDE
	givemon SPECIES_CROBAT, 23, move1=MOVE_AIR_CUTTER, move2=MOVE_BITE, move3=MOVE_POISON_FANG, move4=MOVE_QUICK_ATTACK
	givemon SPECIES_HOUNDOOM, 23, move1=MOVE_FLAMETHROWER, move2=MOVE_CRUNCH, move3=MOVE_SLUDGE_BOMB, move4=MOVE_ROAR
	setflag FLAG_SYS_POKEMON_GET
	return

GymTester_EventScript_Todd:
	getpartysize
	call_if_eq VAR_RESULT, 0, GymTester_EventScript_AahilTestTeam
	special HealPlayerParty
	clearflag FLAG_RECEIVED_POKENAV
	clearflag FLAG_TODD_GUARD_LEFT
	clearflag FLAG_TODD_PEEKO_RESCUED
	cleartrainerflag TRAINER_GRUNT_RUSTURF_TUNNEL
	checkitem ITEM_GALLERY_KEY
	call_if_eq VAR_RESULT, TRUE, GymTester_EventScript_ToddRemoveKey
	setvar VAR_TODD_STORY_STATE, 0
	warp MAP_RUSTBORO_CITY, 26, 21
	waitstate
	turnobject LOCALID_PLAYER, DIR_NORTH
	release
	end

GymTester_EventScript_ToddRemoveKey:
	removeitem ITEM_GALLERY_KEY
	return

GymTester_EventScript_AahilAmbush:
	getpartysize
	call_if_eq VAR_RESULT, 0, GymTester_EventScript_AahilTestTeam
	special HealPlayerParty
	setvar VAR_PETALBURG_WOODS_STATE, 0
	cleartrainerflag TRAINER_GRUNT_PETALBURG_WOODS
	warp MAP_PETALBURG_WOODS, 26, 24
	waitstate
	release
	end

GymTester_EventScript_AahilTestTeam:
	givemon SPECIES_COMBUSKEN, 16, move1=MOVE_DOUBLE_KICK, move2=MOVE_EMBER, move3=MOVE_QUICK_ATTACK
	setflag FLAG_SYS_POKEMON_GET
	return

GymTester_EventScript_TitosDeli:
	getpartysize
	call_if_eq VAR_RESULT, 0, GymTester_EventScript_TitosTeam
	warp MAP_VERDANTURF_TOWN, 10, 15
	waitstate
	release
	end

GymTester_EventScript_TitosTeam:
	givemon SPECIES_CROBAT, 55, move1=MOVE_BRAVE_BIRD, move2=MOVE_CROSS_POISON, move3=MOVE_U_TURN, move4=MOVE_PROTECT
	givemon SPECIES_MAGNETON, 55, move1=MOVE_THUNDER, move2=MOVE_FLASH_CANNON, move3=MOVE_VOLT_SWITCH, move4=MOVE_PROTECT
	setflag FLAG_SYS_POKEMON_GET
	msgbox GymTester_Text_TitosTeam, MSGBOX_DEFAULT
	closemessage
	return

GymTester_EventScript_Supra:
	msgbox GymTester_Text_SupraChoose, MSGBOX_DEFAULT
	dynmultipush GymTester_Text_SupraOutside, 0
	dynmultipush GymTester_Text_SupraEntry, 1
	dynmultipush GymTester_Text_SupraCouch, 2
	dynmultipush GymTester_Text_SupraHotel, 3
	dynmultipush GymTester_Text_SupraFunction, 4
	dynmultipush GymTester_Text_SupraBoss, 5
	dynmultipush GymTester_Text_Cancel, 6
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, NULL
	goto_if_ge VAR_RESULT, 6, GymTester_EventScript_SupraCancel
	copyvar VAR_0x8006, VAR_RESULT
	call GymTester_EventScript_PrepareSupraTeam
	goto_if_eq VAR_RESULT, FALSE, GymTester_EventScript_FlygonNoRoom
	call GymTester_EventScript_SupraReset
	switch VAR_0x8006
	case 0, GymTester_EventScript_SupraOutside
	case 1, GymTester_EventScript_SupraEntry
	case 2, GymTester_EventScript_SupraCouch
	case 3, GymTester_EventScript_SupraHotel
	case 4, GymTester_EventScript_SupraFunction
	case 5, GymTester_EventScript_SupraBoss
GymTester_EventScript_SupraCancel:
	release
	end

GymTester_EventScript_PrepareSupraTeam::
	call GymTester_EventScript_PrepareFlygon
	goto_if_eq VAR_RESULT, FALSE, GymTester_EventScript_FlygonGiveFailed
	callnative LNS_LevelSupraTestTeam, TRUE
	call_if_eq VAR_RESULT, FALSE, GymTester_EventScript_SupraGivePartner
	special HealPlayerParty
	setvar VAR_RESULT, TRUE
	return

GymTester_EventScript_SupraGivePartner:
	getpartysize
	goto_if_ge VAR_RESULT, PARTY_SIZE, GymTester_EventScript_SupraPartnerDone
	givemon SPECIES_ARCANINE, 100, move1=MOVE_FLAMETHROWER, move2=MOVE_EXTREME_SPEED, move3=MOVE_CRUNCH, move4=MOVE_WILL_O_WISP
GymTester_EventScript_SupraPartnerDone:
	return

GymTester_EventScript_SupraReset:
	setflag FLAG_SUPRA_TESTER_ACCESS
	clearflag FLAG_SUPRA_COUCH_SOLVED
	clearflag FLAG_SUPRA_SARAH_WON
	clearflag FLAG_SUPRA_ADVAIT_STARTED
	clearflag FLAG_SUPRA_FOUND_LANYARD
	clearflag FLAG_SUPRA_FOUND_WINDOWS
	clearflag FLAG_SUPRA_CURTAIN_OPEN
	clearflag FLAG_SUPRA_MANUSHRI_WON
	cleartrainerflag TRAINER_SUPRA_SHREYA_DASARI
	cleartrainerflag TRAINER_SUPRA_ALEX_RUAN
	cleartrainerflag TRAINER_SUPRA_WEST_DELEGATE
	cleartrainerflag TRAINER_SUPRA_EAST_DELEGATE
	clearflag FLAG_SUPRA_FUNCTION_INTRO
	clearflag FLAG_SUPRA_SRI1_WON
	clearflag FLAG_SUPRA_SRI2_WON
	clearflag FLAG_SUPRA_SRI3_WON
	clearflag FLAG_SUPRA_DOUBLE_WON
	clearflag FLAG_SUPRA_BADGE_WON
	return

GymTester_EventScript_SupraOutside:
	warp MAP_SOOTOPOLIS_CITY, 31, 33
	waitstate
	release
	end

GymTester_EventScript_SupraEntry:
	warp MAP_SUPRA_GYM_ENTRY, 7, 9
	waitstate
	release
	end

GymTester_EventScript_SupraCouch:
	warp MAP_SUPRA_GYM_COUCH, 8, 16
	waitstate
	release
	end

GymTester_EventScript_SupraHotel:
	call GymTester_EventScript_SupraSkipCouch
	warp MAP_SUPRA_GYM_HOTEL, 15, 22
	waitstate
	release
	end

GymTester_EventScript_SupraFunction:
	call GymTester_EventScript_SupraSkipHotel
	warp MAP_SUPRA_GYM_FUNCTION, 12, 15
	waitstate
	release
	end

GymTester_EventScript_SupraBoss:
	call GymTester_EventScript_SupraSkipHotel
	setflag FLAG_SUPRA_FUNCTION_INTRO
	setflag FLAG_SUPRA_SRI1_WON
	setflag FLAG_SUPRA_SRI2_WON
	setflag FLAG_SUPRA_SRI3_WON
	setflag FLAG_SUPRA_DOUBLE_WON
	warp MAP_SUPRA_GYM_FUNCTION, 22, 13
	waitstate
	release
	end

GymTester_EventScript_SupraSkipCouch:
	setflag FLAG_SUPRA_COUCH_SOLVED
	setflag FLAG_SUPRA_SARAH_WON
	return

GymTester_EventScript_SupraSkipHotel:
	call GymTester_EventScript_SupraSkipCouch
	setflag FLAG_SUPRA_FOUND_LANYARD
	setflag FLAG_SUPRA_FOUND_WINDOWS
	setflag FLAG_SUPRA_CURTAIN_OPEN
	setflag FLAG_SUPRA_MANUSHRI_WON
	return

GymTester_Text_Supra:
	.string "Supra Gym$"
GymTester_Text_SupraChoose:
	.string "Pick a Supra Gym checkpoint.$"
GymTester_Text_SupraOutside:
	.string "Braeburn exterior$"
GymTester_Text_SupraEntry:
	.string "Gym entry$"
GymTester_Text_SupraCouch:
	.string "Couch puzzle$"
GymTester_Text_SupraHotel:
	.string "Model UN lobby$"
GymTester_Text_SupraFunction:
	.string "The function$"
GymTester_Text_SupraBoss:
	.string "Before Supra$"

GymTester_EventScript_Flygon:
	call GymTester_EventScript_PrepareFlygon
	goto_if_eq VAR_RESULT, FALSE, GymTester_EventScript_FlygonNoRoom
	msgbox GymTester_Text_FlygonReady, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_FLYGON_TESTER
	trainerbattle_no_intro TRAINER_FLYGON_TESTER, GymTester_Text_FlygonDefeat
	special HealPlayerParty
	release
	end

GymTester_EventScript_FlygonNoRoom:
	msgbox GymTester_Text_FlygonNoRoom, MSGBOX_DEFAULT
	release
	end

GymTester_EventScript_PrepareFlygon::
	callnative LNS_LeadWithTestFlygon, TRUE
	goto_if_eq VAR_RESULT, TRUE, GymTester_EventScript_FlygonEquip
	getpartysize
	goto_if_ge VAR_RESULT, PARTY_SIZE, GymTester_EventScript_FlygonGiveFailed
	givemon SPECIES_FLYGON, 60, item=ITEM_FLYGONITE, move1=MOVE_QUIVER_DANCE, move2=MOVE_EARTH_POWER, move3=MOVE_DRAGON_PULSE, move4=MOVE_BUG_BUZZ
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, GymTester_EventScript_FlygonGiveFailed
	callnative LNS_MoveLastPartyMonToFront
GymTester_EventScript_FlygonEquip:
	checkitem ITEM_MEGA_RING
	call_if_eq VAR_RESULT, FALSE, GymTester_EventScript_GiveMegaRing
	setflag FLAG_SYS_POKEMON_GET
	special HealPlayerParty
	setvar VAR_RESULT, TRUE
	return

GymTester_EventScript_FlygonGiveFailed:
	setvar VAR_RESULT, FALSE
	return

GymTester_Text_Flygon:
	.string "Mega Flygon Test$"

GymTester_Text_FlygonReady:
	.string "Your FLYGON is holding FLYGONITE.\p"
	.string "Try Mega Evolving when you\n"
	.string "choose a move!$"

GymTester_Text_FlygonNoRoom:
	.string "Make room for FLYGON in\n"
	.string "your party, then come back.$"

GymTester_Text_FlygonDefeat:
	.string "That sand shield looks good!$"

@ ---------------------------------------------------------------- Gym 1 (Nihaal)

@ Skips PROF. RAMA BULUSU and the rival: straight to the gym door with the test
@ team. Resets the gym so the three Pokémon, the finale and NIHAAL replay.
GymTester_EventScript_Gym1Entrance::
	call GymTester_EventScript_Gym2Prepare
	clearflag FLAG_UNUSED_0x022  @ Beedrill beaten
	clearflag FLAG_UNUSED_0x023  @ first dog beaten
	clearflag FLAG_UNUSED_0x024  @ second dog beaten
	setflag FLAG_UNUSED_0x025    @ hides the finale pair until the cutscene
	clearflag FLAG_UNUSED_0x026  @ gym finished
	clearflag FLAG_UNUSED_0x029  @ NIHAAL already shouted for help
	clearflag FLAG_UNUSED_0x02B  @ finale cutscene already played
	cleartrainerflag TRAINER_NIHAAL
	warp MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F, 7, 11
	waitstate
	release
	end

@ The three Pokémon are already beaten, so NIHAAL is ready to battle. The finale
@ (BUZZWOLE and the second dog) still plays after his battle.
GymTester_EventScript_Gym1BeforeNihaal::
	call GymTester_EventScript_Gym2Prepare
	setflag FLAG_UNUSED_0x022    @ Beedrill beaten
	setflag FLAG_UNUSED_0x023    @ first dog beaten
	setflag FLAG_UNUSED_0x024    @ second dog beaten
	setflag FLAG_UNUSED_0x025    @ hides the finale pair until the cutscene
	clearflag FLAG_UNUSED_0x026  @ gym finished
	setflag FLAG_UNUSED_0x029    @ NIHAAL already shouted for help
	clearflag FLAG_UNUSED_0x02B  @ finale cutscene already played
	cleartrainerflag TRAINER_NIHAAL
	@ Two steps below NIHAAL (5,3).
	warp MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F, 5, 5
	waitstate
	release
	end

@ ---------------------------------------------------------------- Gym 2 (Sid)

GymTester_EventScript_Gym2Entrance::
	call GymTester_EventScript_Gym2Prepare
	clearflag FLAG_GYM2_GATE_1_OPEN
	clearflag FLAG_GYM2_GATE_2_OPEN
	clearflag FLAG_GYM2_GATE_3_OPEN
	@ Reset the quiz events so a re-test replays them.
	setflag FLAG_GYM2_HIDE_KIMONO_GIRL
	setflag FLAG_GYM2_HIDE_CHALLENGER
	setflag FLAG_GYM2_HIDE_MIKA
	cleartrainerflag TRAINER_TAKAO
	cleartrainerflag TRAINER_JOCELYN
	cleartrainerflag TRAINER_LAURA
	warp MAP_DEWFORD_TOWN_GYM, 7, 20
	waitstate
	release
	end

GymTester_EventScript_Gym2BeforeSid::
	call GymTester_EventScript_Gym2Prepare
	setflag FLAG_GYM2_GATE_1_OPEN
	setflag FLAG_GYM2_GATE_2_OPEN
	setflag FLAG_GYM2_GATE_3_OPEN
	@ Top cloud, two steps below Sid (8,1).
	warp MAP_DEWFORD_TOWN_GYM, 8, 3
	waitstate
	release
	end

@ Tests the BINOCULARS, the SKY BRIDGE and LUGIA. Gives the BINOCULARS if missing,
@ and resets the bridge and LUGIA so a re-test replays the reveal and the encounter.
GymTester_EventScript_Gym2SkyBird::
	call GymTester_EventScript_Gym2Prepare
	setflag FLAG_GYM2_GATE_1_OPEN
	setflag FLAG_GYM2_GATE_2_OPEN
	setflag FLAG_GYM2_GATE_3_OPEN
	clearflag FLAG_GYM2_LUGIA_GONE
	clearflag FLAG_GYM2_BRIDGE_REVEALED
	checkitem ITEM_BINOCULARS
	goto_if_eq VAR_RESULT, FALSE, GymTester_EventScript_Gym2GiveBinoculars
GymTester_EventScript_Gym2SkyBirdWarp::
	@ First cloud room, next to where the SKY BRIDGE appears at (12,15).
	warp MAP_DEWFORD_TOWN_GYM, 11, 14
	waitstate
	release
	end

GymTester_EventScript_Gym2GiveBinoculars::
	additem ITEM_BINOCULARS
	setflag FLAG_GYM2_BINOCULARS_RECEIVED
	goto GymTester_EventScript_Gym2SkyBirdWarp
	end

@ ---------------------------------------------------------------- Gym 4 (SAKSHAM LAB)

@ GYM 4: ENTRANCE. Portal to the SAKSHAM LAB spike (data/maps/SakshamLabProto). Resets
@ every part so each visit replays from SAKSHAM's entrance scene. The player gets the
@ lab test team.
GymTester_EventScript_SakshamLab::
	call GymTester_EventScript_SakshamPrepare
	clearflag FLAG_LAB_WORDLE_SOLVED
	clearflag FLAG_LAB_BOTTLE_1_KEPT
	clearflag FLAG_LAB_BOTTLE_2_KEPT
	clearflag FLAG_LAB_BOTTLE_3_KEPT
	clearflag FLAG_LAB_BOTTLES_SOLVED
	clearflag FLAG_LAB_DOOR_OPEN
	setvar VAR_LAB_WORDLE_GUESSES, 0
	setvar VAR_LAB_OPENING_PLAYED, 0       @ SAKSHAM's entrance scene replays
	clearflag FLAG_LAB_SAKSHAM_INTRO_GONE  @ ...so his entrance object is back
	setvar VAR_LAB_SIDDANTH_STOPPED, 0     @ SIDDANTH stops the player again
	setvar VAR_LAB_DUO_BEATEN, 0
	cleartrainerflag TRAINER_GRUNT_UNUSED  @ RISHI
	cleartrainerflag TRAINER_CINDY_2       @ ALYSSA
	cleartrainerflag TRAINER_KAYLEE        @ NICOLE
	cleartrainerflag TRAINER_TERRY         @ ROOK
	cleartrainerflag TRAINER_LUCAS_2       @ BISHOP
	cleartrainerflag TRAINER_MIKE_1        @ KNIGHT
	cleartrainerflag TRAINER_FLANNERY_1    @ SAKSHAM
	warp MAP_SAKSHAM_LAB_PROTO, 7, 36
	waitstate
	release
	end

@ GYM 4: BEFORE SAKSHAM. Straight to SAKSHAM's room with his door open; the lab before
@ it stays as it was.
GymTester_EventScript_SakshamBeforeBoss::
	call GymTester_EventScript_SakshamPrepare
	setflag FLAG_LAB_DOOR_OPEN
	setvar VAR_LAB_OPENING_PLAYED, 1     @ skip SAKSHAM's entrance scene
	setflag FLAG_LAB_SAKSHAM_INTRO_GONE  @ ...and hide his entrance object
	cleartrainerflag TRAINER_FLANNERY_1  @ SAKSHAM
	@ Two steps below SAKSHAM (7,5), past the door at (7,9) and ALYSSA and NICOLE's tile (7,8).
	warp MAP_SAKSHAM_LAB_PROTO, 7, 7
	waitstate
	release
	end

@ Sends the party to the PC (nothing is deleted) and gives a fresh Lv. 60 team on every
@ visit, so each run starts the same. BEARTIC leads, holding the ICEBEARDITE: with the
@ MEGA RING (given once) it Mega Evolves into ICEBEARD in battle. ALAKAZAM is there so
@ ALYSSA and NICOLE's double battle has two Pokémon on the player's side; GLACIARR is
@ there to check its sprites and summary.
GymTester_EventScript_SakshamPrepare::
	call GymTester_EventScript_GiveLabTeam
	setflag FLAG_SYS_POKEMON_GET
	msgbox GymTester_Text_GotLabTeam, MSGBOX_DEFAULT
	special HealPlayerParty
	return

@ No messages here, so test/lns/lns_gym_tester.c can run it as is.
GymTester_EventScript_GiveLabTeam::
	callnative LNS_SendPartyToPC
	givemon SPECIES_BEARTIC, 60, item=ITEM_ICEBEARDITE, move1=MOVE_ICE_HAMMER, move2=MOVE_CLOSE_COMBAT, move3=MOVE_ICICLE_CRASH, move4=MOVE_BULK_UP
	givemon SPECIES_ALAKAZAM, 60, move1=MOVE_PSYCHIC, move2=MOVE_SHADOW_BALL, move3=MOVE_DAZZLING_GLEAM, move4=MOVE_RECOVER
	givemon SPECIES_GLACIARR, 60
	checkitem ITEM_MEGA_RING
	call_if_eq VAR_RESULT, FALSE, GymTester_EventScript_GiveMegaRing
	call GymTester_EventScript_GiveBikes
	return

@ Bikes for walking the synth district: the ACRO BIKE climbs Jagged Pass from LAVARIDGE,
@ the MACH BIKE crosses GRANITE CAVE's cracked floors.
GymTester_EventScript_GiveBikes::
	checkitem ITEM_ACRO_BIKE
	call_if_eq VAR_RESULT, FALSE, GymTester_EventScript_GiveAcroBike
	checkitem ITEM_MACH_BIKE
	call_if_eq VAR_RESULT, FALSE, GymTester_EventScript_GiveMachBike
	return

GymTester_EventScript_GiveAcroBike::
	additem ITEM_ACRO_BIKE
	return

GymTester_EventScript_GiveMachBike::
	additem ITEM_MACH_BIKE
	return

@ Mega Evolution needs the MEGA RING in the bag (CanMegaEvolve in src/battle_util.c).
GymTester_EventScript_GiveMegaRing::
	additem ITEM_MEGA_RING
	return

@ ---------------------------------------------------------------- DEWFORD arrival

@ Inside MR. BRINEY's cottage. Talk to him and say YES: PEEKO (now a PELIPPER) flies
@ you from Route 104 to DEWFORD, through a fog bank on Route 106. Resets the Briney
@ state so the ride replays from Route 104 on any save.
GymTester_EventScript_SkyBirdRide::
	setflag FLAG_MR_BRINEY_SAILING_INTRO     @ skips the PEEKO intro
	setflag FLAG_ENABLE_NORMAN_MATCH_CALL    @ skips DAD's POKéNAV call mid-flight
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	clearflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	clearflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	setflag FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN
	setflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	setvar VAR_BOARD_BRINEY_BOAT_STATE, 0
	warp MAP_ROUTE104_MR_BRINEYS_HOUSE, 5, 7
	waitstate
	release
	end

@ Fire Station 46 checkpoints.
GymTester_EventScript_Gym3Outside:
	call GymTester_EventScript_Gym3Reset
	warp MAP_MAUVILLE_CITY, 8, 7
	waitstate
	release
	end

GymTester_EventScript_Gym3Entrance:
	call GymTester_EventScript_Gym3Reset
	warp MAP_MAUVILLE_CITY_GYM, 7, 13
	waitstate
	release
	end

GymTester_EventScript_Gym3BeforeNipun:
	call GymTester_EventScript_Gym2Prepare
	cleartrainerflag TRAINER_NIPUN
	settrainerflag TRAINER_ANANYA
	settrainerflag TRAINER_ANTRA
	settrainerflag TRAINER_ADHYA
	setflag FLAG_FIRE_STATION_ADHYA_REMATCH_WON
	warp MAP_MAUVILLE_CITY_GYM, 7, 3
	waitstate
	release
	end

GymTester_EventScript_Gym3Reset:
	call GymTester_EventScript_Gym2Prepare
	cleartrainerflag TRAINER_NIPUN
	cleartrainerflag TRAINER_ANANYA
	cleartrainerflag TRAINER_ANTRA
	cleartrainerflag TRAINER_ADHYA
	clearflag FLAG_FIRE_STATION_ADHYA_REMATCH_WON
	return

@ Gives the gym-2 test team once, then heals the party before every warp.
GymTester_EventScript_Gym2Prepare::
	call_if_unset FLAG_GYM2_TESTER_ONESHOT_GIVEN, GymTester_EventScript_GiveOneShot
	goto_if_set FLAG_GYM2_TESTER_TEAM_GIVEN, GymTester_EventScript_Gym2Heal
	@ Lv 100 so playtesters can breeze through the story. Counters for Sid's team: Fighting for Wonder Guard Slaking,
	@ Dark/Ghost for Drifblim (Knock Off also pops its Air Balloon), Rock/Electric for the birds.
	givemon SPECIES_MAKUHITA, 100, move1=MOVE_ARM_THRUST, move2=MOVE_FAKE_OUT, move3=MOVE_KNOCK_OFF, move4=MOVE_BULK_UP
	givemon SPECIES_GEODUDE, 100, move1=MOVE_ROCK_THROW, move2=MOVE_ROLLOUT, move3=MOVE_MAGNITUDE, move4=MOVE_DEFENSE_CURL
	givemon SPECIES_ELECTRIKE, 100, move1=MOVE_SPARK, move2=MOVE_QUICK_ATTACK, move3=MOVE_BITE, move4=MOVE_HOWL
	givemon SPECIES_SHUPPET, 100, move1=MOVE_SHADOW_SNEAK, move2=MOVE_NIGHT_SHADE, move3=MOVE_WILL_O_WISP, move4=MOVE_KNOCK_OFF
	additem ITEM_SUPER_POTION, 10
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_GYM2_TESTER_TEAM_GIVEN
	msgbox GymTester_Text_GotTeam, MSGBOX_DEFAULT
GymTester_EventScript_Gym2Heal::
	special HealPlayerParty
	return

@ Lead for fast tests. At Lv 100 the one-hit KO moves always hit anything below
@ Lv 70. SHEER COLD fails on ICE types and HORN DRILL on GHOST types; STURDY
@ blocks both. FALSE SWIPE and THUNDER WAVE are for catching LUGIA.
GymTester_EventScript_GiveOneShot::
	givemon SPECIES_LAPRAS, 100, move1=MOVE_SHEER_COLD, move2=MOVE_HORN_DRILL, move3=MOVE_FALSE_SWIPE, move4=MOVE_THUNDER_WAVE
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, GymTester_EventScript_OneShotDone
	callnative LNS_MoveLastPartyMonToFront
GymTester_EventScript_OneShotDone::
	setflag FLAG_GYM2_TESTER_ONESHOT_GIVEN
	msgbox GymTester_Text_GotOneShot, MSGBOX_DEFAULT
	return

GymTester_Text_Intro:
	.string "GYM TESTER: Where do you want\n"
	.string "to start testing?$"

GymTester_Text_GotTeam:
	.string "GYM TESTER: Here's a Lv. 100 test\n"
	.string "team and 10 SUPER POTIONS.$"

GymTester_Text_GotOneShot:
	.string "GYM TESTER: This Lv. 100 LAPRAS\n"
	.string "one-shots almost anything.$"

GymTester_Text_GotLabTeam:
	.string "GYM TESTER: Your team is in\n"
	.string "the PC. Take these Lv. 60 POKéMON:\p"
	.string "BEARTIC, ALAKAZAM and GLACIARR.\p"
	.string "BEARTIC holds the ICEBEARDITE.\n"
	.string "With your MEGA RING, it can\l"
	.string "Mega Evolve into ICEBEARD.$"

GymTester_Text_Gym1Entrance:
	.string "GYM 1: ENTRANCE$"

GymTester_Text_Gym1BeforeNihaal:
	.string "GYM 1: BEFORE NIHAAL$"

GymTester_Text_SakshamBeforeBoss:
	.string "GYM 4: BEFORE SAKSHAM$"

GymTester_Text_Gym2Entrance:
	.string "GYM 2: ENTRANCE$"

GymTester_Text_Gym2BeforeSid:
	.string "GYM 2: BEFORE SID$"

GymTester_Text_Gym2SkyBird:
	.string "GYM 2: SKY BIRD$"

GymTester_Text_Gym3Outside:
	.string "GYM 3: OUTSIDE$"

GymTester_Text_Gym3Entrance:
	.string "GYM 3: ENTRANCE$"

GymTester_Text_Gym3BeforeNipun:
	.string "GYM 3: BEFORE NIPUN$"

GymTester_Text_SakshamLab:
	.string "GYM 4: ENTRANCE$"

GymTester_Text_SkyBirdRide:
	.string "DEWFORD: BIRD RIDE$"

GymTester_Text_Route111Brushfire:
	.string "Route 111: Brushfire$"

GymTester_Text_Route110Surya:
	.string "Route 110: Surya$"

GymTester_Text_Todd:
	.string "RUSTBORO: PEEKO & TODD$"

GymTester_Text_AahilAmbush:
	.string "WOODS: AAHIL AMBUSH$"

GymTester_Text_TitosDeli:
	.string "Tito's Mexican Deli$"

GymTester_Text_TitosTeam:
	.string "GYM TESTER: Here's a CROBAT and\n"
	.string "MAGNETON for the doubles rounds.$"

GymTester_Text_Cancel:
	.string "CANCEL$"
