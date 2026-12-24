MauvilleCity_GymCrewQuarters_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, FireStation_CrewQuarters_OnLoad
	.byte 0

FireStation_CrewQuarters_OnLoad:
	call_if_defeated TRAINER_ADHYA, FireStation_SetPoleTile
	end

FireStation_SetPoleTile:
	setmetatile 11, 2, METATILE_MauvilleGym_FirePole, TRUE
	setmetatile 13, 1, METATILE_MauvilleGym_OpenLocker, TRUE
	return

FireStation_EventScript_Ananya::
	trainerbattle_single TRAINER_ANANYA, FireStation_Text_AnanyaIntro, FireStation_Text_AnanyaDefeat
	goto_if_defeated TRAINER_NIPUN, FireStation_EventScript_AnanyaAfterNipun
	msgbox FireStation_Text_AnanyaAfter, MSGBOX_AUTOCLOSE
	end

FireStation_EventScript_Antra::
	goto_if_not_defeated TRAINER_ANANYA, FireStation_EventScript_FindAnanya
	trainerbattle_single TRAINER_ANTRA, FireStation_Text_AntraIntro, FireStation_Text_AntraDefeat
	goto_if_defeated TRAINER_NIPUN, FireStation_EventScript_AntraAfterNipun
	msgbox FireStation_Text_AntraAfter, MSGBOX_AUTOCLOSE
	end

FireStation_EventScript_Adhya::
	goto_if_not_defeated TRAINER_ANTRA, FireStation_EventScript_FindAntra
	goto_if_defeated TRAINER_ADHYA, FireStation_EventScript_AdhyaAfter
	lock
	faceplayer
	msgbox FireStation_Text_AdhyaIntro, MSGBOX_DEFAULT
	setwildbattle SPECIES_RATICATE_ALOLA, 23, ITEM_PREGNANCY_TEST
	special FireStation_PrepareAdhya
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, FireStation_EventScript_AdhyaDefeated
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FireStation_EventScript_AdhyaDefeated
	release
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
	call FireStation_SetPoleTile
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
	.string "its ananya ROY not CHADHA.$"

FireStation_Text_AnanyaAfter:
	.string "ANANYA: ANTRA's by the bunks.$"

FireStation_Text_AntraIntro:
	.string "ANTRA: NIPUN WHAT THE FUCK IS\n"
	.string "THIS SPOTIFY PLAYLIST?\p"
	.string "It was right on his profile. She\n"
	.string "made it for him and shared it!\p"
	.string "He told me there was nobody else.$"

FireStation_Text_AntraDefeat:
	.string "Well, there goes my plan.$"

FireStation_Text_AntraAfter:
	.string "ANTRA: Try ADHYA up ahead.$"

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
