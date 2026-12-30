TeerthProjector_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TeerthProjector_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, TeerthProjector_OnResume
	.byte 0

TeerthProjector_OnTransition:
	setflag FLAG_TEERTH_HIDE_MAGNETON
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthProjector_TransitionDone
	goto_if_unset FLAG_TEERTH_ASHNA_DEFEATED, TeerthProjector_TransitionDone
	clearflag FLAG_TEERTH_HIDE_MAGNETON
TeerthProjector_TransitionDone:
	end

TeerthProjector_OnResume:
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthProjector_ResumeDone
	goto_if_unset FLAG_TEERTH_ASHNA_DEFEATED, TeerthProjector_ResumeDone
	special StartTeerthMagnemiteChallenge
TeerthProjector_ResumeDone:
	end

TeerthProjector_EventScript_Exit::
	lockall
	warp MAP_TEERTH_CINEMA, 26, 5
	waitstate
	releaseall
	end

TeerthProjector_EventScript_Ashna::
	lock
	faceplayer
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthProjector_EventScript_AshnaAfter
	goto_if_set FLAG_TEERTH_ASHNA_DEFEATED, TeerthProjector_EventScript_AshnaWarning
	goto_if_unset FLAG_TEERTH_GAME_BALL_RECEIVED, TeerthProjector_EventScript_NeedBall
	msgbox TeerthProjector_Text_AshnaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_TEERTH_PROJECTOR_ASHNA, TeerthProjector_Text_AshnaDefeat
	setflag FLAG_TEERTH_ASHNA_DEFEATED
	clearflag FLAG_TEERTH_HIDE_MAGNETON
	addobject LOCALID_TEERTH_MAGNEMITE
	msgbox TeerthProjector_Text_MagnemiteWarning, MSGBOX_DEFAULT
	special StartTeerthMagnemiteChallenge
	release
	end

TeerthProjector_EventScript_NeedBall:
	msgbox TeerthProjector_Text_NeedBall, MSGBOX_DEFAULT
	release
	end

TeerthProjector_EventScript_AshnaWarning:
	msgbox TeerthProjector_Text_MagnemiteWarning, MSGBOX_DEFAULT
	release
	end

TeerthProjector_EventScript_Magnemite::
	msgbox TeerthProjector_Text_Magnemite, MSGBOX_NPC
	end

TeerthProjector_EventScript_ScentSwitch::
	lockall
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthProjector_EventScript_SwitchDone
	goto_if_unset FLAG_TEERTH_ASHNA_DEFEATED, TeerthProjector_EventScript_SwitchInactive
	special StopTeerthMagnemiteChallenge
	msgbox TeerthProjector_Text_ScentSwitch, MSGBOX_DEFAULT
	setweather WEATHER_FOG_HORIZONTAL
	doweather
	delay 180
	setweather WEATHER_NONE
	doweather
	delay 90
	fadescreenswapbuffers FADE_TO_BLACK
	setflag FLAG_TEERTH_PROJECTOR_FIXED
	setflag FLAG_TEERTH_HIDE_MAGNETON
	removeobject LOCALID_TEERTH_MAGNEMITE
	removeobject 1
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 17, TeerthProjector_EventScript_AshnaWest
	goto_if_eq VAR_0x8004, 19, TeerthProjector_EventScript_AshnaEast
	goto_if_eq VAR_0x8005, 4, TeerthProjector_EventScript_AshnaNorth
	setobjectxyperm 1, 18, 7
	goto TeerthProjector_EventScript_RevealAshna
TeerthProjector_EventScript_AshnaWest:
	setobjectxyperm 1, 16, 5
	goto TeerthProjector_EventScript_RevealAshna
TeerthProjector_EventScript_AshnaEast:
	setobjectxyperm 1, 20, 5
	goto TeerthProjector_EventScript_RevealAshna
TeerthProjector_EventScript_AshnaNorth:
	setobjectxyperm 1, 18, 3
TeerthProjector_EventScript_RevealAshna:
	addobject 1
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox TeerthProjector_Text_Fixed, MSGBOX_DEFAULT
	call TeerthProjector_EventScript_GiveKeys
	releaseall
	end

TeerthProjector_EventScript_SwitchInactive:
	msgbox TeerthProjector_Text_SwitchInactive, MSGBOX_DEFAULT
	releaseall
	end

TeerthProjector_EventScript_SwitchDone:
	msgbox TeerthProjector_Text_SwitchDone, MSGBOX_DEFAULT
	releaseall
	end

TeerthProjector_EventScript_BeamHit::
	lockall
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 2
	special ShakeCamera
	waitstate
	msgbox TeerthProjector_Text_BeamHit, MSGBOX_DEFAULT
	fadescreen FADE_TO_WHITE
	delay 12
	warp MAP_TEERTH_CINEMA, 26, 5
	waitstate
	releaseall
	end

TeerthProjector_EventScript_AshnaAfter:
	call TeerthProjector_EventScript_GiveKeys
	release
	end

TeerthProjector_EventScript_GiveKeys:
	goto_if_set FLAG_TEERTH_CAR_KEYS_RECEIVED, TeerthProjector_EventScript_AshnaDone
	checkitem ITEM_TEERTH_CAR_KEYS
	goto_if_eq VAR_RESULT, TRUE, TeerthProjector_EventScript_AshnaHasKeys
	msgbox TeerthProjector_Text_AshnaGiveKeys, MSGBOX_DEFAULT
	giveitem ITEM_TEERTH_CAR_KEYS
	goto_if_eq VAR_RESULT, FALSE, TeerthProjector_EventScript_AshnaBagFull
TeerthProjector_EventScript_AshnaHasKeys:
	setflag FLAG_TEERTH_CAR_KEYS_RECEIVED
	msgbox TeerthProjector_Text_AshnaAfter, MSGBOX_DEFAULT
	return

TeerthProjector_EventScript_AshnaDone:
	msgbox TeerthProjector_Text_AshnaAfter, MSGBOX_DEFAULT
	return
TeerthProjector_EventScript_AshnaBagFull:
	msgbox TeerthProjector_Text_AshnaBagFull, MSGBOX_DEFAULT
	return

TeerthProjector_EventScript_Projector::
	lockall
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthProjector_EventScript_ProjectorAfter
	msgbox TeerthProjector_Text_ProjectorBroken, MSGBOX_DEFAULT
	releaseall
	end

TeerthProjector_EventScript_ProjectorAfter:
	msgbox TeerthProjector_Text_ProjectorFixed, MSGBOX_DEFAULT
	releaseall
	end

TeerthProjector_Text_AshnaIntro:
	.string "ASHNA: Now THIS should get\n"
	.string "TEERTH's attention.\p"
	.string "If he can get down and dirty with\n"
	.string "SHIVI while watching this, he'll\l"
	.string "definitely do the same with me.\p"
	.string "You want me to fix it? You'll have\n"
	.string "to beat me first!$"

TeerthProjector_Text_NeedBall:
	.string "ASHNA: Shouldn't you get TEERTH's\n"
	.string "game ball from COACH STEEB first?$"

TeerthProjector_Text_AshnaDefeat:
	.string "ASHNA: All right, you win!$"

TeerthProjector_Text_MagnemiteWarning:
	.string "ASHNA: AHHHH! My MAGNETON is\n"
	.string "losing control!\p"
	.string "Find the switch on the right side\n"
	.string "of the room to put it to sleep!\p"
	.string "Dodge its electric beams!$"

TeerthProjector_Text_Magnemite:
	.string "MAGNETON crackles with electricity!$"

TeerthProjector_Text_ScentSwitch:
	.string "{PLAYER} flips the scent switch!$"

TeerthProjector_Text_SwitchInactive:
	.string "It's a switch for a sleep-inducing\n"
	.string "scent. It doesn't need to be used.$"

TeerthProjector_Text_SwitchDone:
	.string "The scent dispenser is switched off.$"

TeerthProjector_Text_BeamHit:
	.string "The electric blast hit {PLAYER}!\p"
	.string "{PLAYER} retreats to the hallway.\n"
	.string "You can go back and try again.$"

TeerthProjector_Text_Fixed:
	.string "MAGNETON falls asleep!\p"
	.string "The projector stops looping the\n"
	.string "ANACONDA video.$"

TeerthProjector_Text_AshnaAfter:
	.string "ASHNA: I'm sorry. I don't know why\n"
	.string "I thought this would work.\p"
	.string "I don't have it in me to dominate\n"
	.string "TEERTH like his girlfriend does.$"

TeerthProjector_Text_AshnaGiveKeys:
	.string "ASHNA: Thanks for stopping MAGNETON.\n"
	.string "These are TEERTH's car keys.\p"
	.string "Please give them back to him.$"

TeerthProjector_Text_AshnaBagFull:
	.string "ASHNA: Your BAG is full. Make room,\n"
	.string "then come back for the keys.$"

TeerthProjector_Text_ProjectorBroken:
	.string "The projector rattles as ANACONDA\n"
	.string "loops yet again.\p"
	.string "ASHNA is guarding the controls.$"

TeerthProjector_Text_ProjectorFixed:
	.string "The projector is quiet. Its reel\n"
	.string "is ready to be changed.$"
