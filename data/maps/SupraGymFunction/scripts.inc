SupraGymFunction_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Supra_FunctionOnTransition
	map_script MAP_SCRIPT_ON_LOAD, Supra_FunctionOnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Supra_FunctionOnFrame
	.byte 0

Supra_FunctionOnTransition:
	setvar VAR_TEMP_E, 5
	end

Supra_FunctionOnFrame:
	map_script_2 VAR_TEMP_E, 0, Supra_ReloadFunction
	map_script_2 VAR_TEMP_E, 1, Supra_ReloadFunction
	map_script_2 VAR_TEMP_E, 2, Supra_ReloadFunction
	map_script_2 VAR_TEMP_E, 3, Supra_ReloadFunction
	map_script_2 VAR_TEMP_E, 4, Supra_ReloadFunction
	.2byte 0

Supra_ReloadFunction:
	lockall
	warpsilent MAP_SUPRA_GYM_FUNCTION, 12, 15
	waitstate
	releaseall
	end

Supra_FunctionOnLoad:
	setflag FLAG_TEMP_3
	setvar VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_SUPRA_PASSED_OUT
	call_if_set FLAG_SUPRA_BADGE_WON, Supra_SetStandingGraphics
	call_if_set FLAG_SUPRA_DOUBLE_WON, Supra_OpenFinalDoor
	end

Supra_SetStandingGraphics:
	setvar VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_SUPRA
	return

Supra_OpenFinalDoor:
	setmetatileinrange 19, 12, 19, 12, 0x261, FALSE, 3
	return

Supra_EventScript_FunctionIntro::
	setvar VAR_TEMP_0, 1
	goto_if_set FLAG_SUPRA_FUNCTION_INTRO, Supra_FunctionNoScene
	lockall
	call Supra_FunctionExplain
	releaseall
	end

Supra_EventScript_FunctionHost::
	lockall
	call Supra_FunctionExplain
	releaseall
	end

Supra_FunctionExplain:
	applymovement LOCALID_SUPRA_FUNCTION_HOST, Common_Movement_FacePlayer
	waitmovement LOCALID_SUPRA_FUNCTION_HOST
	msgbox Supra_Text_FunctionStart, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SUPRA_FUNCTION_INTRO
	callnative Supra_StartDeparture, TRUE
	.byte LOCALID_SUPRA_FUNCTION_HOST, 19, 11
	call_if_eq VAR_RESULT, TRUE, Supra_FunctionHostEnterSideRoom
	removeobject LOCALID_SUPRA_FUNCTION_HOST
	return

Supra_FunctionHostEnterSideRoom:
	call Supra_WaitForDeparture
	call Supra_OpenFinalDoor
	special DrawWholeMapView
	applymovement LOCALID_SUPRA_FUNCTION_HOST, Supra_Movement_FunctionHostEnter
	waitmovement LOCALID_SUPRA_FUNCTION_HOST
	call_if_unset FLAG_SUPRA_DOUBLE_WON, Supra_CloseFinalDoor
	return

Supra_CloseFinalDoor:
	setmetatileinrange 19, 12, 19, 12, 0x260, TRUE, 3
	special DrawWholeMapView
	return

Supra_Movement_FunctionHostEnter:
	walk_fast_down
	walk_fast_down
	step_end

Supra_FunctionNoScene:
	end

Supra_EventScript_Sri1::
	lockall
	goto_if_set FLAG_SUPRA_SRI1_WON, Supra_Sri1After
	applymovement LOCALID_SUPRA_SRI1, Supra_Movement_Sri1AtToilet
	playse SE_M_BUBBLE2
	waitmovement LOCALID_SUPRA_SRI1
	msgbox Supra_Text_Sri1Intro, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_TEMP_3
	addobject LOCALID_SUPRA_TOILET_WEEZING
	addobject LOCALID_SUPRA_TOILET_GARBODOR
	applymovement LOCALID_SUPRA_TOILET_WEEZING, Supra_Movement_ToiletJumpLeft
	applymovement LOCALID_SUPRA_TOILET_GARBODOR, Supra_Movement_ToiletJumpRight
	playse SE_M_BUBBLE3
	waitmovement LOCALID_SUPRA_TOILET_WEEZING
	waitmovement LOCALID_SUPRA_TOILET_GARBODOR
	playmoncry SPECIES_WEEZING, CRY_MODE_NORMAL
	waitmoncry
	playmoncry SPECIES_GARBODOR, CRY_MODE_NORMAL
	waitmoncry
	msgbox Supra_Text_Sri1Encounter, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_TEMP_3
	removeobject LOCALID_SUPRA_TOILET_WEEZING
	removeobject LOCALID_SUPRA_TOILET_GARBODOR
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, Supra_Sri1Singles
	setwildbattle SPECIES_WEEZING, 48, ITEM_NONE, SPECIES_GARBODOR, 48, ITEM_NONE
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Supra_Sri1Won
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Supra_Sri1Won
	releaseall
	end

Supra_Sri1Singles:
	setwildbattle SPECIES_WEEZING, 48
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Supra_Sri1Garbodor
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Supra_Sri1Garbodor
	releaseall
	end

Supra_Sri1Garbodor:
	setwildbattle SPECIES_GARBODOR, 48
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Supra_Sri1Won
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Supra_Sri1Won
	releaseall
	end

Supra_Sri1Won:
	setflag FLAG_SUPRA_SRI1_WON
Supra_Sri1After:
	faceplayer
	msgbox Supra_Text_Sri1After, MSGBOX_DEFAULT
	releaseall
	end

Supra_Movement_Sri1AtToilet:
	face_up
	walk_in_place_fast_up
	walk_in_place_fast_up
	step_end

Supra_Movement_ToiletJumpLeft:
	jump_special_left
	face_down
	step_end

Supra_Movement_ToiletJumpRight:
	jump_special_right
	face_down
	step_end

Supra_EventScript_Sri2::
	lockall
	faceplayer
	goto_if_set FLAG_SUPRA_SRI2_WON, Supra_Sri2After
	msgbox Supra_Text_Sri2Intro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SUPRA_SRI2
	trainerbattle_no_intro TRAINER_SUPRA_SRI2, Supra_Text_Sri2Defeat
	setflag FLAG_SUPRA_SRI2_WON
Supra_Sri2After:
	msgbox Supra_Text_Sri2Stays, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_Sri3::
	lockall
	faceplayer
	goto_if_set FLAG_SUPRA_SRI3_WON, Supra_Sri3After
	msgbox Supra_Text_Sri3Intro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SUPRA_SRI3
	trainerbattle_no_intro TRAINER_SUPRA_SRI3, Supra_Text_Sri3Defeat
	setflag FLAG_SUPRA_SRI3_WON
Supra_Sri3After:
	msgbox Supra_Text_Sri3After, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_Double::
	lockall
	applymovement LOCALID_SUPRA_AADI, Common_Movement_FacePlayer
	applymovement LOCALID_SUPRA_PRINEET, Common_Movement_FacePlayer
	waitmovement LOCALID_SUPRA_AADI
	waitmovement LOCALID_SUPRA_PRINEET
	goto_if_set FLAG_SUPRA_DOUBLE_WON, Supra_DoubleAfter
	goto_if_unset FLAG_SUPRA_SRI1_WON, Supra_DoubleWait
	goto_if_unset FLAG_SUPRA_SRI2_WON, Supra_DoubleWait
	goto_if_unset FLAG_SUPRA_SRI3_WON, Supra_DoubleWait
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, Supra_DoubleNeedTwo
	msgbox Supra_Text_DoubleIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SUPRA_AADI
	cleartrainerflag TRAINER_SUPRA_PRINEET
	trainerbattle_two_trainers TRAINER_SUPRA_AADI, Supra_Text_AadiDefeat, TRAINER_SUPRA_PRINEET, Supra_Text_PrineetDefeat
	setflag FLAG_SUPRA_DOUBLE_WON
	call Supra_OpenFinalDoor
	special DrawWholeMapView
	playse SE_SWITCH
Supra_DoubleAfter:
	msgbox Supra_Text_DoubleAfter, MSGBOX_DEFAULT
	releaseall
	end

Supra_DoubleWait:
	msgbox Supra_Text_DoubleWait, MSGBOX_DEFAULT
	releaseall
	end

Supra_DoubleNeedTwo:
	msgbox Supra_Text_DoubleNeedTwo, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_FinalDoor::
	lockall
	goto_if_unset FLAG_SUPRA_DOUBLE_WON, Supra_DoubleWait
	call Supra_OpenFinalDoor
	special DrawWholeMapView
	releaseall
	end

Supra_EventScript_Leader::
	lockall
	goto_if_set FLAG_SUPRA_BADGE_WON, Supra_LeaderRepeat
	goto_if_unset FLAG_SUPRA_DOUBLE_WON, Supra_DoubleWait
	msgbox Supra_Text_LeaderPassedOut, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	call Supra_StandLeader
	msgbox Supra_Text_LeaderIntro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SUPRA_LEADER
	trainerbattle_no_intro TRAINER_SUPRA_LEADER, Supra_Text_LeaderDefeat
	setflag FLAG_SUPRA_BADGE_WON
	setflag FLAG_BADGE08_GET
	setflag FLAG_DEFEATED_SOOTOPOLIS_GYM
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1
	setvar VAR_SOOTOPOLIS_CITY_STATE, 6
	message Supra_Text_BoolBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	call Supra_StandLeader
	call Supra_GroupChatScene
	goto Supra_LeaderAfter

Supra_GroupChatScene:
	msgbox Supra_Text_GalleryIsolation, MSGBOX_DEFAULT
	msgbox Supra_Text_GalleryInvites, MSGBOX_DEFAULT
	closemessage
	playse SE_POKENAV_ON
	msgbox Supra_Text_GroupChatOpen, MSGBOX_DEFAULT
	msgbox Supra_Text_GroupChatSupra, MSGBOX_DEFAULT
	playse SE_SELECT
	msgbox Supra_Text_GroupChatResponses, MSGBOX_DEFAULT
	playse SE_SELECT
	msgbox Supra_Text_GroupChatNihaal, MSGBOX_DEFAULT
	msgbox Supra_Text_GroupChatEveryone, MSGBOX_DEFAULT
	closemessage
	playse SE_POKENAV_OFF
	msgbox Supra_Text_GroupChatAfter, MSGBOX_DEFAULT
	return

Supra_LeaderRepeat:
	faceplayer
Supra_LeaderAfter:
	msgbox Supra_Text_LeaderAfter, MSGBOX_DEFAULT
	releaseall
	end

Supra_StandLeader:
	removeobject LOCALID_SUPRA_LEADER
	call Supra_SetStandingGraphics
	addobject LOCALID_SUPRA_LEADER
	applymovement LOCALID_SUPRA_LEADER, Common_Movement_FacePlayer
	waitmovement LOCALID_SUPRA_LEADER
	setvar VAR_LAST_TALKED, LOCALID_SUPRA_LEADER
	return

Supra_EventScript_Toiletries::
	msgbox Supra_Text_Toiletries, MSGBOX_SIGN
	end

Supra_EventScript_JungleJuice::
	lockall
	goto_if_unset FLAG_SUPRA_BADGE_WON, Supra_JungleJuiceClosed
	goto_if_set FLAG_SUPRA_JUNGLE_JUICE_GIVEN, Supra_JungleJuiceEmpty
	giveitem ITEM_JUNGLE_JUICE, 10
	goto_if_eq VAR_RESULT, FALSE, Supra_JungleJuiceNoRoom
	setflag FLAG_SUPRA_JUNGLE_JUICE_GIVEN
	releaseall
	end

Supra_JungleJuiceClosed:
	msgbox Supra_Text_JungleJuiceClosed, MSGBOX_DEFAULT
	releaseall
	end

Supra_JungleJuiceEmpty:
	msgbox Supra_Text_JungleJuiceEmpty, MSGBOX_DEFAULT
	releaseall
	end

Supra_JungleJuiceNoRoom:
	msgbox Supra_Text_JungleJuiceNoRoom, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_HotelUp::
	lockall
	warp MAP_SUPRA_GYM_HOTEL, 28, 2
	waitstate
	releaseall
	end

Supra_EventScript_ExitLift::
	lockall
	warp MAP_SUPRA_GYM_ENTRY, 7, 9
	waitstate
	releaseall
	end

Supra_Text_FunctionStart:
	.string "SUPRA: My function's gone to\n"
	.string "shit. Can you help me fix it?\p"
	.string "SRI 1's sick in the bathroom.\n"
	.string "SRI 2's about to leave for KAMS.\p"
	.string "SRI 3 needs somewhere quiet.\n"
	.string "Check all three, please.$"

Supra_Text_Sri1Intro:
	.string "SRI 1: HURRRGH! BLEEUGH!\p"
	.string "Oh, no. There's more.\n"
	.string "HRRRAAAGH!\p"
	.string "Ugh. The toilet just coughed\n"
	.string "back at me.$"

Supra_Text_Sri1Encounter:
	.string "WEEZING and GARBODOR jump out!$"

Supra_Text_Sri1After:
	.string "SRI 1: Thanks. I'll sip some\n"
	.string "water and sit down.\p"
	.string "Maybe should've gone easier on\n"
	.string "the jungle juice.$"

Supra_Text_Sri2Intro:
	.string "SRI 2: This func is lame!\n"
	.string "I'm going to KAMS. There's\l"
	.string "way badder huzz there!\p"
	.string "You tell him that Supra's func\n"
	.string "is better.\p"
	.string "SRI 2: Better than KAMS?\n"
	.string "Fat chance! Prove it. Battle me.$"

Supra_Text_Sri2Defeat:
	.string "All right. The func wins.$"

Supra_Text_Sri2Stays:
	.string "SRI 2: Fine, I'm staying.\n"
	.string "I'm keeping my shoes on, though.$"

Supra_Text_Sri3Intro:
	.string "SRI 3: I'm drunk, I'm tired,\n"
	.string "and this room is too loud.\p"
	.string "One battle, then let me sleep.$"

Supra_Text_Sri3Defeat:
	.string "Finally. I'm going to bed.$"

Supra_Text_Sri3After:
	.string "SRI 3: What's that? Is that za\n"
	.string "I smell? Say less.$"

Supra_Text_DoubleIntro:
	.string "AADI: OK, good job cleaning up.\p"
	.string "But Supra's next, and fair\n"
	.string "warning, he's had a couple\n"
	.string "too many…\p"
	.string "PRINEET: B-b-b-booll!$"

Supra_Text_AadiDefeat:
	.string "Okay. Supra's up next. Good luck.$"

Supra_Text_PrineetDefeat:
	.string "B-b-b-booll?$"

Supra_Text_DoubleWait:
	.string "Check on all three Sris before\n"
	.string "you try to battle Aadi and\l"
	.string "Prineet.$"

Supra_Text_DoubleNeedTwo:
	.string "You'll need two Pokémon able\n"
	.string "to battle. Come back ready.$"

Supra_Text_DoubleAfter:
	.string "AADI: Supra's waiting through\n"
	.string "that door.$"

Supra_Text_LeaderPassedOut:
	.string "Supra's out cold on the floor.\p"
	.string "SUPRA: …Cheers to the governor…\p"
	.string "You nudge him. He bolts upright.$"

Supra_Text_LeaderIntro:
	.string "SUPRA: You helped the Sri Trio?\n"
	.string "The Srio? Really good.\p"
	.string "I blacked out at my own party.\n"
	.string "Your Pokémon party's next.$"

Supra_Text_LeaderDefeat:
	.string "Guess I blacked out again.$"

Supra_Text_BoolBadge:
	.string "{PLAYER} received the BOOL BADGE!$"

Supra_Text_GalleryIsolation:
	.string "SUPRA: I thought everybody\n"
	.string "faded.\p"
	.string "The Gallery kept telling me,\n"
	.string "“Don't bother texting them.\l"
	.string "They're busy.”\p"
	.string "Usually when someone goes\n"
	.string "quiet, I just hit them up.\p"
	.string "But for some reason,\n"
	.string "I believed them.$"

Supra_Text_GalleryInvites:
	.string "SUPRA: Then I checked with Sid.\n"
	.string "They told him I canceled.\p"
	.string "Nipun got a different address.\n"
	.string "They were keeping us from\l"
	.string "comparing notes.\p"
	.string "Hang on. I'm putting the real\n"
	.string "invite in the group chat.$"

Supra_Text_GroupChatOpen:
	.string "Supra tilts his PokéNav so you\n"
	.string "can see the chat.$"

Supra_Text_GroupChatSupra:
	.string "SUPRA: Y'all still down?\n"
	.string "Fifa at Nihaal's?\p"
	.string "That's the real invite. If\n"
	.string "anyone says it's off, ask in\l"
	.string "here first.$"

Supra_Text_GroupChatResponses:
	.string "SID: wait, you didn't cancel?\n"
	.string "yeah i'm in.\p"
	.string "NIPUN: bro i was about to go\n"
	.string "to the wrong house$"

Supra_Text_GroupChatNihaal:
	.string "NIHAAL: yeah pu. fixed the\n"
	.string "fence. my parents are in\l"
	.string "california and i told acepyr\l"
	.string "they died so they let me off\l"
	.string "for a couple hours. lmk when here\p"
	.string "SURYA: bet\p"
	.string "TEERTHRAJ: I can drive if\n"
	.string "anybody needs a ride.\p"
	.string "SAKSHAM: can't come unless I\n"
	.string "can get a ride$"

Supra_Text_GroupChatEveryone:
	.string "Supra keeps the chat open.\n"
	.string "One more reply comes in.\p"
	.string "SHIVI: The great fade…\n"
	.string "jk I gotchu$"

Supra_Text_GroupChatAfter:
	.string "SUPRA: That's everyone.\n"
	.string "Go ahead.\p"
	.string "I'll catch up once this room\n"
	.string "stops spinning.$"

Supra_Text_LeaderAfter:
	.string "SUPRA: W bools. Lift's on the\n"
	.string "right. Press A at the doors.\p"
	.string "Or feel free to drink some\n"
	.string "jungle juice.$"

Supra_Text_Toiletries:
	.string "Shivi's toiletries. Supra's\n"
	.string "vomit is all over them.$"

Supra_Text_JungleJuiceClosed:
	.string "A keg full of jungle juice.$"

Supra_Text_JungleJuiceEmpty:
	.string "You already filled ten bottles.$"

Supra_Text_JungleJuiceNoRoom:
	.string "Make room for ten bottles.$"
