@ Gym Tester: a development NPC in the player's bedroom (the New Game start).
@ Each gym adds checkpoints here so playtesters can jump straight to a section
@ on any build and any fresh save. Remove the NPC from the bedroom map for release.

GymTester_EventScript_Tester::
	lock
	faceplayer
	msgbox GymTester_Text_Intro, MSGBOX_DEFAULT
	dynmultipush GymTester_Text_Gym3Entrance, 0
	dynmultipush GymTester_Text_Gym3Leader, 1
	dynmultipush GymTester_Text_Gym3Outside, 2
	dynmultipush GymTester_Text_Cancel, 3
	dynmultistack 0, 0, FALSE, 4, FALSE, 0, NULL
	switch VAR_RESULT
	case 0, GymTester_EventScript_Gym3Entrance
	case 1, GymTester_EventScript_Gym3Leader
	case 2, GymTester_EventScript_Gym3Outside
	release
	end

@ Fire Station 46 checkpoints.
GymTester_EventScript_Gym3Entrance::
	call GymTester_EventScript_Gym3Prepare
	warp MAP_MAUVILLE_CITY_GYM, 7, 13
	waitstate
	release
	end

GymTester_EventScript_Gym3Leader::
	call GymTester_EventScript_Gym3Prepare
	warp MAP_MAUVILLE_CITY_GYM, 7, 3
	waitstate
	release
	end

GymTester_EventScript_Gym3Outside::
	call GymTester_EventScript_Gym3Prepare
	warp MAP_MAUVILLE_CITY, 8, 7
	waitstate
	release
	end

@ Gives the gym-3 test team once, then heals the party before every warp.
GymTester_EventScript_Gym3Prepare::
	goto_if_set FLAG_GYM3_TESTER_TEAM_GIVEN, GymTester_EventScript_Gym3Heal
	@ Lv. 100 for quick playtesting.
	givemon SPECIES_MAKUHITA, 100, move1=MOVE_ARM_THRUST, move2=MOVE_FAKE_OUT, move3=MOVE_KNOCK_OFF, move4=MOVE_BULK_UP
	givemon SPECIES_GEODUDE, 100, move1=MOVE_ROCK_THROW, move2=MOVE_ROLLOUT, move3=MOVE_MAGNITUDE, move4=MOVE_DEFENSE_CURL
	givemon SPECIES_ELECTRIKE, 100, move1=MOVE_SPARK, move2=MOVE_QUICK_ATTACK, move3=MOVE_BITE, move4=MOVE_HOWL
	givemon SPECIES_SHUPPET, 100, move1=MOVE_SHADOW_SNEAK, move2=MOVE_NIGHT_SHADE, move3=MOVE_WILL_O_WISP, move4=MOVE_KNOCK_OFF
	additem ITEM_SUPER_POTION, 10
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_GYM3_TESTER_TEAM_GIVEN
	msgbox GymTester_Text_GotTeam, MSGBOX_DEFAULT
GymTester_EventScript_Gym3Heal::
	special HealPlayerParty
	return

GymTester_Text_Intro:
	.string "GYM TESTER: Where do you want\n"
	.string "to start testing?$"

GymTester_Text_GotTeam:
	.string "GYM TESTER: Here's a Lv. 100 test\n"
	.string "team and 10 SUPER POTIONS.$"

GymTester_Text_Gym3Entrance:
	.string "GYM 3: ENTRANCE$"

GymTester_Text_Gym3Leader:
	.string "GYM 3: LEADER$"

GymTester_Text_Gym3Outside:
	.string "GYM 3: OUTSIDE$"

GymTester_Text_Cancel:
	.string "CANCEL$"
