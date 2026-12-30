RustboroCity_Gym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MonitorRoom_ArmRefresh
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MonitorRoom_OnFrame
	.byte 0

MonitorRoom_ArmRefresh:
	setvar VAR_TEMP_1, 0
	setflag FLAG_TEMP_1
	clearflag FLAG_TEMP_2
	clearflag FLAG_TEMP_3
	end

MonitorRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 0, MonitorRoom_RefreshOnLiveField
	.2byte 0

MonitorRoom_RefreshOnLiveField:
	setvar VAR_TEMP_1, 1
	specialvar VAR_RESULT, MonitorRoom_RefreshStaging
	goto_if_eq VAR_RESULT, FALSE, MonitorRoom_CheckPostConfrontation
	@ A saved player on replaced furniture recovers through a normal field warp.
	warp MAP_RUSTBORO_CITY_GYM, 9, 28
	waitstate
	end

MonitorRoom_CheckPostConfrontation:
	goto_if_defeated TRAINER_MARC, MonitorRoom_HideConfrontationCast
	end

MonitorRoom_HideConfrontationCast:
	setvar VAR_TEMP_2, 1
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_3
	removeobject LOCALID_MONITOR_OPERATOR
	removeobject LOCALID_MONITOR_PEEKO
	end

MonitorRoom_EventScript_Staging::
	@ Visual staging only: no battle, badge, dialogue or story flags.
	end

MonitorRoom_EventScript_Peeko::
	lock
	faceplayer
	playmoncry SPECIES_SLAKOTH, CRY_MODE_NORMAL
	msgbox MonitorRoom_Text_Peeko, MSGBOX_DEFAULT
	waitmoncry
	release
	end

MonitorRoom_EventScript_ScreenConfrontation::
	lockall
	goto_if_defeated TRAINER_MARC, MonitorRoom_EventScript_ScreenAfter
	setvar VAR_TEMP_2, 1
	msgbox MonitorRoom_Text_ScreenReport, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_MONITOR_OPERATOR, Common_Movement_ExclamationMark
	waitmovement LOCALID_MONITOR_OPERATOR
	applymovement LOCALID_MONITOR_OPERATOR, Common_Movement_Delay48
	waitmovement LOCALID_MONITOR_OPERATOR
	applymovement LOCALID_MONITOR_OPERATOR, Common_Movement_FacePlayer
	waitmovement LOCALID_MONITOR_OPERATOR
	trainerbattle LOCALID_MONITOR_OPERATOR, TRAINER_MARC, MonitorRoom_Text_ScreenIntro, RustboroCity_Gym_Text_MarcDefeat, MonitorRoom_EventScript_ScreenDefeated, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
	releaseall
	end

MonitorRoom_EventScript_ScreenDefeated::
	lockall
	msgbox MonitorRoom_Text_ScreenEscape, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_2
	removeobject LOCALID_MONITOR_OPERATOR
	delay 16
	fadescreen FADE_FROM_BLACK
	clearflag FLAG_TEMP_1
	addobject LOCALID_MONITOR_SULLIVAN
	playse SE_PIN
	getplayerxy VAR_TEMP_3, VAR_TEMP_4
	goto_if_gt VAR_TEMP_3, 9, MonitorRoom_EventScript_SullivanFromLeft
	applymovement LOCALID_MONITOR_SULLIVAN, MonitorRoom_Movement_SullivanEnterRight
	waitmovement LOCALID_MONITOR_SULLIVAN
	playmoncry SPECIES_SLAKOTH, CRY_MODE_NORMAL
	applymovement LOCALID_MONITOR_PEEKO, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_MONITOR_PEEKO
	waitmoncry
	msgbox MonitorRoom_Text_SullivanThanks, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MONITOR_SULLIVAN, MonitorRoom_Movement_SullivanExitRight
	waitmovement LOCALID_MONITOR_SULLIVAN
	goto MonitorRoom_EventScript_SullivanFinish

MonitorRoom_EventScript_SullivanFromLeft:
	applymovement LOCALID_MONITOR_SULLIVAN, MonitorRoom_Movement_SullivanEnterLeft
	waitmovement LOCALID_MONITOR_SULLIVAN
	playmoncry SPECIES_SLAKOTH, CRY_MODE_NORMAL
	applymovement LOCALID_MONITOR_PEEKO, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_MONITOR_PEEKO
	waitmoncry
	msgbox MonitorRoom_Text_SullivanThanks, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MONITOR_SULLIVAN, MonitorRoom_Movement_SullivanExitLeft
	waitmovement LOCALID_MONITOR_SULLIVAN
	goto MonitorRoom_EventScript_SullivanFinish

MonitorRoom_EventScript_SullivanFinish:
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_1
	setflag FLAG_TEMP_3
	removeobject LOCALID_MONITOR_SULLIVAN
	removeobject LOCALID_MONITOR_PEEKO
	delay 16
	fadescreen FADE_FROM_BLACK
	releaseall
	end

MonitorRoom_Movement_SullivanEnterRight:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	step_end

MonitorRoom_Movement_SullivanExitRight:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MonitorRoom_Movement_SullivanEnterLeft:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	step_end

MonitorRoom_Movement_SullivanExitLeft:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MonitorRoom_EventScript_ScreenAfter::
	applymovement LOCALID_MONITOR_OPERATOR, Common_Movement_FacePlayer
	waitmovement LOCALID_MONITOR_OPERATOR
	msgbox MonitorRoom_Text_ScreenAfter, MSGBOX_DEFAULT
	releaseall
	end

MonitorRoom_Text_Peeko:
	.string "PEEKO: Slaaak...! Speh!$"

MonitorRoom_Text_ScreenReport:
	.string "GRUNT: Nihaal is grounded.\p"
	.string "Sid has been paid 60.\p"
	.string "Target is heading to Dewford.$"

MonitorRoom_Text_ScreenIntro:
	.string "Hey! How long have you been\n"
	.string "standing there?!$"

MonitorRoom_Text_ScreenEscape:
	.string "You shouldn't have been here.\n"
	.string "I have to alert the council!$"

MonitorRoom_Text_SullivanThanks:
	.string "SULLIVAN: Oh, PEEKO! Thank goodness\n"
	.string "you're safe!\p"
	.string "And thank you so much for saving\n"
	.string "my PEEKO!\p"
	.string "Meet me at the port! I can take you\n"
	.string "straight to DEWFORD from there!$"

MonitorRoom_Text_ScreenAfter:
	.string "Forget what you saw on those\n"
	.string "screens!$"

@ Legacy labels below remain linked for existing demo battles/call scripts.
@ None are entry points for the monitor room's objects or coordinates.
RustboroCity_Gym_EventScript_Roxanne::
	trainerbattle_single TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxanneIntro, RustboroCity_Gym_Text_RoxanneDefeat, RustboroCity_Gym_EventScript_RoxanneDefeated, NO_MUSIC
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_Gym_EventScript_RoxanneRematch
	goto_if_unset FLAG_RECEIVED_TM_ROCK_TOMB, RustboroCity_Gym_EventScript_GiveRockTomb
	msgbox RustboroCity_Gym_Text_RoxannePostBattle, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_RoxanneDefeated::
	message RustboroCity_Gym_Text_ReceivedStoneBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox RustboroCity_Gym_Text_StoneBadgeInfoTakeThis, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_RUSTBORO_GYM
	setflag FLAG_BADGE01_GET
	setvar VAR_RUSTBORO_CITY_STATE, 1
	addvar VAR_PETALBURG_GYM_STATE, 1
	setvar VAR_0x8008, 1
	call Common_EventScript_SetGymTrainers
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	goto RustboroCity_Gym_EventScript_GiveRockTomb
	end

RustboroCity_Gym_EventScript_GiveRockTomb::
	giveitem ITEM_TM_ROCK_TOMB
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_ROCK_TOMB
	msgbox RustboroCity_Gym_Text_ExplainRockTomb, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_RoxanneRematch::
	trainerbattle_rematch_double TRAINER_ROXANNE_1, RustboroCity_Gym_Text_RoxannePreRematch, RustboroCity_Gym_Text_RoxanneRematchDefeat, RustboroCity_Gym_Text_RoxanneRematchNeedTwoMons
	msgbox RustboroCity_Gym_Text_RoxannePostRematch, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Josh::
	trainerbattle_single TRAINER_JOSH, RustboroCity_Gym_Text_JoshIntro, RustboroCity_Gym_Text_JoshDefeat
	msgbox RustboroCity_Gym_Text_JoshPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Tommy::
	trainerbattle_single TRAINER_TOMMY, RustboroCity_Gym_Text_TommyIntro, RustboroCity_Gym_Text_TommyDefeat
	msgbox RustboroCity_Gym_Text_TommyPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_Marc::
	trainerbattle_single TRAINER_MARC, RustboroCity_Gym_Text_MarcIntro, RustboroCity_Gym_Text_MarcDefeat
	msgbox RustboroCity_Gym_Text_MarcPostBattle, MSGBOX_AUTOCLOSE
	end

RustboroCity_Gym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_RUSTBORO_GYM, RustboroCity_Gym_EventScript_GymGuidePostVictory
	msgbox RustboroCity_Gym_Text_GymGuideAdvice, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_GymGuidePostVictory::
	msgbox RustboroCity_Gym_Text_GymGuidePostVictory, MSGBOX_DEFAULT
	release
	end

RustboroCity_Gym_EventScript_LeftGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, RustboroCity_Gym_EventScript_GymStatueCertified
	goto RustboroCity_Gym_EventScript_GymStatue
	end

RustboroCity_Gym_EventScript_RightGymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, RustboroCity_Gym_EventScript_GymStatueCertified
	goto RustboroCity_Gym_EventScript_GymStatue
	end

RustboroCity_Gym_EventScript_GymStatueCertified::
	msgbox RustboroCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Gym_EventScript_GymStatue::
	msgbox RustboroCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_Gym_EventScript_RegisterRoxanne::
	lockall
	pokenavcall RustboroCity_Gym_Text_RoxanneRegisterCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox RustboroCity_Gym_Text_RegisteredRoxanne, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_ROXANNE_MATCH_CALL
	clearflag FLAG_ENABLE_ROXANNE_FIRST_CALL
	releaseall
	end

RustboroCity_Gym_Text_GymGuideAdvice:
	.string "Yo, how's it going?\p"
	.string "Listen, my friend!\n"
	.string "Would you like to become the CHAMPION?\p"
	.string "I'm no TRAINER, not me, but I can\n"
	.string "sure give you winning advice.\p"
	.string "That's settled, then! We'll aim for the\n"
	.string "POKéMON CHAMPIONSHIP together!\p"
	.string "It's your job as a TRAINER to collect\n"
	.string "GYM BADGES, am I right?\p"
	.string "But GYM LEADERS aren't pushovers!\p"
	.string "And that's where I come in!\n"
	.string "I'm here to provide expert advice!\p"
	.string "SURYA, the GYM LEADER, has a team\n"
	.string "full of surprises!\p"
	.string "Bring a variety of moves to handle\n"
	.string "his different POKéMON.\p"
	.string "Come see me afterwards, if you beat\n"
	.string "the GYM LEADER.\p"
	.string "Well, go for it!$"

RustboroCity_Gym_Text_GymGuidePostVictory:
	.string "Whoa! What a breathtaking victory!\n"
	.string "My cheering must've worked!\p"
	.string "Great!\n"
	.string "Check your TRAINER CARD.\p"
	.string "The STONE BADGE you got should be\n"
	.string "properly recorded on it.\p"
	.string "In other words…\p"
	.string "You've climbed the first step on\n"
	.string "the stairs to the CHAMPIONSHIP!\p"
	.string "That's got to feel awesome!$"

RustboroCity_Gym_Text_JoshIntro:
	.string "This server room can simulate millions\n"
	.string "of battles, and I don't see a single\p"
	.string "possibility where I lose.$"

RustboroCity_Gym_Text_JoshDefeat:
	.string "What a disgrace, losing to an\n"
	.string "okshamite like you.$"

RustboroCity_Gym_Text_JoshPostBattle:
	.string "What a disgrace, losing to an okshamite\n"
	.string "like you.$"

RustboroCity_Gym_Text_TommyIntro:
	.string "Get out before I make you!$"

RustboroCity_Gym_Text_TommyDefeat:
	.string "Oh no, this is bad!$"

RustboroCity_Gym_Text_TommyPostBattle:
	.string "Oh no, this is bad!$"

RustboroCity_Gym_Text_MarcIntro:
	.string "Hey! How long have you been\n"
	.string "standing there?!$"

RustboroCity_Gym_Text_MarcDefeat:
	.string "Wait... how did you beat me?!$"

RustboroCity_Gym_Text_MarcPostBattle:
	.string "You shouldn't have been here.\n"
	.string "I have to alert the council!$"

RustboroCity_Gym_Text_RoxanneIntro:
	.string "Hey! I'm SURYA, the GYM LEADER.\p"
	.string "Meet MATCHA, DODRHEA, RIOLU,\n"
	.string "ABSOL, SERPERIOR, and DARMANITAN!\p"
	.string "Ready? Let's battle!$"

RustboroCity_Gym_Text_RoxanneDefeat:
	.string "So…\n"
	.string "I lost…\p"
	.string "It seems that I still have much more\n"
	.string "to learn…\p"
	.string "I understand.\p"
	.string "The POKéMON LEAGUE's rules state\n"
	.string "that TRAINERS are to be given this\l"
	.string "if they defeat a GYM LEADER.\p"
	.string "Please accept the official POKéMON\n"
	.string "LEAGUE STONE BADGE.$"

RustboroCity_Gym_Text_ReceivedStoneBadge:
	.string "{PLAYER} received the STONE BADGE\n"
	.string "from SURYA.$"

RustboroCity_Gym_Text_StoneBadgeInfoTakeThis:
	.string "The STONE BADGE heightens the ATTACK\n"
	.string "power of your POKéMON.\p"
	.string "It also enables them to use the HM move\n"
	.string "CUT outside of battle.\p"
	.string "Please take this with you, too.$"

RustboroCity_Gym_Text_ExplainRockTomb:
	.string "That TECHNICAL MACHINE, TM39,\n"
	.string "contains ROCK TOMB.\p"
	.string "It not only inflicts damage by dropping\n"
	.string "rocks, it also lowers SPEED.\p"
	.string "If you use a TM, it instantly teaches\n"
	.string "the move to a POKéMON.\p"
	.string "You can use a TM again and again!$"

RustboroCity_Gym_Text_RoxannePostBattle:
	.string "Since you are so strong, you should\n"
	.string "challenge other GYM LEADERS.\p"
	.string "By battling many TRAINERS, you should\n"
	.string "learn many things.$"

RustboroCity_Gym_Text_GymStatue:
	.string "RUSTBORO CITY POKéMON GYM$"

RustboroCity_Gym_Text_GymStatueCertified:
	.string "RUSTBORO CITY POKéMON GYM\p"
	.string "SURYA'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

RustboroCity_Gym_Text_RoxanneRegisterCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "ROXANNE: Oh, hello, {PLAYER}?\n"
	.string "This is ROXANNE of RUSTBORO CITY.\p"
	.string "I heard from SID that you're\n"
	.string "moving up through the ranks of\l"
	.string "TRAINERS at an incredible clip.\p"
	.string "Well, I'd rather not think that\n"
	.string "I can't beat you.\p"
	.string "I promise, I will shape up my GYM\n"
	.string "so that you may challenge us again.\p"
	.string "I hope you'll be looking forward to\n"
	.string "that occasion as much as me!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

RustboroCity_Gym_Text_RegisteredRoxanne:
	.string "Registered GYM LEADER ROXANNE\n"
	.string "in the POKéNAV.$"

RustboroCity_Gym_Text_RoxannePreRematch:
	.string "ROXANNE: I'm so glad to see you again.\n"
	.string "I'm ROXANNE, the GYM LEADER here.\p"
	.string "I'm sure we've both experienced many\n"
	.string "battles since we last met.\p"
	.string "I would like to see how much better\n"
	.string "we've become. Let us battle!$"

RustboroCity_Gym_Text_RoxanneRematchDefeat:
	.string "Grr…\n"
	.string "Again, I have lost…$"

RustboroCity_Gym_Text_RoxannePostRematch:
	.string "ROXANNE: I still have much to learn\n"
	.string "when it comes to battling POKéMON.\p"
	.string "That awareness makes me love battling\n"
	.string "all that much more!$"

RustboroCity_Gym_Text_RoxanneRematchNeedTwoMons:
	.string "ROXANNE: I'm so glad to see you again.\n"
	.string "I'm ROXANNE, the GYM LEADER here.\p"
	.string "I'm sure we've both experienced many\n"
	.string "battles since we last met.\p"
	.string "I would like to see how much better\n"
	.string "we've become…\p"
	.string "Oh, no…\n"
	.string "You only have one POKéMON with you?\p"
	.string "Please return with at least one more\n"
	.string "POKéMON.$"
