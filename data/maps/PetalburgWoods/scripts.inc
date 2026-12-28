PetalburgWoods_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgWoods_OnTransition
	.byte 0

PetalburgWoods_OnTransition:
	setflag FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT
	call_if_eq VAR_PETALBURG_WOODS_STATE, 1, PetalburgWoods_SetBrothersAfterAmbush
	return

PetalburgWoods_SetBrothersAfterAmbush:
	setobjectxyperm LOCALID_PETALBURG_WOODS_AAHIL, 27, 20
	setobjectxyperm LOCALID_PETALBURG_WOODS_YUSUF, 27, 18
	setobjectmovementtype LOCALID_PETALBURG_WOODS_AAHIL, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_PETALBURG_WOODS_YUSUF, MOVEMENT_TYPE_FACE_DOWN
	return

PetalburgWoods_EventScript_GalleryAmbush::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_PETALBURG_WOODS_AAHIL, Common_Movement_FaceRight
	applymovement LOCALID_PETALBURG_WOODS_YUSUF, Common_Movement_FaceLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_CheckAhead, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_YUSUF, PetalburgWoods_Movement_YusufScouts
	waitmovement 0
	msgbox PetalburgWoods_Text_CoastIsClear, MSGBOX_DEFAULT
	closemessage

	clearflag FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT
	addobject LOCALID_PETALBURG_WOODS_LUCI
	applymovement LOCALID_PETALBURG_WOODS_LUCI, PetalburgWoods_Movement_LuciAmbush
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PETALBURG_WOODS_AAHIL, PetalburgWoods_Movement_AahilSurprised
	applymovement LOCALID_PETALBURG_WOODS_YUSUF, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PetalburgWoods_Text_LuciQuestions, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_LUCI, Common_Movement_FaceRight
	waitmovement 0
	msgbox PetalburgWoods_Text_LuciSpotsYusuf, MSGBOX_DEFAULT
	closemessage

	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_PlayerStepsIn
	applymovement LOCALID_PETALBURG_WOODS_LUCI, Common_Movement_FaceDown
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_LUCI, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_LUCI, PetalburgWoods_Movement_LuciBlocksTrail
	waitmovement 0
	msgbox PetalburgWoods_Text_LuciRecognizesPlayer, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LAST_TALKED, LOCALID_PETALBURG_WOODS_LUCI
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_LuciDefeat
	msgbox PetalburgWoods_Text_LuciLeaving, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_LUCI, PetalburgWoods_Movement_LuciRunsOff
	waitmovement 0
	removeobject LOCALID_PETALBURG_WOODS_LUCI
	setvar VAR_PETALBURG_WOODS_STATE, 1
	call PetalburgWoods_SetBrothersAfterAmbush
	releaseall
	end

PetalburgWoods_EventScript_Aahil::
	goto_if_eq VAR_PETALBURG_WOODS_STATE, 1, PetalburgWoods_EventScript_AahilAfterAmbush
	msgbox PetalburgWoods_Text_AahilBeforeAmbush, MSGBOX_NPC
	end

PetalburgWoods_EventScript_AahilAfterAmbush:
	msgbox PetalburgWoods_Text_AahilAfterAmbush, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Yusuf::
	goto_if_eq VAR_PETALBURG_WOODS_STATE, 1, PetalburgWoods_EventScript_YusufAfterAmbush
	msgbox PetalburgWoods_Text_YusufBeforeAmbush, MSGBOX_NPC
	end

PetalburgWoods_EventScript_YusufAfterAmbush:
	msgbox PetalburgWoods_Text_YusufAfterAmbush, MSGBOX_NPC
	end

PetalburgWoods_Movement_YusufScouts:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_left
	delay_8
	face_up
	delay_8
	face_down
	step_end

PetalburgWoods_Movement_LuciAmbush:
	walk_fast_right
	walk_fast_down
	face_down
	step_end

PetalburgWoods_Movement_AahilSurprised:
	face_up
	emote_exclamation_mark
	jump_in_place_up
	walk_fast_right
	face_left
	step_end

PetalburgWoods_Movement_PlayerStepsIn:
	walk_up
	step_end

PetalburgWoods_Movement_LuciBlocksTrail:
	walk_down
	face_player
	step_end

PetalburgWoods_Movement_LuciRunsOff:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	.rept 9
	walk_fast_left
	.endr
	step_end

PetalburgWoods_EventScript_Boy1::
	msgbox PetalburgWoods_Text_StayOutOfTallGrass, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Boy2::
	msgbox PetalburgWoods_Text_HiddenItemsExplanation, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MIRACLE_SEED, PetalburgWoods_EventScript_ExplainMiracleSeed
	msgbox PetalburgWoods_Text_TryUsingThisItem, MSGBOX_DEFAULT
	giveitem ITEM_MIRACLE_SEED
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MIRACLE_SEED
	release
	end

PetalburgWoods_EventScript_ExplainMiracleSeed::
	msgbox PetalburgWoods_Text_MiracleSeedExplanation, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_Sign1::
	msgbox PetalburgWoods_Text_TrainerTipsExperience, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Sign2::
	msgbox PetalburgWoods_Text_TrainerTipsPP, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Lyle::
	trainerbattle_single TRAINER_LYLE, PetalburgWoods_Text_GoBugPokemonTeam, PetalburgWoods_Text_ICouldntWin
	msgbox PetalburgWoods_Text_ImOutOfPokeBalls, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_James::
	trainerbattle_single TRAINER_JAMES_1, PetalburgWoods_Text_InstantlyPopularWithBugPokemon, PetalburgWoods_Text_CantBePopularIfILose, PetalburgWoods_EventScript_TryRegisterJames
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, PetalburgWoods_EventScript_JamesRematch
	setvar VAR_0x8004, TRAINER_JAMES_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_TryRegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_TryRegisterJames::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames
	release
	end

PetalburgWoods_EventScript_RegisterJames::
	msgbox PetalburgWoods_Text_IWantRematch1, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_TryRegisterJames2::
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_RegisterJames2::
	msgbox PetalburgWoods_Text_IWantRematch2, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_JamesRematch::
	trainerbattle_rematch TRAINER_JAMES_1, PetalburgWoods_Text_MyPokemonHaveGrown, PetalburgWoods_Text_CantBePopularIfLose
	msgbox PetalburgWoods_Text_IveBeenTrainingHard, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_Text_CheckAhead:
	.string "AAHIL: Yusuf, hold up. Check around\n"
	.string "the corner for anything weird.\l"
	.string "Just peek, okay?\p"
	.string "YUSUF: What counts as weird?\p"
	.string "AAHIL: Footprints off the trail.\n"
	.string "Branches somebody put there.\p"
	.string "YUSUF: So… woods stuff.$"

PetalburgWoods_Text_CoastIsClear:
	.string "YUSUF: Coast is clear!$"

PetalburgWoods_Text_LuciQuestions:
	.string "GRUNT LUCI: Aahil. Do you know\n"
	.string "about LATE NIGHT FUN?\p"
	.string "I know who's in it. What are you\n"
	.string "all up to? Got anything planned?\p"
	.string "AAHIL: Whatever we're doing,\n"
	.string "you're not hearing it from me.$"

PetalburgWoods_Text_LuciSpotsYusuf:
	.string "GRUNT LUCI: You keep looking at the\n"
	.string "corner. Who's up there?\p"
	.string "AAHIL: Yusuf, stay where you are.$"

PetalburgWoods_Text_LuciRecognizesPlayer:
	.string "GRUNT LUCI: Oh. Hey, {PLAYER}.\n"
	.string "Saves me looking for you.$"

PetalburgWoods_Text_LuciDefeat:
	.string "Seriously? Here of all places?$"

PetalburgWoods_Text_LuciLeaving:
	.string "GRUNT LUCI: You can keep quiet.\n"
	.string "I'll ask somebody else.$"

PetalburgWoods_Text_AahilBeforeAmbush:
	.string "AAHIL: Hang on. I want Yusuf to\n"
	.string "check the bend first.$"

PetalburgWoods_Text_AahilAfterAmbush:
	.string "AAHIL: Thanks for stepping in.\n"
	.string "If she asks again, same answer.$"

PetalburgWoods_Text_YusufBeforeAmbush:
	.string "YUSUF: Aahil said to wait here.$"

PetalburgWoods_Text_YusufAfterAmbush:
	.string "YUSUF: It was clear up ahead!\n"
	.string "Next time I'm checking the bushes.$"

PetalburgWoods_Text_GoBugPokemonTeam:
	.string "I caught a whole bunch of POKéMON!\p"
	.string "Go, go, go!\n"
	.string "My BUG POKéMON team!$"

PetalburgWoods_Text_ICouldntWin:
	.string "I have all these POKéMON,\n"
	.string "but I couldn't win…$"

PetalburgWoods_Text_ImOutOfPokeBalls:
	.string "I caught a bunch of POKéMON.\n"
	.string "Now I'm out of POKé BALLS.$"

PetalburgWoods_Text_InstantlyPopularWithBugPokemon:
	.string "If you take BUG POKéMON to school,\n"
	.string "you get to be instantly popular!$"

PetalburgWoods_Text_CantBePopularIfILose:
	.string "I can't be popular if I lose.$"

PetalburgWoods_Text_PeopleRespectYou:
	.string "If you have a big BUG POKéMON,\n"
	.string "people respect you for it.$"

PetalburgWoods_Text_IWantRematch1:
	.string "I want a rematch when my BUG\n"
	.string "POKéMON grow up!\p"
	.string "I'm registering you in my POKéNAV!$"

PetalburgWoods_Text_IWantRematch2:
	.string "I want a rematch when my BUG \n"
	.string "POKéMON grow up!\p"
	.string "I'm registering you in my POKéNAV!$"

PetalburgWoods_Text_MyPokemonHaveGrown:
	.string "My BUG POKéMON have grown.\n"
	.string "I'll be popular again.$"

PetalburgWoods_Text_CantBePopularIfLose:
	.string "I can't be popular if I lose.$"

PetalburgWoods_Text_IveBeenTrainingHard:
	.string "You get to be popular if you have\n"
	.string "strong POKéMON, right?\l"
	.string "So, I've been training hard.$"

PetalburgWoods_Text_StayOutOfTallGrass:
	.string "Yo, there!\n"
	.string "Your POKéMON doing okay?\p"
	.string "If your POKéMON are weak and you want\n"
	.string "to avoid battles, you should stay out\l"
	.string "of tall grass.$"

PetalburgWoods_Text_HiddenItemsExplanation:
	.string "Sometimes, there are things on the\n"
	.string "ground even if you can't see them.\p"
	.string "That's why I always check where I'm\n"
	.string "walking.$"

PetalburgWoods_Text_TryUsingThisItem:
	.string "Oh, neat!\n"
	.string "That's the BADGE from RUSTBORO GYM!\p"
	.string "You must be a TRAINER.\n"
	.string "You should try using this item.$"

PetalburgWoods_Text_MiracleSeedExplanation:
	.string "It's a MIRACLE SEED.\n"
	.string "If a POKéMON holds that item, its\l"
	.string "GRASS-type moves become stronger.\p"
	.string "Besides MIRACLE SEED, I think there are\n"
	.string "other convenient items for POKéMON\l"
	.string "to hold.$"

PetalburgWoods_Text_TrainerTipsExperience:
	.string "TRAINER TIPS\p"
	.string "Any POKéMON that appears even once\n"
	.string "in a battle is awarded EXP Points.\p"
	.string "To raise a weak POKéMON, put it at the\n"
	.string "left of the team list.\p"
	.string "As soon as a battle starts, switch it\n"
	.string "out. It will earn EXP Points without\l"
	.string "being exposed to any harm.$"

PetalburgWoods_Text_TrainerTipsPP:
	.string "TRAINER TIPS\p"
	.string "In addition to Hit Points (HP), POKéMON\n"
	.string "have Power Points (PP) that are used to\l"
	.string "make moves during battle.\p"
	.string "If a POKéMON runs out of PP, it must be\n"
	.string "taken to a POKéMON CENTER.$"

