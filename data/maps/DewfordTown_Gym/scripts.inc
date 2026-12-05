DewfordTown_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DewfordTown_Gym_OnTransitionLNS
	map_script MAP_SCRIPT_ON_LOAD, DewfordTown_Gym_OnLoadLNS
	.byte 0

@ Late Night Soul: once the BINOCULARS have revealed the SKY BRIDGE, rebuild it on every load.
DewfordTown_Gym_OnLoadLNS:
	call_if_set FLAG_GYM2_BRIDGE_REVEALED, DewfordTown_Gym_EventScript_DrawSkyBridge
	end

@ LUGIA always hovers off the hidden platform, in sight from the gym, until it is
@ caught or defeated. Reaching it needs the SKY BRIDGE; its Lv. 50 makes it a
@ come-back-later catch.
DewfordTown_Gym_EventScript_UpdateLugiaFlag:
	setflag FLAG_GYM2_HIDE_LUGIA
	goto_if_set FLAG_GYM2_LUGIA_GONE, Common_EventScript_NopReturn
	clearflag FLAG_GYM2_HIDE_LUGIA
	return

@ Late Night Soul: on the first visit, gate 1's XATU waits in the entrance
@ corridor. The first step past the door plays its line, then it walks to its gate.
DewfordTown_Gym_OnTransitionLNS:
	call DewfordTown_Gym_EventScript_UpdateLugiaFlag
	goto_if_set FLAG_GYM2_XATU_INTRO_DONE, DewfordTown_Gym_EventScript_NoXatuIntro
	goto_if_set FLAG_GYM2_GATE_1_OPEN, DewfordTown_Gym_EventScript_NoXatuIntro
	setobjectxyperm 2, 8, 16
	setvar VAR_TEMP_1, 1
DewfordTown_Gym_EventScript_NoXatuIntro:
	end

DewfordTown_Gym_EventScript_XatuIntro::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	turnobject 2, DIR_SOUTH
	playmoncry SPECIES_XATU, CRY_MODE_NORMAL
	msgbox DewfordTown_Gym_Text_XatuIntro, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	applymovement 2, DewfordTown_Gym_Movement_XatuToGate1
	waitmovement 0
	@ Pin it at the gate so it doesn't respawn in the corridor if it scrolls off-screen.
	setobjectxyperm 2, 13, 12
	setflag FLAG_GYM2_XATU_INTRO_DONE
	setvar VAR_TEMP_1, 0
	releaseall
	end

DewfordTown_Gym_Movement_XatuStartled:
	jump_in_place_down
	step_end

DewfordTown_Gym_Movement_XatuToGate1:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	face_up
	step_end

DewfordTown_Gym_OnTransition:
	call DewfordTown_Gym_EventScript_SetFlashLevel
	end

DewfordTown_Gym_EventScript_SetFlashLevel::
	goto_if_defeated TRAINER_BRAWLY_1, DewfordTown_Gym_EventScript_SetLightsOn
	call DewfordTown_Gym_EventScript_CountTrainersDefeated
	copyvar VAR_0x8001, VAR_0x8000
	goto_if_eq VAR_0x8000, 0, DewfordTown_Gym_EventScript_SetFlashLevel7
	goto_if_eq VAR_0x8000, 1, DewfordTown_Gym_EventScript_SetFlashLevel6
	goto_if_eq VAR_0x8000, 2, DewfordTown_Gym_EventScript_SetFlashLevel5
	goto_if_eq VAR_0x8000, 3, DewfordTown_Gym_EventScript_SetFlashLevel4
	goto_if_eq VAR_0x8000, 4, DewfordTown_Gym_EventScript_SetFlashLevel3
	goto_if_eq VAR_0x8000, 5, DewfordTown_Gym_EventScript_SetFlashLevel2
	goto DewfordTown_Gym_EventScript_SetFlashLevel1

DewfordTown_Gym_EventScript_SetLightsOn::
	setflashlevel 0
	return

@ Brightest
DewfordTown_Gym_EventScript_SetFlashLevel1::
	setflashlevel 1
	return

DewfordTown_Gym_EventScript_SetFlashLevel2::
	setflashlevel 2
	return

DewfordTown_Gym_EventScript_SetFlashLevel3::
	setflashlevel 3
	return

DewfordTown_Gym_EventScript_SetFlashLevel4::
	setflashlevel 4
	return

DewfordTown_Gym_EventScript_SetFlashLevel5::
	setflashlevel 5
	return

DewfordTown_Gym_EventScript_SetFlashLevel6::
	setflashlevel 6
	return

@ Darkest
DewfordTown_Gym_EventScript_SetFlashLevel7::
	setflashlevel 7
	return

DewfordTown_Gym_EventScript_BrightenRoom::
	call DewfordTown_Gym_EventScript_CountTrainersDefeated
	nop1
	goto_if_eq VAR_0x8000, VAR_0x8001, DewfordTown_Gym_EventScript_NoLightChange
	copyvar VAR_0x8001, VAR_0x8000
	goto_if_eq VAR_0x8000, 1, DewfordTown_Gym_EventScript_AnimateFlash1Trainer
	goto_if_eq VAR_0x8000, 2, DewfordTown_Gym_EventScript_AnimateFlash2Trainers
	goto_if_eq VAR_0x8000, 3, DewfordTown_Gym_EventScript_AnimateFlash3Trainers
	goto_if_eq VAR_0x8000, 4, DewfordTown_Gym_EventScript_AnimateFlash4Trainers
	goto_if_eq VAR_0x8000, 5, DewfordTown_Gym_EventScript_AnimateFlash5Trainers
	goto_if_eq VAR_0x8000, 6, DewfordTown_Gym_EventScript_AnimateFlash6Trainers

DewfordTown_Gym_EventScript_NoLightChange::
	return

@ NOTE: A little confusingly, a larger animateflash param value is a smaller flash radius
DewfordTown_Gym_EventScript_AnimateFlash1Trainer::
	playse SE_SWITCH
	animateflash 6
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash2Trainers::
	playse SE_SWITCH
	animateflash 5
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash3Trainers::
	playse SE_SWITCH
	animateflash 4
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash4Trainers::
	playse SE_SWITCH
	animateflash 3
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash5Trainers::
	playse SE_SWITCH
	animateflash 2
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlash6Trainers::
	playse SE_SWITCH
	animateflash 1
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_AnimateFlashFullBrightness::
	playse SE_SWITCH
	animateflash 0
	call DewfordTown_Gym_EventScript_SetFlashLevel
	return

DewfordTown_Gym_EventScript_CountTrainersDefeated::
	setvar VAR_0x8000, 0
	goto_if_not_defeated TRAINER_TAKAO, DewfordTown_Gym_EventScript_CheckJocelyn
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckJocelyn::
	goto_if_not_defeated TRAINER_JOCELYN, DewfordTown_Gym_EventScript_CheckLaura
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckLaura::
	goto_if_not_defeated TRAINER_LAURA, DewfordTown_Gym_EventScript_CheckBrenden
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckBrenden::
	goto_if_not_defeated TRAINER_BRENDEN, DewfordTown_Gym_EventScript_CheckCristian
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckCristian::
	goto_if_not_defeated TRAINER_CRISTIAN, DewfordTown_Gym_EventScript_CheckLilith
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_CheckLilith::
	goto_if_not_defeated TRAINER_LILITH, DewfordTown_Gym_EventScript_StopCountingTrainers
	addvar VAR_0x8000, 1
DewfordTown_Gym_EventScript_StopCountingTrainers::
	return

DewfordTown_Gym_EventScript_Brawly::
	trainerbattle_single TRAINER_BRAWLY_1, DewfordTown_Gym_Text_BrawlyIntro, DewfordTown_Gym_Text_BrawlyDefeat, DewfordTown_Gym_EventScript_BrawlyDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, DewfordTown_Gym_EventScript_BrawlyRematch
	goto_if_unset FLAG_RECEIVED_TM_BULK_UP, DewfordTown_Gym_EventScript_GiveBulkUp2
	goto_if_unset FLAG_GYM2_BINOCULARS_RECEIVED, DewfordTown_Gym_EventScript_GiveBinoculars2
	msgbox DewfordTown_Gym_Text_BrawlyPostBattle, MSGBOX_DEFAULT
	release
	end

DewfordTown_Gym_EventScript_BrawlyDefeated::
	@ Late Night Soul: no flash animation; the sky gym is always lit.
	msgbox DewfordTown_Gym_Text_HaveYourBadge, MSGBOX_DEFAULT
	message DewfordTown_Gym_Text_ReceivedKnuckleBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox DewfordTown_Gym_Text_KnuckleBadgeInfoTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_DEWFORD_GYM
	setflag FLAG_BADGE02_GET
	addvar VAR_PETALBURG_GYM_STATE, 1
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	setvar VAR_0x8008, 2
	call Common_EventScript_SetGymTrainers
	call DewfordTown_Gym_EventScript_GiveBulkUp
	call DewfordTown_Gym_EventScript_GiveBinoculars
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox DewfordTown_Gym_Text_RegisteredBrawly, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_BRAWLY_MATCH_CALL
	setvar VAR_ROXANNE_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_ROXANNE_FIRST_CALL
	release
	end

DewfordTown_Gym_EventScript_GiveBulkUp::
	giveitem ITEM_TM_BULK_UP
	goto_if_eq VAR_RESULT, 0, Common_EventScript_BagIsFull
	msgbox DewfordTown_Gym_Text_ExplainBulkUp, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_BULK_UP
	return

DewfordTown_Gym_EventScript_GiveBulkUp2:
	giveitem ITEM_TM_BULK_UP
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	msgbox DewfordTown_Gym_Text_ExplainBulkUp, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_TM_BULK_UP
	release
	end

@ Late Night Soul: SID's spare BINOCULARS, a key item.
DewfordTown_Gym_EventScript_GiveBinoculars::
	msgbox DewfordTown_Gym_Text_GiveBinoculars, MSGBOX_DEFAULT
	giveitem ITEM_BINOCULARS
	goto_if_eq VAR_RESULT, 0, Common_EventScript_BagIsFull
	setflag FLAG_GYM2_BINOCULARS_RECEIVED
	return

DewfordTown_Gym_EventScript_GiveBinoculars2:
	msgbox DewfordTown_Gym_Text_GiveBinoculars, MSGBOX_DEFAULT
	giveitem ITEM_BINOCULARS
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_GYM2_BINOCULARS_RECEIVED
	release
	end

DewfordTown_Gym_EventScript_BrawlyRematch::
	trainerbattle_rematch_double TRAINER_BRAWLY_1, DewfordTown_Gym_Text_BrawlyPreRematch, DewfordTown_Gym_Text_BrawlyRematchDefeat, DewfordTown_Gym_Text_BrawlyRematchNeedTwoMons
	msgbox DewfordTown_Gym_Text_BrawlyPostRematch, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_Takao::
	trainerbattle_single TRAINER_TAKAO, DewfordTown_Gym_Text_TakaoIntro, DewfordTown_Gym_Text_TakaoDefeat, DewfordTown_Gym_EventScript_TakaoBrightenRoom
	msgbox DewfordTown_Gym_Text_TakaoPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_TakaoBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Jocelyn::
	trainerbattle_single TRAINER_JOCELYN, DewfordTown_Gym_Text_JocelynIntro, DewfordTown_Gym_Text_JocelynDefeat, DewfordTown_Gym_EventScript_JocelynBrightenRoom
	msgbox DewfordTown_Gym_Text_JocelynPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_JocelynBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Laura::
	trainerbattle_single TRAINER_LAURA, DewfordTown_Gym_Text_LauraIntro, DewfordTown_Gym_Text_LauraDefeat, DewfordTown_Gym_EventScript_LauraBrightenRoom
	msgbox DewfordTown_Gym_Text_LauraPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_LauraBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Brenden::
	trainerbattle_single TRAINER_BRENDEN, DewfordTown_Gym_Text_BrendenIntro, DewfordTown_Gym_Text_BrendenDefeat, DewfordTown_Gym_EventScript_BrendenBrightenRoom
	msgbox DewfordTown_Gym_Text_BrendenPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_BrendenBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Cristian::
	trainerbattle_single TRAINER_CRISTIAN, DewfordTown_Gym_Text_CristianIntro, DewfordTown_Gym_Text_CristianDefeat, DewfordTown_Gym_EventScript_CristianBrightenRoom
	msgbox DewfordTown_Gym_Text_CristianPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_CristianBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_Lilith::
	trainerbattle_single TRAINER_LILITH, DewfordTown_Gym_Text_LilithIntro, DewfordTown_Gym_Text_LilithDefeat, DewfordTown_Gym_EventScript_LilithBrightenRoom
	msgbox DewfordTown_Gym_Text_LilithPostBattle, MSGBOX_AUTOCLOSE
	end

DewfordTown_Gym_EventScript_LilithBrightenRoom::
	call DewfordTown_Gym_EventScript_BrightenRoom
	release
	end

DewfordTown_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_DEWFORD_GYM, DewfordTown_Gym_EventScript_GymGuidePostVictory
	msgbox DewfordTown_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

DewfordTown_Gym_EventScript_GymGuidePostVictory::
	msgbox DewfordTown_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

DewfordTown_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, DewfordTown_Gym_EventScript_GymStatueCertified
	goto DewfordTown_Gym_EventScript_GymStatue
	end

DewfordTown_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE02_GET, DewfordTown_Gym_EventScript_GymStatueCertified
	goto DewfordTown_Gym_EventScript_GymStatue
	end

DewfordTown_Gym_EventScript_GymStatueCertified::
	msgbox DewfordTown_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Gym_EventScript_GymStatue::
	msgbox DewfordTown_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

DewfordTown_Gym_Text_GymGuideAdvice:
	.string "Hey, how's it going, CHAMPION-\n"
	.string "bound {PLAYER}?\p"
	.string "DEWFORD's GYM LEADER BRAWLY commands\n"
	.string "FIGHTING-type POKéMON.\p"
	.string "Going against him with NORMAL-type\n"
	.string "POKéMON is asking for trouble.\p"
	.string "FIGHTING POKéMON will lay a serious\n"
	.string "smack down on NORMAL POKéMON,\l"
	.string "so be careful!\p"
	.string "What's worse, the GYM is as dark as\n"
	.string "the ocean floor.\p"
	.string "But it will get brighter after defeating\n"
	.string "the TRAINERS in your way.\p"
	.string "Hey, okay, go for it!$"

DewfordTown_Gym_Text_GymGuidePostVictory:
	.string "Whoah! It's turned too bright in here!\p"
	.string "Your future is bright, too!$"

DewfordTown_Gym_Text_TakaoIntro:
	.string "Might is right!\n"
	.string "Come on!$"

DewfordTown_Gym_Text_TakaoDefeat:
	.string "Not enough power…$"

DewfordTown_Gym_Text_TakaoPostBattle:
	.string "Your skill overcame my strength!\n"
	.string "Your technique is commendable!$"

DewfordTown_Gym_Text_JocelynIntro:
	.string "There's no need for BRAWLY to be\n"
	.string "involved!\p"
	.string "I'll crush you!$"

DewfordTown_Gym_Text_JocelynDefeat:
	.string "But… How?\n"
	.string "How could I lose so easily?$"

DewfordTown_Gym_Text_JocelynPostBattle:
	.string "I'm not going to waste this loss.\n"
	.string "I'll use it to motivate me to train!\p"
	.string "One day I'll become a GYM LEADER…\p"
	.string "No, I'll become the POKéMON LEAGUE\n"
	.string "CHAMPION!$"

DewfordTown_Gym_Text_LauraIntro:
	.string "Don't you dare brush me off!\n"
	.string "It's not my fault if you cry!$"

DewfordTown_Gym_Text_LauraDefeat:
	.string "Waaaaaaah!\n"
	.string "I lost!$"

DewfordTown_Gym_Text_LauraPostBattle:
	.string "I battle in the dark to make my heart\n"
	.string "stronger.\p"
	.string "But because it's so dark, I can never\n"
	.string "see BRAWLY's face…$"

DewfordTown_Gym_Text_LilithIntro:
	.string "Ufufu…\n"
	.string "Are you stumbling around in the dark?$"

DewfordTown_Gym_Text_LilithDefeat:
	.string "Oh, you…\n"
	.string "I don't want to know you!$"

DewfordTown_Gym_Text_LilithPostBattle:
	.string "You deserve to stay lost and end up\n"
	.string "back at the entrance again!$"

DewfordTown_Gym_Text_BrendenIntro:
	.string "I'll show you the gumption of\n"
	.string "a sailing man!$"

DewfordTown_Gym_Text_BrendenDefeat:
	.string "How'd this happen?\n"
	.string "It's not like me to lose this way!$"

DewfordTown_Gym_Text_BrendenPostBattle:
	.string "Oh, aye! You're worthy of seeing\n"
	.string "our GYM LEADER.$"

DewfordTown_Gym_Text_CristianIntro:
	.string "If you mean to pass, it has to be\n"
	.string "through me!$"

DewfordTown_Gym_Text_CristianDefeat:
	.string "Grrrrr!\n"
	.string "Vastly overpowered!$"

DewfordTown_Gym_Text_CristianPostBattle:
	.string "You win!\n"
	.string "Go after that BADGE!$"

@ Late Night Soul: "(TBD) " marks a placeholder line nobody has written for
@ real yet, so playtesters can spot it. Replace the whole line, marker included.
DewfordTown_Gym_Text_BrawlyIntro:
	.string "SID: You made it past my XATU~!\p"
	.string "Tell you what. I'll give you the\n"
	.string "GYM BADGE for ¥1,000,000.\p"
	.string "…\p"
	.string "But based on your outfit… nvm.\n"
	.string "Let's just battle.$"

DewfordTown_Gym_Text_BrawlyDefeat:
	.string "SID: I've been PURE for 18 years.\p"
	.string "How could I lose to an in-state\n"
	.string "goon like you~?!\p"
	.string "(voice cracks)$"

DewfordTown_Gym_Text_ReceivedKnuckleBadge:
	.string "{PLAYER} received the KNUCKLE BADGE\n"
	.string "from BRAWLY.$"

DewfordTown_Gym_Text_HaveYourBadge:
	.string "SID: Have your badge.$"

DewfordTown_Gym_Text_KnuckleBadgeInfoTakeThis:
	.string "The KNUCKLE BADGE makes all POKéMON\n"
	.string "up to Level 30, even those you get in\l"
	.string "trades, obey without question.\p"
	.string "And, you'll be able to use the HM move\n"
	.string "FLASH outside of battle.\p"
	.string "If you'd like, use this TECHNICAL\n"
	.string "MACHINE, too.$"

DewfordTown_Gym_Text_GiveBinoculars:
	.string "SID: Come back when you've sold\n"
	.string "your sou… Mhm.\p"
	.string "When you've secured a place\n"
	.string "as an ELITE.\p"
	.string "Until then, stay sharp.\p"
	.string "SID handed over his\n"
	.string "PATAGONIA BINOCULARS.$"

DewfordTown_Gym_Text_ExplainBulkUp:
	.string "That TM08 contains BULK UP.\p"
	.string "It's a move that raises both ATTACK\n"
	.string "and DEFENSE stats.\p"
	.string "… … … … … …$"

DewfordTown_Gym_Text_RegisteredBrawly:
	.string "Registered GYM LEADER BRAWLY\n"
	.string "in the POKéNAV.$"

DewfordTown_Gym_Text_BrawlyPostBattle:
	.string "(TBD) SID: Keep your eyes on the sky.$"

DewfordTown_Gym_Text_GymStatue:
	.string "DEWFORD TOWN POKéMON GYM$"

DewfordTown_Gym_Text_GymStatueCertified:
	.string "DEWFORD TOWN POKéMON GYM\p"
	.string "BRAWLY'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

DewfordTown_Gym_Text_BrawlyPreRematch:
	.string "BRAWLY: A wave may draw back, but it\n"
	.string "always returns to the shore.\p"
	.string "A giant wave of a talent like you…\n"
	.string "I knew you would return!\p"
	.string "Show me how much higher\n"
	.string "you've gone!$"

DewfordTown_Gym_Text_BrawlyRematchDefeat:
	.string "Wow!\n"
	.string "Swamped again!$"

DewfordTown_Gym_Text_BrawlyPostRematch:
	.string "BRAWLY: Battling is vast and it's deep.\n"
	.string "You can't see the bottom.\l"
	.string "It's just like the sea of HOENN!$"

DewfordTown_Gym_Text_BrawlyRematchNeedTwoMons:
	.string "BRAWLY: A wave may draw back, but it\n"
	.string "always returns to the shore.\p"
	.string "A giant wave of a talent like you…\n"
	.string "I knew you would return!\p"
	.string "Oh? You only have one POKéMON\n"
	.string "that can battle.\p"
	.string "I'm sorry, but I'd like you to come back\n"
	.string "with at least two POKéMON.$"

@ ---------------------------------------------------------------- Late Night Soul: Xatu quiz gates
@ Questions come from the design doc (Sid section). A right answer sets the gate
@ flag (hiding that XATU for good), removes it, then plays the gate's event.
@ A wrong answer warps the player back to the entrance and resets the whole gym:
@ every gate closes and every gate trainer must be fought again.
@ B closes the menu without penalty.
@ Object local IDs (map.json order): 1 Sid, 2-4 XATU, 5 Kimono Girl,
@ 6 Challenger, 7 Mika (Drilbur), 8-12 sky birds, 13 LUGIA.

DewfordTown_Gym_EventScript_XatuGate1::
	lock
	msgbox DewfordTown_Gym_Text_XatuStaringAtSun, MSGBOX_DEFAULT
	closemessage
	faceplayer
	msgbox DewfordTown_Gym_Text_XatuQuestion1, MSGBOX_DEFAULT
	dynmultipush DewfordTown_Gym_Text_AnswerBlack, 0
	dynmultipush DewfordTown_Gym_Text_AnswerWhite, 1
	dynmultipush DewfordTown_Gym_Text_AnswerYellow, 3
	dynmultistack 0, 0, FALSE, 4, FALSE, 0, NULL
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, DewfordTown_Gym_EventScript_XatuCancel
	goto_if_ne VAR_RESULT, 3, DewfordTown_Gym_EventScript_XatuWrong
	setflag FLAG_GYM2_GATE_1_OPEN
	call DewfordTown_Gym_EventScript_XatuCorrect
	removeobject 2
	@ Event: Kimono Girl Caroline walks in from off-screen and battles.
	clearflag FLAG_GYM2_HIDE_KIMONO_GIRL
	addobject 5
	applymovement 5, DewfordTown_Gym_Movement_WalkRight10
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	playse SE_PIN
	applymovement 5, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox DewfordTown_Gym_Text_KimonoGirl, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_GYM2_HIDE_KIMONO_GIRL
	call DewfordTown_Gym_EventScript_CarolineBattle
	applymovement 5, DewfordTown_Gym_Movement_WalkLeft10
	waitmovement 0
	removeobject 5
	release
	end

DewfordTown_Gym_EventScript_CarolineBattle::
	@ The battle setup moves the "last talked" object, which is the XATU that
	@ just teleported away; point it at the trainer instead.
	setvar VAR_LAST_TALKED, 5
	trainerbattle_no_intro TRAINER_JOCELYN, DewfordTown_Gym_Text_CarolineDefeat
	return

DewfordTown_Gym_EventScript_XatuGate2::
	lock
	msgbox DewfordTown_Gym_Text_XatuStaringAtSun, MSGBOX_DEFAULT
	closemessage
	faceplayer
	msgbox DewfordTown_Gym_Text_XatuQuestion2, MSGBOX_DEFAULT
	dynmultipush DewfordTown_Gym_Text_Answer0, 0
	dynmultipush DewfordTown_Gym_Text_Answer5, 1
	dynmultipush DewfordTown_Gym_Text_Answer50, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, NULL
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, DewfordTown_Gym_EventScript_XatuCancel
	goto_if_ne VAR_RESULT, 1, DewfordTown_Gym_EventScript_XatuWrong
	setflag FLAG_GYM2_GATE_2_OPEN
	call DewfordTown_Gym_EventScript_XatuCorrect
	removeobject 3
	@ Event: 5/10 UPENN INDO HUZZ walks in from off-screen and battles. Each
	@ hide flag is set again before the battle, so a loss doesn't leave her
	@ standing on the cloud.
	clearflag FLAG_GYM2_HIDE_CHALLENGER
	addobject 6
	applymovement 6, DewfordTown_Gym_Movement_WalkLeft10
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	playse SE_PIN
	applymovement 6, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox DewfordTown_Gym_Text_ChallengerIntro, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_GYM2_HIDE_CHALLENGER
	call DewfordTown_Gym_EventScript_ChallengerBattle
	applymovement 6, DewfordTown_Gym_Movement_WalkRight10
	waitmovement 0
	removeobject 6
	release
	end

DewfordTown_Gym_EventScript_ChallengerBattle::
	@ The battle setup moves the "last talked" object, which is the XATU that
	@ just teleported away; point it at the trainer instead.
	setvar VAR_LAST_TALKED, 6
	trainerbattle_no_intro TRAINER_TAKAO, DewfordTown_Gym_Text_ChallengerDefeat
	return

DewfordTown_Gym_EventScript_XatuGate3::
	lock
	msgbox DewfordTown_Gym_Text_XatuStaringAtSun, MSGBOX_DEFAULT
	closemessage
	@ Gate 3 sits right under SID's platform: his voice carries down.
	msgbox DewfordTown_Gym_Text_SidSqueakEcho, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement 4, DewfordTown_Gym_Movement_XatuStartled
	waitmovement 0
	faceplayer
	msgbox DewfordTown_Gym_Text_XatuQuestion3, MSGBOX_DEFAULT
	dynmultipush DewfordTown_Gym_Text_AnswerRohan, 0
	dynmultipush DewfordTown_Gym_Text_AnswerAtharva, 1
	dynmultipush DewfordTown_Gym_Text_AnswerMika, 2
	dynmultistack 0, 0, FALSE, 3, FALSE, 0, NULL
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, DewfordTown_Gym_EventScript_XatuCancel
	goto_if_ne VAR_RESULT, 2, DewfordTown_Gym_EventScript_XatuWrong
	setflag FLAG_GYM2_GATE_3_OPEN
	call DewfordTown_Gym_EventScript_XatuCorrect
	removeobject 4
	@ Event: MIKA FREITOR (she is the Drilbur) walks in from off-screen and battles.
	clearflag FLAG_GYM2_HIDE_MIKA
	addobject 7
	applymovement 7, DewfordTown_Gym_Movement_WalkRight7
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	playse SE_PIN
	applymovement 7, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox DewfordTown_Gym_Text_Mika, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_GYM2_HIDE_MIKA
	call DewfordTown_Gym_EventScript_MikaBattle
	applymovement 7, DewfordTown_Gym_Movement_WalkLeft7
	waitmovement 0
	removeobject 7
	release
	end

DewfordTown_Gym_EventScript_MikaBattle::
	@ The battle setup moves the "last talked" object, which is the XATU that
	@ just teleported away; point it at the trainer instead.
	setvar VAR_LAST_TALKED, 7
	trainerbattle_no_intro TRAINER_LAURA, DewfordTown_Gym_Text_MikaDefeat
	return

DewfordTown_Gym_Movement_WalkRight10:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

DewfordTown_Gym_Movement_WalkLeft10:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

DewfordTown_Gym_Movement_WalkRight7:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

DewfordTown_Gym_Movement_WalkLeft7:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

DewfordTown_Gym_EventScript_XatuCorrect::
	msgbox DewfordTown_Gym_Text_XatuCorrect, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TELEPORT
	return

DewfordTown_Gym_EventScript_XatuWrong::
	msgbox DewfordTown_Gym_Text_XatuWrong, MSGBOX_DEFAULT
	closemessage
	@ Full reset: every XATU comes back and every gate trainer must be fought again.
	clearflag FLAG_GYM2_GATE_1_OPEN
	clearflag FLAG_GYM2_GATE_2_OPEN
	clearflag FLAG_GYM2_GATE_3_OPEN
	setflag FLAG_GYM2_HIDE_KIMONO_GIRL
	setflag FLAG_GYM2_HIDE_CHALLENGER
	setflag FLAG_GYM2_HIDE_MIKA
	cleartrainerflag TRAINER_JOCELYN
	cleartrainerflag TRAINER_TAKAO
	cleartrainerflag TRAINER_LAURA
	playse SE_WARP_IN
	warp MAP_DEWFORD_TOWN_GYM, 7, 20
	waitstate
	release
	end

DewfordTown_Gym_EventScript_XatuCancel::
	release
	end

DewfordTown_Gym_Text_XatuQuestion1:
	.string "The XATU's eyes glow…\p"
	.string "What flavor does SID like the most?$"

DewfordTown_Gym_Text_XatuQuestion2:
	.string "The XATU's eyes glow…\p"
	.string "How many guys did SID's UPENN\n"
	.string "HUZZ make out with?$"

DewfordTown_Gym_Text_XatuQuestion3:
	.string "The XATU is thinking hard…\p"
	.string "……\p"
	.string "The XATU's eyes glow…\p"
	.string "Who does SID like ruminating\n"
	.string "with the most?$"

@ Like real XATU, the gate XATU stand still staring at the sun (they face away
@ from the player) and only turn around once talked to.
DewfordTown_Gym_Text_XatuStaringAtSun:
	.string "The XATU is staring at the sun.\n"
	.string "It doesn't notice you.\p"
	.string "…\p"
	.string "It slowly turns around.$"

DewfordTown_Gym_Text_SidSqueakEcho:
	.string "(TBD) SID (from above): Ooh, is\n"
	.string "someone at the last gate~?!\p"
	.string "The XATU covers its ears!$"

DewfordTown_Gym_Text_XatuIntro:
	.string "... only one in a krillion answers\n"
	.string "may pass.$"

DewfordTown_Gym_Text_XatuCorrect:
	.string "Correct! The XATU teleports away.$"

DewfordTown_Gym_Text_XatuWrong:
	.string "Wrong! The XATU sends you back\n"
	.string "to the bottom of the clouds!\p"
	.string "Come back when you can average\n"
	.string "a 400 krillion.$"

DewfordTown_Gym_Text_KimonoGirl:
	.string "CAROLINE: I'm SID's\n"
	.string "Chinese ting hehe$"

DewfordTown_Gym_Text_ChallengerIntro:
	.string "(TBD) INDO HUZZ: Five?!\n"
	.string "Battle me!$"

DewfordTown_Gym_Text_ChallengerDefeat:
	.string "(TBD) INDO HUZZ: Fine…$"

DewfordTown_Gym_Text_Mika:
	.string "(TBD) I'm MIKA FREITOR!\p"
	.string "SID likes ruminating with me most,\n"
	.string "and I'll dig right through you!$"

DewfordTown_Gym_Text_MikaDefeat:
	.string "(TBD) MIKA FREITOR: Back underground\n"
	.string "I go…$"

DewfordTown_Gym_Text_CarolineDefeat:
	.string "(TBD) CAROLINE: Hehe… SID will\n"
	.string "hear about this!$"

DewfordTown_Gym_Text_AnswerBlack:
	.string "BLACK$"
DewfordTown_Gym_Text_AnswerWhite:
	.string "WHITE$"
DewfordTown_Gym_Text_AnswerYellow:
	.string "YELLOW$"
DewfordTown_Gym_Text_Answer0:
	.string "0$"
DewfordTown_Gym_Text_Answer5:
	.string "5$"
DewfordTown_Gym_Text_Answer50:
	.string "50$"
DewfordTown_Gym_Text_AnswerRohan:
	.string "ROHAN ATHREYA$"
DewfordTown_Gym_Text_AnswerAtharva:
	.string "ATHARVA KULKARNI$"
DewfordTown_Gym_Text_AnswerMika:
	.string "MIKA FREITOR$"

@ ---------------------------------------------------------------- BINOCULARS / SKY BRIDGE / LUGIA

@ Using the BINOCULARS in this gym (see ItemUseOutOfBattle_Binoculars). The first use
@ reveals a SKY BRIDGE off the cloud path below the gym's last gate. It leads to a
@ platform that is void until then. The reveal is permanent (FLAG_GYM2_BRIDGE_REVEALED
@ redraws it on every map load).
DewfordTown_Gym_EventScript_UseBinoculars::
	lockall
	msgbox DewfordTown_Gym_Text_LookedThroughBinoculars, MSGBOX_DEFAULT
	goto_if_set FLAG_GYM2_BRIDGE_REVEALED, DewfordTown_Gym_EventScript_BinocularsNothingNew
	closemessage
	delay 20
	playse SE_PIN
	call DewfordTown_Gym_EventScript_DrawSkyBridge
	special DrawWholeMapView
	setflag FLAG_GYM2_BRIDGE_REVEALED
	msgbox DewfordTown_Gym_Text_FoundSkyBridge, MSGBOX_DEFAULT
DewfordTown_Gym_EventScript_BinocularsDone::
	releaseall
	end

DewfordTown_Gym_EventScript_BinocularsNothingNew::
	msgbox DewfordTown_Gym_Text_NothingNewInView, MSGBOX_DEFAULT
	releaseall
	end

@ Bridge: (12,15)-(12,16). Platform: floor (10,17)-(14,19), front edge (10,20)-(14,20).
@ 0x202 is the cloud floor and 0x203 the blocked cloud edge, copied from the existing rows.
DewfordTown_Gym_EventScript_DrawSkyBridge::
	setmetatile 12, 15, 0x202, FALSE
	setmetatile 12, 16, 0x202, FALSE
	setmetatileinrange 10, 17, 14, 19, 0x202, FALSE
	setmetatileinrange 10, 20, 14, 20, 0x203, TRUE
	return

@ LUGIA hovers over the sky tile (15,16), diagonal to the platform corner (14,17).
@ Stepping on that corner makes it swoop to (14,16), next to the player.
DewfordTown_Gym_EventScript_LugiaTrigger::
	goto_if_set FLAG_GYM2_HIDE_LUGIA, DewfordTown_Gym_EventScript_NoLugia
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	playse SE_THUNDERSTORM_STOP
	applymovement 13, DewfordTown_Gym_Movement_LugiaSwoop
	waitmovement 0
	waitse
	playmoncry SPECIES_LUGIA, CRY_MODE_ENCOUNTER
	waitmoncry
	delay 20
	setvar VAR_LAST_TALKED, 13
	seteventmon SPECIES_LUGIA, 50
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, DewfordTown_Gym_EventScript_DefeatedLugia
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, DewfordTown_Gym_EventScript_RanFromLugia
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, DewfordTown_Gym_EventScript_RanFromLugia
	@ Caught.
	setflag FLAG_GYM2_LUGIA_GONE
	setflag FLAG_GYM2_HIDE_LUGIA
	removeobject 13
	releaseall
	end

DewfordTown_Gym_EventScript_NoLugia::
	end

DewfordTown_Gym_EventScript_DefeatedLugia::
	setflag FLAG_GYM2_LUGIA_GONE
	setflag FLAG_GYM2_HIDE_LUGIA
	setvar VAR_0x8004, SPECIES_LUGIA
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject 13
	fadescreenswapbuffers FADE_FROM_BLACK
	bufferspeciesname STR_VAR_1, VAR_0x8004
	msgbox gText_LegendaryFlewAway, MSGBOX_DEFAULT
	releaseall
	end

@ It can be fought again: back to its hover spot.
DewfordTown_Gym_EventScript_RanFromLugia::
	setobjectxyperm 13, 15, 16
	setobjectxy 13, 15, 16
	turnobject 13, DIR_WEST
	releaseall
	end

DewfordTown_Gym_Movement_LugiaSwoop:
	walk_fast_left
	face_down
	step_end

DewfordTown_Gym_Text_LookedThroughBinoculars:
	.string "{PLAYER} looked through the\n"
	.string "BINOCULARS…$"

DewfordTown_Gym_Text_FoundSkyBridge:
	.string "A hidden SKY BRIDGE appeared in\n"
	.string "the clouds!$"

DewfordTown_Gym_Text_NothingNewInView:
	.string "There's nothing new in view.$"
