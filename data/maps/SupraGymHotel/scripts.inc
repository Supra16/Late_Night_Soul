SupraGymHotel_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Supra_HotelOnTransition
	map_script MAP_SCRIPT_ON_LOAD, Supra_HotelOnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Supra_HotelOnFrame
	.byte 0

Supra_HotelOnTransition:
	setvar VAR_TEMP_E, 2
	checkfollowernpc
	call_if_eq VAR_RESULT, FALSE, Supra_AdvaitAtReception
	goto_if_set FLAG_SUPRA_MANUSHRI_WON, Supra_HideLoungeGuests
	goto_if_unset FLAG_SUPRA_CURTAIN_OPEN, Supra_HideLoungeGuests
	end

Supra_HideLoungeGuests:
	setflag FLAG_TEMP_3
	end

Supra_AdvaitAtReception:
	clearflag FLAG_SUPRA_ADVAIT_STARTED
	return

Supra_HotelOnLoad:
	goto_if_set FLAG_SUPRA_MANUSHRI_WON, Supra_OpenClearedLounge
	call_if_set FLAG_SUPRA_CURTAIN_OPEN, Supra_OpenCurtainTiles
	end

Supra_OpenClearedLounge:
	call Supra_OpenCurtainTiles
	call Supra_OpenFunctionDoor
	end

Supra_OpenCurtainTiles:
	setvar VAR_TEMP_2, 1
	setmetatileinrange 25, 5, 27, 5, 0x23E, FALSE, 3
	return

Supra_OpenFunctionDoor:
	setmetatileinrange 28, 1, 28, 1, 0x24A, TRUE, 3
	return

Supra_HotelOnFrame:
	map_script_2 VAR_TEMP_E, 0, Supra_ReloadHotel
	map_script_2 VAR_TEMP_E, 1, Supra_ReloadHotel
	.2byte 0

Supra_ReloadHotel:
	lockall
	warpsilent MAP_SUPRA_GYM_HOTEL, 15, 22
	waitstate
	releaseall
	end

Supra_EventScript_Advait::
	lock
	faceplayer
	goto_if_set FLAG_SUPRA_MANUSHRI_WON, Supra_AdvaitFound
	msgbox Supra_Text_AdvaitIntro, MSGBOX_DEFAULT
	closemessage
	setfollowernpc LOCALID_SUPRA_ADVAIT, FNPC_WHITE_OUT, Supra_EventScript_AdvaitEscort
	releaseall
	end

Supra_EventScript_AdvaitEscort:
	lockall
	facefollowernpc
	goto_if_unset FLAG_SUPRA_FOUND_LANYARD, Supra_AdvaitCommitteeHint
	goto_if_unset FLAG_SUPRA_FOUND_WINDOWS, Supra_AdvaitGalleryHint
	msgbox Supra_Text_AdvaitLoungeHint, MSGBOX_DEFAULT
	releaseall
	end

Supra_AdvaitCommitteeHint:
	msgbox Supra_Text_AdvaitCommitteeHint, MSGBOX_DEFAULT
	releaseall
	end

Supra_AdvaitGalleryHint:
	msgbox Supra_Text_AdvaitGalleryHint, MSGBOX_DEFAULT
	releaseall
	end

Supra_AdvaitFound:
	msgbox Supra_Text_AdvaitFound, MSGBOX_DEFAULT
	release
	end

Supra_EventScript_DelegateM::
	lockall
	faceplayer
	goto_if_set FLAG_SUPRA_FOUND_LANYARD, Supra_WestDelegateHint
	goto_if_unset FLAG_SUPRA_ADVAIT_STARTED, Supra_ModelReception
	msgbox Supra_Text_WestDelegateChallenge, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SUPRA_WEST_DELEGATE
	trainerbattle_no_intro TRAINER_SUPRA_WEST_DELEGATE, Supra_Text_WestDelegateDefeat
	setflag FLAG_SUPRA_FOUND_LANYARD
Supra_WestDelegateHint:
	msgbox Supra_Text_Lanyard, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_DelegateF::
	lockall
	faceplayer
	goto_if_set FLAG_SUPRA_FOUND_WINDOWS, Supra_EastDelegateHint
	goto_if_unset FLAG_SUPRA_ADVAIT_STARTED, Supra_ModelReception
	goto_if_unset FLAG_SUPRA_FOUND_LANYARD, Supra_EastDelegateEarly
	msgbox Supra_Text_EastDelegateChallenge, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_SUPRA_EAST_DELEGATE
	trainerbattle_no_intro TRAINER_SUPRA_EAST_DELEGATE, Supra_Text_EastDelegateDefeat
	setflag FLAG_SUPRA_FOUND_WINDOWS
Supra_EastDelegateHint:
	msgbox Supra_Text_Windows, MSGBOX_DEFAULT
	releaseall
	end

Supra_EastDelegateEarly:
	msgbox Supra_Text_EastDelegateEarly, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_CurtainApproach::
	goto_if_unset FLAG_SUPRA_FOUND_LANYARD, Supra_NoLoungeScene
	goto_if_unset FLAG_SUPRA_FOUND_WINDOWS, Supra_NoLoungeScene
	lockall
	goto Supra_RevealCurtain

Supra_EventScript_Curtain::
	lockall
	goto_if_eq VAR_TEMP_2, 1, Supra_CurtainDone
	goto_if_unset FLAG_SUPRA_FOUND_LANYARD, Supra_CurtainLocked
	goto_if_unset FLAG_SUPRA_FOUND_WINDOWS, Supra_CurtainLocked
Supra_RevealCurtain:
	playse SE_CONTEST_CURTAIN_RISE
	waitse
	setflag FLAG_SUPRA_CURTAIN_OPEN
	call Supra_OpenCurtainTiles
	clearflag FLAG_TEMP_3
	addobject LOCALID_SUPRA_HOTEL_BOSS
	addobject LOCALID_SUPRA_MANUSHRI
	special DrawWholeMapView
Supra_CurtainDone:
	releaseall
	end

Supra_CurtainLocked:
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_lt VAR_0x8005, 5, Supra_ReloadHotel
	msgbox Supra_Text_CurtainLocked, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_Decoy::
	msgbox Supra_Text_Decoy, MSGBOX_NPC
	end

Supra_EventScript_Mika::
	playmoncry SPECIES_DRILBUR, CRY_MODE_NORMAL
	waitmoncry
	msgbox Supra_Text_Mika, MSGBOX_NPC
	end

Supra_EventScript_HotelSign::
	msgbox Supra_Text_HotelSign, MSGBOX_SIGN
	end

Supra_EventScript_CommitteeSign::
	msgbox Supra_Text_CommitteeSign, MSGBOX_SIGN
	end

Supra_EventScript_GallerySign::
	msgbox Supra_Text_GallerySign, MSGBOX_SIGN
	end

Supra_EventScript_ShreyaDasari::
	lockall
	faceplayer
	goto_if_defeated TRAINER_SUPRA_SHREYA_DASARI, Supra_ShreyaAfterBattle
	msgbox Supra_Text_ShreyaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SUPRA_SHREYA_DASARI, Supra_Text_ShreyaDefeat
Supra_ShreyaAfterBattle:
	msgbox Supra_Text_ShreyaAfterBattle, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_AlexRuan::
	lockall
	faceplayer
	goto_if_defeated TRAINER_SUPRA_ALEX_RUAN, Supra_AlexAfterBattle
	playse SE_RG_CARD_FLIPPING
	msgbox Supra_Text_AlexIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SUPRA_ALEX_RUAN, Supra_Text_AlexDefeat
Supra_AlexAfterBattle:
	msgbox Supra_Text_AlexAfterBattle, MSGBOX_DEFAULT
	releaseall
	end

Supra_EventScript_LoungeEntrance::
	goto_if_set FLAG_SUPRA_MANUSHRI_WON, Supra_NoLoungeScene
	goto_if_unset FLAG_SUPRA_CURTAIN_OPEN, Supra_NoLoungeScene
	goto_if_unset FLAG_SUPRA_ADVAIT_STARTED, Supra_NoLoungeScene
	goto_if_unset FLAG_SUPRA_FOUND_LANYARD, Supra_NoLoungeScene
	goto_if_unset FLAG_SUPRA_FOUND_WINDOWS, Supra_NoLoungeScene
	lockall
	goto Supra_LoungeScene

Supra_NoLoungeScene:
	end

Supra_EventScript_ModelPair::
	lockall
	goto_if_unset FLAG_SUPRA_CURTAIN_OPEN, Supra_CurtainLocked
	goto_if_unset FLAG_SUPRA_ADVAIT_STARTED, Supra_ModelReception
	goto_if_unset FLAG_SUPRA_FOUND_LANYARD, Supra_AdvaitCommitteeHint
	goto_if_unset FLAG_SUPRA_FOUND_WINDOWS, Supra_AdvaitGalleryHint
Supra_LoungeScene:
	setvar VAR_TEMP_1, 1
	applymovement LOCALID_SUPRA_MANUSHRI, Supra_Movement_LoungeFaceSupra
	applymovement LOCALID_SUPRA_HOTEL_BOSS, Supra_Movement_LoungeFaceManushri
	waitmovement LOCALID_SUPRA_MANUSHRI
	waitmovement LOCALID_SUPRA_HOTEL_BOSS
	msgbox Supra_Text_ManushriOpening, MSGBOX_DEFAULT
	msgbox Supra_Text_SupraOpening, MSGBOX_DEFAULT
	msgbox Supra_Text_ManushriMotion, MSGBOX_DEFAULT
	msgbox Supra_Text_SupraSeconds, MSGBOX_DEFAULT
	msgbox Supra_Text_AdvaitPhoto, MSGBOX_DEFAULT
	closemessage
	playse SE_CARD
	fadescreen FADE_TO_WHITE
	fadescreen FADE_FROM_WHITE
	applymovement LOCALID_SUPRA_MANUSHRI, Supra_Movement_LoungeCatch
	applymovement LOCALID_SUPRA_HOTEL_BOSS, Common_Movement_FacePlayer
	waitmovement LOCALID_SUPRA_MANUSHRI
	waitmovement LOCALID_SUPRA_HOTEL_BOSS
	msgbox Supra_Text_ManushriCaught, MSGBOX_DEFAULT
	msgbox Supra_Text_SupraCaught, MSGBOX_DEFAULT
	msgbox Supra_Text_ManushriChallenge, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LAST_TALKED, LOCALID_SUPRA_MANUSHRI
	cleartrainerflag TRAINER_SUPRA_MANUSHRI
	trainerbattle_no_intro TRAINER_SUPRA_MANUSHRI, Supra_Text_ManushriDefeat
Supra_ManushriWon:
	setflag FLAG_SUPRA_MANUSHRI_WON
	msgbox Supra_Text_ManushriWharton, MSGBOX_DEFAULT
	closemessage
	callnative Supra_StartDeparture, TRUE
	.byte LOCALID_SUPRA_MANUSHRI, 26, 12
	call_if_eq VAR_RESULT, TRUE, Supra_WaitForDeparture
	removeobject LOCALID_SUPRA_MANUSHRI
	msgbox Supra_Text_ModelBoss, MSGBOX_DEFAULT
	closemessage
	call Supra_OpenFunctionDoor
	special DrawWholeMapView
	call Supra_ModelExit
	removeobject LOCALID_SUPRA_HOTEL_BOSS
	msgbox Supra_Text_AdvaitFound, MSGBOX_DEFAULT
	closemessage
	callnative Supra_StartDeparture, TRUE
	.byte OBJ_EVENT_ID_NPC_FOLLOWER, 26, 12
	call_if_eq VAR_RESULT, TRUE, Supra_WaitForDeparture
	call Supra_EndEscort
	releaseall
	end

Supra_Movement_LoungeFaceSupra:
	face_right
	step_end

Supra_Movement_LoungeFaceManushri:
	face_left
	step_end

Supra_Movement_LoungeCatch:
	face_player
	emote_exclamation_mark
	step_end

Supra_ModelReception:
	msgbox Supra_Text_ModelHint, MSGBOX_DEFAULT
	releaseall
	end

Supra_ModelExit:
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8005, 2, Supra_ModelExitDirect
	goto_if_lt VAR_0x8004, 26, Supra_ModelExitDirect
	applymovement LOCALID_SUPRA_HOTEL_BOSS, Supra_Movement_ModelLeaveAround
	waitmovement LOCALID_SUPRA_HOTEL_BOSS
	return

Supra_ModelExitDirect:
	applymovement LOCALID_SUPRA_HOTEL_BOSS, Supra_Movement_ModelLeave
	waitmovement LOCALID_SUPRA_HOTEL_BOSS
	return

Supra_Movement_ModelLeaveAround:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	step_end

Supra_Movement_ModelLeave:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	step_end

Supra_EndEscort:
	destroyfollowernpc
	clearflag FLAG_SUPRA_ADVAIT_STARTED
	return

Supra_EventScript_CouchUp::
	lockall
	call Supra_EndEscort
	warp MAP_SUPRA_GYM_COUCH, 14, 2
	waitstate
	releaseall
	end

Supra_EventScript_FunctionDoor::
	lockall
	goto_if_unset FLAG_SUPRA_MANUSHRI_WON, Supra_FunctionDoorLocked
	call Supra_EndEscort
	warp MAP_SUPRA_GYM_FUNCTION, 12, 15
	waitstate
	releaseall
	end

Supra_FunctionDoorLocked:
	msgbox Supra_Text_FunctionDoorLocked, MSGBOX_DEFAULT
	releaseall
	end

Supra_Text_AdvaitIntro:
	.string "ADVAIT GATTU: Supra's about to\n"
	.string "miss our Model UN session.\p"
	.string "Rumor is he has a Model UN fling.\n"
	.string "Let's catch him in the act!\p"
	.string "Start in the committee room to\n"
	.string "the west. A gentleman in there\l"
	.string "saw him leave with a delegate\l"
	.string "from Delaware.$"

Supra_Text_AdvaitCommitteeHint:
	.string "ADVAIT: Let's talk to the\n"
	.string "gentleman in the west committee\l"
	.string "room. He saw them leave.$"

Supra_Text_AdvaitGalleryHint:
	.string "ADVAIT: The east gallery is\n"
	.string "across from the central hall.\p"
	.string "Find the delegate by the tables.$"

Supra_Text_AdvaitLoungeHint:
	.string "ADVAIT: Take the gallery's north\n"
	.string "passage to the private lounge.$"

Supra_Text_AdvaitFound:
	.string "ADVAIT: He left the session?\n"
	.string "Guess that motion is tabled.$"

Supra_Text_WestDelegateChallenge:
	.string "You want to know who Supra left\n"
	.string "with? Motion to battle first.$"

Supra_Text_WestDelegateDefeat:
	.string "The motion carries.$"

Supra_Text_EastDelegateEarly:
	.string "Talk to the delegate in the west\n"
	.string "committee room first.$"

Supra_Text_EastDelegateChallenge:
	.string "The west delegate sent you?\p"
	.string "Beat me in a battle and I'll tell\n"
	.string "you where they went.$"

Supra_Text_EastDelegateDefeat:
	.string "Fine. Off the record, okay?$"

Supra_Text_CurtainLocked:
	.string "The private lounge curtain is shut.\n"
	.string "Check with the delegates first.$"

Supra_Text_Lanyard:
	.string "Supra had a red lanyard. He and\n"
	.string "a “Manushri” left during recess.\p"
	.string "The delegate in the east gallery\n"
	.string "might know where they went.$"

Supra_Text_Windows:
	.string "Those two wanted somewhere quiet.\p"
	.string "I sent them up the north passage\n"
	.string "to the private lounge.\p"
	.string "Who knows what they might be\n"
	.string "getting up to.$"

Supra_Text_Decoy:
	.string "We're here to discuss trade,\n"
	.string "if that's what you're asking.$"

Supra_Text_Mika:
	.string "MIKA: Have you seen Supra?\n"
	.string "We were going to ruminate\l"
	.string "together.$"

Supra_Text_HotelSign:
	.string "MODEL UN CONFERENCE WING\p"
	.string "WEST: Committee room\n"
	.string "EAST: Delegates' gallery$"

Supra_Text_CommitteeSign:
	.string "WEST COMMITTEE ROOM\n"
	.string "Please silence your PokéNav.$"

Supra_Text_GallerySign:
	.string "DELEGATES' GALLERY\n"
	.string "Private lounge via north passage.$"

Supra_Text_ShreyaIntro:
	.string "SHREYA DASARI: I'm not gonna\n"
	.string "let you have Supra!\p"
	.string "Or Shreya Jagnade!$"

Supra_Text_ShreyaDefeat:
	.string "Fine. Consider me out of the way.\p"
	.string "His corny pickup lines won't\n"
	.string "work anyways.$"

Supra_Text_ShreyaAfterBattle:
	.string "You can keep looking.\n"
	.string "I'm staying out of it this time.$"

Supra_Text_ModelHint:
	.string "The pair is deep in conversation.\n"
	.string "Advait's looking for them too.\p"
	.string "He's back at reception.$"

Supra_Text_FunctionDoorLocked:
	.string "The function room is closed.$"

Supra_Text_AlexIntro:
	.string "Alex Ruan riffle-shuffles a deck.\p"
	.string "ALEX: Pick a card. Actually,\n"
	.string "pick a lead. We'll battle.$"

Supra_Text_AlexDefeat:
	.string "I should've cut the deck.$"

Supra_Text_AlexAfterBattle:
	.string "ALEX: Want to know the trick?\n"
	.string "Keep a straight face.\p"
	.string "Supra hides his spare Mega Stone\n"
	.string "in the couch upstairs.\p"
	.string "Check the seam after you beat him.\n"
	.string "It's the one in the middle.$"

Supra_Text_ManushriOpening:
	.string "MANUSHRI: Supra, your closing\n"
	.string "statements were so hot…\p"
	.string "The way you referenced Carti\n"
	.string "and Drake was so cool…$"

Supra_Text_SupraOpening:
	.string "SUPRA: That's nothing, baby…\p"
	.string "I'm just so Opium and OVO.\n"
	.string "It comes easy to me…$"

Supra_Text_ManushriMotion:
	.string "MANUSHRI: I'd like to motion\n"
	.string "for an unmoderated caucus.\p"
	.string "Just the two of us.$"

Supra_Text_SupraSeconds:
	.string "SUPRA: The chair recognizes\n"
	.string "the delegate from Delaware.$"

Supra_Text_AdvaitPhoto:
	.string "Advait raises his phone…$"

Supra_Text_ManushriCaught:
	.string "MANUSHRI: WTF?$"

Supra_Text_SupraCaught:
	.string "SUPRA: Ayo…$"

Supra_Text_ManushriChallenge:
	.string "MANUSHRI: Delete that right now!\p"
	.string "And you. Battle me. You're not\n"
	.string "leaving with that picture.$"

Supra_Text_ManushriDefeat:
	.string "The chair is clearly biased.$"

Supra_Text_ManushriWharton:
	.string "MANUSHRI: I'm going to Wharton.\n"
	.string "It's your loss, Supra.$"

Supra_Text_ModelBoss:
	.string "SUPRA: Oh, no. What a fumble.\p"
	.string "Oh well. The true love of my\n"
	.string "life was Saanji anyways.\p"
	.string "No matter. The function awaits.\n"
	.string "Come through that door.$"
