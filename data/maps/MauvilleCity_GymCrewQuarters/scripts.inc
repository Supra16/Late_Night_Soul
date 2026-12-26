MauvilleCity_GymCrewQuarters_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FireStation_CrewQuarters_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, FireStation_CrewQuarters_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FireStation_CrewQuarters_OnFrame
	.byte 0

@ TEMP_0/6/7 are the intake, hose, and relief states. TEMP_1 latches the pump door.
@ TEMP_2/3 are the dispatch lock and answer index. TEMP_4 records whether
@ Adhya is cornered. TEMP_5 is the shutter mask and TEMP_8/9 are her position.
FireStation_CrewQuarters_OnTransition:
	setvar VAR_TEMP_F, 4
	setvar VAR_TEMP_8, 10
	setvar VAR_TEMP_9, 15
	setvar VAR_TEMP_7, 1
	call_if_defeated TRAINER_ANTRA, FireStation_SetAntraInDispatch
	call_if_defeated TRAINER_ADHYA, FireStation_SetAdhyaNearPole
	end

FireStation_SetAntraInDispatch:
	setobjectxyperm LOCALID_FIRE_STATION_ANTRA, 9, 20
	return

FireStation_SetAdhyaNearPole:
	setobjectxyperm LOCALID_FIRE_STATION_ADHYA, 7, 5
	return

FireStation_CrewQuarters_OnFrame:
	map_script_2 VAR_TEMP_F, 0, FireStation_EventScript_ReenterCrewQuarters
	map_script_2 VAR_TEMP_F, 1, FireStation_EventScript_ReenterCrewQuarters
	map_script_2 VAR_TEMP_F, 2, FireStation_EventScript_ReenterCrewQuarters
	map_script_2 VAR_TEMP_F, 3, FireStation_EventScript_ReenterCrewQuarters
	.2byte 0

@ Saves made in the old upstairs layout resume at the ladder on the expanded floor.
FireStation_EventScript_ReenterCrewQuarters::
	lockall
	warpsilent MAP_MAUVILLE_CITY_GYM_CREW_QUARTERS, 13, 35
	waitstate
	releaseall
	end

FireStation_CrewQuarters_OnLoad:
	call FireStation_UpdateCrewQuarters
	end

FireStation_UpdateCrewQuarters:
	call FireStation_UpdatePump
	call_if_defeated TRAINER_ANANYA, FireStation_OpenBriefing
	call_if_eq VAR_TEMP_2, 1, FireStation_OpenDispatch
	call_if_defeated TRAINER_ANTRA, FireStation_OpenChase
	call FireStation_UpdateChase
	return

FireStation_UpdatePump:
	call_if_defeated TRAINER_ANANYA, FireStation_SetPumpReady
	setmetatileinrange 3, 35, 3, 35, METATILE_MauvilleGym_PumpPanelOff, TRUE, 0
	setmetatileinrange 11, 34, 11, 34, METATILE_MauvilleGym_PumpPanelOff, TRUE, 0
	setmetatileinrange 2, 32, 2, 32, METATILE_MauvilleGym_PumpPanelOff, TRUE, 0
	setmetatileinrange 3, 33, 4, 33, METATILE_MauvilleGym_CrewDivider, TRUE, 0
	call_if_eq VAR_TEMP_0, 1, FireStation_IntakeActive
	call_if_eq VAR_TEMP_6, 1, FireStation_HoseActive
	call_if_eq VAR_TEMP_7, 1, FireStation_ReliefActive
	goto_if_defeated TRAINER_ANANYA, FireStation_OpenPump
	goto_if_eq VAR_TEMP_1, 1, FireStation_OpenPump
	return

FireStation_SetPumpReady:
	setvar VAR_TEMP_0, 1
	setvar VAR_TEMP_6, 1
	setvar VAR_TEMP_7, 0
	return

FireStation_IntakeActive:
	setmetatileinrange 3, 35, 3, 35, METATILE_MauvilleGym_PumpPanelOn, TRUE, 0
	setmetatileinrange 3, 33, 4, 33, METATILE_MauvilleGym_CrewFloor, FALSE, 3
	return

FireStation_HoseActive:
	setmetatileinrange 11, 34, 11, 34, METATILE_MauvilleGym_PumpPanelOn, TRUE, 0
	return

FireStation_ReliefActive:
	setmetatileinrange 2, 32, 2, 32, METATILE_MauvilleGym_PumpPanelOn, TRUE, 0
	return

FireStation_OpenPump:
	call FireStation_IntakeActive
	setmetatileinrange 11, 31, 12, 31, METATILE_MauvilleGym_CrewFloor, FALSE, 3
	return

FireStation_OpenBriefing:
	setmetatileinrange 7, 28, 8, 28, METATILE_MauvilleGym_CrewFloor, FALSE, 3
	return

FireStation_OpenDispatch:
	setmetatileinrange 7, 21, 8, 21, METATILE_MauvilleGym_CrewFloor, FALSE, 3
	return

FireStation_OpenChase:
	call FireStation_OpenDispatch
	setmetatileinrange 7, 18, 8, 18, METATILE_MauvilleGym_CrewFloor, FALSE, 3
	return

	.macro firestation_toggle var:req
	setvar VAR_0x8004, 1
	subvar VAR_0x8004, \var
	copyvar \var, VAR_0x8004
	.endm

FireStation_EventScript_IntakeValve::
	lockall
	goto_if_defeated TRAINER_ANANYA, FireStation_PumpSecured
	goto_if_eq VAR_TEMP_1, 1, FireStation_PumpSecured
	firestation_toggle VAR_TEMP_0
	firestation_toggle VAR_TEMP_7
	call FireStation_UpdatePump
	call FireStation_RedrawCrewQuarters
	msgbox FireStation_Text_IntakeValve, MSGBOX_DEFAULT
	releaseall
	end

FireStation_EventScript_HoseValve::
	lockall
	goto_if_defeated TRAINER_ANANYA, FireStation_PumpSecured
	goto_if_eq VAR_TEMP_1, 1, FireStation_PumpSecured
	firestation_toggle VAR_TEMP_6
	firestation_toggle VAR_TEMP_7
	call FireStation_UpdatePump
	call FireStation_RedrawCrewQuarters
	msgbox FireStation_Text_HoseValve, MSGBOX_DEFAULT
	releaseall
	end

FireStation_EventScript_ReliefValve::
	lockall
	goto_if_defeated TRAINER_ANANYA, FireStation_PumpSecured
	goto_if_eq VAR_TEMP_1, 1, FireStation_PumpSecured
	firestation_toggle VAR_TEMP_7
	call FireStation_UpdatePump
	call FireStation_RedrawCrewQuarters
	msgbox FireStation_Text_ReliefValve, MSGBOX_DEFAULT
	releaseall
	end

	.purgem firestation_toggle

FireStation_EventScript_PumpConsole::
	lockall
	goto_if_defeated TRAINER_ANANYA, FireStation_PumpSecured
	goto_if_eq VAR_TEMP_1, 1, FireStation_PumpSecured
	goto_if_ne VAR_TEMP_0, 1, FireStation_PumpInstructions
	goto_if_ne VAR_TEMP_6, 1, FireStation_PumpInstructions
	goto_if_ne VAR_TEMP_7, 0, FireStation_PumpInstructions
	setvar VAR_TEMP_1, 1
	call FireStation_OpenPump
	call FireStation_RedrawCrewQuarters
	msgbox FireStation_Text_PumpOpen, MSGBOX_DEFAULT
	releaseall
	end

FireStation_PumpInstructions:
	msgbox FireStation_Text_PumpInstructions, MSGBOX_DEFAULT
	releaseall
	end

FireStation_PumpSecured:
	msgbox FireStation_Text_PumpOpen, MSGBOX_DEFAULT
	releaseall
	end

FireStation_EventScript_PromPhoto::
	msgbox FireStation_Text_PromPhoto, MSGBOX_SIGN
	end

FireStation_EventScript_PlaylistBoard::
	msgbox FireStation_Text_PlaylistBoard, MSGBOX_SIGN
	end

FireStation_EventScript_CoffeeTV::
	lockall
	setmetatile 3, 22, METATILE_MauvilleGym_CoffeeTVFrame1, TRUE
	special DrawWholeMapView
	delay 24
	setmetatile 3, 22, METATILE_MauvilleGym_CoffeeTVFrame2, TRUE
	special DrawWholeMapView
	msgbox FireStation_Text_CoffeeTV, MSGBOX_DEFAULT
	setmetatile 3, 22, METATILE_MauvilleGym_CoffeeTVOff, TRUE
	special DrawWholeMapView
	releaseall
	end

FireStation_EventScript_AntraEvidence:
	lockall
	faceplayer
	msgbox FireStation_Text_DispatchPrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FireStation_DispatchExit
	setvar VAR_TEMP_3, 0
FireStation_DispatchPick:
	dynmultipush FireStation_Text_PickProm, 0
	dynmultipush FireStation_Text_PickScreenshot, 1
	dynmultipush FireStation_Text_PickVideo, 2
	dynmultipush FireStation_Text_PickCancel, 3
	dynmultistack 0, 0, FALSE, 4, FALSE, 0, NULL
	goto_if_ge VAR_RESULT, 3, FireStation_DispatchExit
	goto_if_ne VAR_RESULT, VAR_TEMP_3, FireStation_DispatchWrong
	addvar VAR_TEMP_3, 1
	goto_if_eq VAR_TEMP_3, 3, FireStation_DispatchCorrect
	msgbox FireStation_Text_DispatchNext, MSGBOX_DEFAULT
	goto FireStation_DispatchPick

FireStation_DispatchWrong:
	msgbox FireStation_Text_DispatchHint, MSGBOX_DEFAULT
	goto FireStation_DispatchExit

FireStation_DispatchCorrect:
	msgbox FireStation_Text_AntraCoffeeReveal, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_2, 1
	call FireStation_OpenDispatch
	call FireStation_RedrawCrewQuarters
	applymovement LOCALID_FIRE_STATION_ANTRA, FireStation_Movement_AntraEntersDispatch
	waitmovement LOCALID_FIRE_STATION_ANTRA
	call FireStation_SetAntraInDispatch
	goto FireStation_StartAntraBattle

FireStation_DispatchExit:
	releaseall
	end

FireStation_Movement_AntraEntersDispatch:
	walk_up
	walk_up
	walk_right
	face_down
	step_end

FireStation_EventScript_ChaseInstructions::
	msgbox FireStation_Text_ChaseInstructions, MSGBOX_SIGN
	end

FireStation_EventScript_WestVent::
	lockall
	goto_if_defeated TRAINER_ADHYA, FireStation_ChaseCleared
	goto_if_eq VAR_TEMP_4, 3, FireStation_ChaseCornered
	callnative FireStation_ToggleVent, TRUE
	.byte 0
	goto FireStation_VentFeedback

FireStation_EventScript_EastVent::
	lockall
	goto_if_defeated TRAINER_ADHYA, FireStation_ChaseCleared
	goto_if_eq VAR_TEMP_4, 3, FireStation_ChaseCornered
	callnative FireStation_ToggleVent, TRUE
	.byte 1
FireStation_VentFeedback:
	goto_if_eq VAR_RESULT, FALSE, FireStation_VentBlocked
	call FireStation_RedrawCrewQuarters
	releaseall
	end

FireStation_VentBlocked:
	msgbox FireStation_Text_VentBlocked, MSGBOX_DEFAULT
	releaseall
	end

FireStation_ChaseFlush:
	lockall
	callnative FireStation_FlushAdhya, TRUE
	goto_if_eq VAR_RESULT, 0, FireStation_ChaseBlocked
	waitmovement LOCALID_FIRE_STATION_ADHYA
	goto_if_eq VAR_TEMP_4, 3, FireStation_ChaseCornered
	call_if_eq VAR_RESULT, 2, FireStation_ChaseDoublesBack
	releaseall
	end

FireStation_ChaseDoublesBack:
	msgbox FireStation_Text_ChaseDoublesBack, MSGBOX_DEFAULT
	return

FireStation_ChaseBlocked:
	msgbox FireStation_Text_ChaseBlocked, MSGBOX_DEFAULT
	releaseall
	end

FireStation_ChaseCornered:
	msgbox FireStation_Text_ChaseCornered, MSGBOX_DEFAULT
	releaseall
	end

FireStation_UpdateChase:
	callnative FireStation_UpdateVentTiles, TRUE
	call_if_defeated TRAINER_ADHYA, FireStation_FinishChase
	return

FireStation_FinishChase:
	@ Release the containment stall and its service door. Leave the racks alone.
	setmetatileinrange 7, 4, 8, 4, METATILE_MauvilleGym_CrewFloor, FALSE, 3
	setmetatileinrange 8, 5, 8, 5, METATILE_MauvilleGym_CrewFloor, FALSE, 3
	call FireStation_SetPoleTile
	return

FireStation_EventScript_ChaseReset::
	lockall
	goto_if_defeated TRAINER_ADHYA, FireStation_ChaseCleared
	msgbox FireStation_Text_ChaseReset, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FireStation_DispatchExit
	closemessage
	warpsilent MAP_MAUVILLE_CITY_GYM_CREW_QUARTERS, 7, 17
	waitstate
	releaseall
	end

FireStation_ChaseCleared:
	msgbox FireStation_Text_ChaseCleared, MSGBOX_DEFAULT
	releaseall
	end

FireStation_RedrawCrewQuarters:
	playse SE_SWITCH
	special DrawWholeMapView
	return

FireStation_SetPoleTile:
	setmetatile 11, 2, METATILE_MauvilleGym_FirePole, TRUE
	return

FireStation_EventScript_Ananya::
	goto_if_defeated TRAINER_ANANYA, FireStation_EventScript_AnanyaAfter
	goto_if_ne VAR_TEMP_1, 1, FireStation_EventScript_PumpClosed
	trainerbattle_single TRAINER_ANANYA, FireStation_Text_AnanyaIntro, FireStation_Text_AnanyaDefeat, FireStation_EventScript_AnanyaWon

FireStation_EventScript_AnanyaWon:
	call FireStation_UpdateCrewQuarters
	call FireStation_RedrawCrewQuarters
	msgbox FireStation_Text_AnanyaAfter, MSGBOX_DEFAULT
	releaseall
	end

FireStation_EventScript_PumpClosed:
	msgbox FireStation_Text_PumpClosed, MSGBOX_NPC
	end

FireStation_EventScript_AnanyaAfter:
	goto_if_defeated TRAINER_NIPUN, FireStation_EventScript_AnanyaAfterNipun
	msgbox FireStation_Text_AnanyaAfter, MSGBOX_NPC
	end

FireStation_EventScript_Antra::
	goto_if_not_defeated TRAINER_ANANYA, FireStation_EventScript_FindAnanya
	goto_if_defeated TRAINER_ANTRA, FireStation_EventScript_AntraAfter
	goto_if_ne VAR_TEMP_2, 1, FireStation_EventScript_AntraEvidence
FireStation_StartAntraBattle:
	trainerbattle_single TRAINER_ANTRA, FireStation_Text_AntraIntro, FireStation_Text_AntraDefeat, FireStation_EventScript_AntraWon

FireStation_EventScript_AntraWon:
	call FireStation_UpdateCrewQuarters
	call FireStation_RedrawCrewQuarters
	msgbox FireStation_Text_AntraAfter, MSGBOX_DEFAULT
	releaseall
	end

FireStation_EventScript_AntraAfter:
	goto_if_defeated TRAINER_NIPUN, FireStation_EventScript_AntraAfterNipun
	msgbox FireStation_Text_AntraAfter, MSGBOX_NPC
	end

FireStation_EventScript_Adhya::
	goto_if_not_defeated TRAINER_ANTRA, FireStation_EventScript_FindAntra
	goto_if_defeated TRAINER_ADHYA, FireStation_EventScript_AdhyaAfter
	goto_if_ne VAR_TEMP_4, 3, FireStation_ChaseFlush
	lockall
	msgbox FireStation_Text_AdhyaIntro, MSGBOX_DEFAULT
	setwildbattle SPECIES_RATICATE_ALOLA, 23, ITEM_FOCUS_SASH
	special FireStation_PrepareAdhya
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, FireStation_EventScript_AdhyaDefeated
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FireStation_EventScript_AdhyaDefeated
	releaseall
	end

FireStation_EventScript_AdhyaAfter:
	goto_if_defeated TRAINER_NIPUN, FireStation_EventScript_AdhyaAfterNipun
	msgbox FireStation_Text_AdhyaAfter, MSGBOX_NPC
	end

FireStation_EventScript_AdhyaDefeated:
	settrainerflag TRAINER_ADHYA
	msgbox FireStation_Text_AdhyaDefeat, MSGBOX_DEFAULT
	goto FireStation_EventScript_Reveal

FireStation_EventScript_FindAnanya:
	msgbox FireStation_Text_FindAnanya, MSGBOX_NPC
	end

FireStation_EventScript_FindAntra:
	msgbox FireStation_Text_FindAntra, MSGBOX_NPC
	end

FireStation_EventScript_Reveal:
	lockall
	msgbox FireStation_Text_Voice, MSGBOX_DEFAULT
	closemessage
	playse SE_SWITCH
	call FireStation_UpdateChase
	special DrawWholeMapView
	addobject LOCALID_FIRE_STATION_ANANYA
	addobject LOCALID_FIRE_STATION_ANTRA
	addobject LOCALID_FIRE_STATION_ADHYA
	applymovement LOCALID_FIRE_STATION_ANANYA, FireStation_Movement_NoticePoleUp
	applymovement LOCALID_FIRE_STATION_ANTRA, FireStation_Movement_NoticePoleRight
	applymovement LOCALID_FIRE_STATION_ADHYA, FireStation_Movement_NoticePoleRight
	waitmovement LOCALID_FIRE_STATION_ANANYA
	waitmovement LOCALID_FIRE_STATION_ANTRA
	waitmovement LOCALID_FIRE_STATION_ADHYA
	msgbox FireStation_Text_Reveal, MSGBOX_DEFAULT
	releaseall
	end

FireStation_EventScript_Descend::
	lockall
	warp MAP_MAUVILLE_CITY_GYM, 13, 9
	waitstate
	releaseall
	end

FireStation_EventScript_Pole::
	goto_if_not_defeated TRAINER_ADHYA, FireStation_EventScript_Closed
	lockall
	playse SE_FALL
	warpsilent MAP_MAUVILLE_CITY_GYM, 11, 2
	waitstate
	releaseall
	end

FireStation_EventScript_Closed:
	msgbox FireStation_Text_Closed, MSGBOX_SIGN
	end

FireStation_Movement_NoticePoleUp:
	face_up
	emote_exclamation_mark
	delay_16
	step_end

FireStation_Movement_NoticePoleRight:
	face_right
	emote_exclamation_mark
	delay_16
	step_end

FireStation_Text_AnanyaIntro:
	.string "ANANYA: Have you seen NIPUN?\n"
	.string "Let's battle while we wait.$"

FireStation_Text_AnanyaDefeat:
	.string "It's Ananya ROY, not CHADHA.$"

FireStation_Text_AnanyaAfter:
	.string "ANANYA: Head through the gap\n"
	.string "in the middle of the north wall.\p"
	.string "ANTRA's in dispatch.\p"
	.string "Her evidence is spread around\n"
	.string "the briefing room.$"

FireStation_Text_AntraIntro:
	.string "ANTRA: Before you go, I need to\n"
	.string "blow off some steam. Let's battle.$"

FireStation_Text_AntraDefeat:
	.string "Well, there goes my plan.$"

FireStation_Text_AntraAfter:
	.string "ANTRA: ADHYA ran into the drill\n"
	.string "lanes. Look for her tracks.$"

FireStation_Text_AdhyaIntro:
	.string "ADHYA: Nipun, come out! We need\n"
	.string "to talk about the baby!\p"
	.string "Oh. You're not Nipun. Hold on.\n"
	.string "Did he send you up here?$"

FireStation_Text_AdhyaDefeat:
	.string "ADHYA: This isn't over.$"

FireStation_Text_AdhyaAfter:
	.string "ADHYA: That voice came from\n"
	.string "downstairs.$"

FireStation_Text_FindAnanya:
	.string "ANTRA: Talk to ANANYA first.$"

FireStation_Text_FindAntra:
	.string "ADHYA: Talk to ANTRA first.$"

FireStation_Text_Voice:
	.string "…: 8 on a byte…\p"
	.string "You hear a voice coming from\n"
	.string "downstairs!$"

FireStation_Text_Reveal:
	.string "A locker slides aside, revealing\n"
	.string "a fire pole!$"

FireStation_Text_Closed:
	.string "The locker won't budge.$"

FireStation_Text_IntakeValve:
	.string "The intake and relief valves turn\n"
	.string "together. Green means open.$"

FireStation_Text_HoseValve:
	.string "The hose and relief valves turn\n"
	.string "together. Green means open.$"

FireStation_Text_ReliefValve:
	.string "The relief valve turns by itself.$"

FireStation_Text_PumpInstructions:
	.string "FIRE PUMP TEST\p"
	.string "Open the INTAKE and HOSE valves.\n"
	.string "Close the RELIEF valve.\p"
	.string "The relief cage opens when the\n"
	.string "intake is charged.\p"
	.string "Turn the valves, then check this\n"
	.string "panel to test the pressure.$"

FireStation_Text_PumpOpen:
	.string "Pressure steady.\n"
	.string "The training bay is open.$"

FireStation_Text_PumpClosed:
	.string "ANANYA: Get the pump up to\n"
	.string "pressure, then we can battle.$"

FireStation_Text_PromPhoto:
	.string "A framed photo from prom night.\p"
	.string "ANTRA and NIPUN pose together.\n"
	.string "Her lipstick marks are all over\l"
	.string "his cheeks. He's grinning.$"

FireStation_Text_PlaylistBoard:
	.string "A SPOTIFY screenshot on the board.\p"
	.string "The cover uses the prom photo\n"
	.string "of NIPUN and ANTRA.$"

FireStation_Text_CoffeeTV:
	.string "NIPUN has the playlist open on\n"
	.string "his phone.\p"
	.string "ANTRA throws a cup of coffee on\n"
	.string "NIPUN. He just stands there.$"

FireStation_Text_DispatchPrompt:
	.string "ANTRA: Wanna know how NIPUN did\n"
	.string "me dirty? Look around the room.\p"
	.string "Check the photo, the whiteboard\n"
	.string "and the TV.\p"
	.string "Ready to put them in order,\n"
	.string "earliest first?$"

FireStation_Text_PickProm:
	.string "Prom photo$"

FireStation_Text_PickScreenshot:
	.string "Playlist screenshot$"

FireStation_Text_PickVideo:
	.string "Coffee video$"

FireStation_Text_PickCancel:
	.string "Cancel$"

FireStation_Text_DispatchNext:
	.string "ANTRA: And after that?$"

FireStation_Text_DispatchHint:
	.string "ANTRA: Look at the cover art,\n"
	.string "then see what's on his phone\l"
	.string "in the clip.$"

FireStation_Text_AntraCoffeeReveal:
	.string "ANTRA: Why'd I throw the coffee?\n"
	.string "Turns out I was just a side piece.\p"
	.string "ADHYA found the playlist and\n"
	.string "told me everything.\p"
	.string "You can find her scurrying around\n"
	.string "up ahead.$"

FireStation_Text_ChaseInstructions:
	.string "CONTAINMENT DRILL\p"
	.string "Approach ADHYA and press A. She\n"
	.string "runs straight away until stopped.\p"
	.string "Circle the racks to change the\n"
	.string "side you approach from.\p"
	.string "The west and east levers each\n"
	.string "swap a lane shutter for one\l"
	.string "on the north containment chute.\p"
	.string "Drive her into the stall at the\n"
	.string "top of that chute. She doubles\l"
	.string "back from striped dead ends.$"

FireStation_Text_VentBlocked:
	.string "Something is in the shutter's\n"
	.string "way. It won't close.$"

FireStation_Text_ChaseBlocked:
	.string "ADHYA is backed up against a\n"
	.string "rack. Try another side.$"

FireStation_Text_ChaseDoublesBack:
	.string "ADHYA spotted the dead end\n"
	.string "and doubled back.$"

FireStation_Text_ChaseCornered:
	.string "ADHYA is cornered in the stall.\n"
	.string "Go up the chute to face her.$"

FireStation_Text_ChaseReset:
	.string "Return to the drill entrance?$"

FireStation_Text_ChaseCleared:
	.string "The containment stall is open.$"

FireStation_EventScript_BraceLocker::
	lockall
	goto_if_set FLAG_FIRE_STATION_BRACE_COLLECTED, FireStation_EventScript_BraceEmpty
	goto_if_not_defeated TRAINER_NIPUN, FireStation_EventScript_BraceLocked
	msgbox FireStation_Text_BracePassword, MSGBOX_DEFAULT
	closemessage
	special EnterCode
	waitstate
	specialvar VAR_RESULT, FireStation_CheckBracePassword
	goto_if_eq VAR_RESULT, FALSE, FireStation_EventScript_BraceWrongPassword
	giveitem ITEM_ACL_BRACE
	goto_if_eq VAR_RESULT, FALSE, FireStation_EventScript_BraceBagFull
	setflag FLAG_FIRE_STATION_BRACE_COLLECTED
	releaseall
	end

FireStation_EventScript_BraceBagFull:
	call Common_EventScript_BagIsFull
	releaseall
	end

FireStation_EventScript_BraceLocked:
	msgbox FireStation_Text_BraceLocked, MSGBOX_DEFAULT
	releaseall
	end

FireStation_EventScript_BraceWrongPassword:
	msgbox FireStation_Text_BraceWrong, MSGBOX_DEFAULT
	releaseall
	end

FireStation_EventScript_BraceEmpty:
	msgbox FireStation_Text_BraceEmpty, MSGBOX_DEFAULT
	releaseall
	end

FireStation_Text_BracePassword:
	.string "NIPUN's locker has a keypad.\n"
	.string "Enter the password.$"

FireStation_Text_BraceLocked:
	.string "NIPUN's locker is locked tight.$"

FireStation_Text_BraceWrong:
	.string "The keypad flashes red.$"

FireStation_Text_BraceEmpty:
	.string "NIPUN's locker is empty.$"

FireStation_EventScript_AnanyaAfterNipun:
	msgbox FireStation_Text_AnanyaAfterNipun, MSGBOX_NPC
	end

FireStation_Text_AnanyaAfterNipun:
	.string "ANANYA: He was a bum anyway.\p"
	.string "All that hiding and he still\n"
	.string "lost in his own gym.$"

FireStation_EventScript_AntraAfterNipun:
	msgbox FireStation_Text_AntraAfterNipun, MSGBOX_NPC
	end

FireStation_Text_AntraAfterNipun:
	.string "ANTRA: He's a bum. I'm taking\n"
	.string "him off the playlist.$"

FireStation_EventScript_AdhyaAfterNipun:
	msgbox FireStation_Text_AdhyaAfterNipun, MSGBOX_NPC
	end

FireStation_Text_AdhyaAfterNipun:
	.string "ADHYA: He's a bum anyway.\p"
	.string "I'm done chasing him through\n"
	.string "fire stations.$"
