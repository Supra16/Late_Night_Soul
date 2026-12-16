TeerthPizza_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TeerthPizza_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, TeerthPizza_OnResume
	.byte 0

TeerthPizza_OnTransition:
	goto_if_set FLAG_TEERTH_STEEB_DISTRACTED, TeerthPizza_HideWorker
	goto_if_unset FLAG_TEERTH_GAME_BALL_RECEIVED, TeerthPizza_CheckAlcremie
TeerthPizza_HideWorker:
	setflag FLAG_TEERTH_HIDE_PIZZA_WORKER
TeerthPizza_CheckAlcremie:
	goto_if_unset FLAG_TEERTH_ALCREMIE_CLEARED, TeerthPizza_TransitionDone
	setobjectxyperm 3, 14, 6
TeerthPizza_TransitionDone:
	end

TeerthPizza_OnResume:
	goto_if_unset FLAG_TEERTH_PIZZA_PREPARED, TeerthPizza_ResumeDone
	setmetatile 2, 9, 0x277, TRUE
TeerthPizza_ResumeDone:
	end

TeerthPizza_EventScript_Exit::
	lockall
	warp MAP_TEERTH_PARKING, 23, 9
	waitstate
	releaseall
	end

TeerthPizza_EventScript_Steeb::
	lockall
	faceplayer
	goto_if_set FLAG_TEERTH_GAME_BALL_RECEIVED, TeerthPizza_EventScript_SteebDone
	goto_if_set FLAG_TEERTH_PIZZA_PREPARED, TeerthPizza_EventScript_SteebPizza
	goto_if_set FLAG_TEERTH_STEEB_DISTRACTED, TeerthPizza_EventScript_SteebWaiting
	goto_if_unset FLAG_TEERTH_GUMMIES_RECEIVED, TeerthPizza_EventScript_SteebNoGummies
	msgbox TeerthPizza_Text_SteebIntro, MSGBOX_DEFAULT
	msgbox TeerthPizza_Text_SmokeBreak, MSGBOX_DEFAULT
	applymovement 1, TeerthPizza_Movement_ChefLeaveFirst
	waitmovement 0
	msgbox TeerthPizza_Text_SteebShout, MSGBOX_DEFAULT
	applymovement 1, TeerthPizza_Movement_ChefLeaveRest
	waitmovement 0
	setflag FLAG_TEERTH_HIDE_PIZZA_WORKER
	removeobject 1
	setflag FLAG_TEERTH_STEEB_DISTRACTED
	msgbox TeerthPizza_Text_PlayerIdea, MSGBOX_DEFAULT
	releaseall
	end

TeerthPizza_EventScript_SteebNoGummies:
	msgbox TeerthPizza_Text_SteebNoGummies, MSGBOX_DEFAULT
	msgbox TeerthPizza_Text_DistractSteebThought, MSGBOX_DEFAULT
	releaseall
	end

TeerthPizza_EventScript_SteebWaiting:
	msgbox TeerthPizza_Text_SteebWaiting, MSGBOX_DEFAULT
	releaseall
	end

TeerthPizza_EventScript_SteebPizza:
	msgbox TeerthPizza_Text_SteebPizza, MSGBOX_DEFAULT
	setflag FLAG_TEERTH_GAME_BALL_RECEIVED
	releaseall
	end

TeerthPizza_EventScript_SteebDone:
	msgbox TeerthPizza_Text_SteebDone, MSGBOX_DEFAULT
	releaseall
	end

TeerthPizza_Movement_ChefLeaveFirst:
	walk_left
	walk_down
	walk_down
	walk_down
	step_end

TeerthPizza_Movement_ChefLeaveRest:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

TeerthPizza_EventScript_Chef::
	lock
	faceplayer
	msgbox TeerthPizza_Text_Chef, MSGBOX_DEFAULT
	release
	end

TeerthPizza_EventScript_Alcremie::
	lock
	faceplayer
	goto_if_set FLAG_TEERTH_ALCREMIE_CLEARED, TeerthPizza_EventScript_AlcremieCalm
	msgbox TeerthPizza_Text_Alcremie, MSGBOX_DEFAULT
	setwildbattle SPECIES_ALCREMIE, 20
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, TeerthPizza_EventScript_AlcremieWon
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, TeerthPizza_EventScript_AlcremieCaught
	release
	end

TeerthPizza_EventScript_AlcremieCaught:
	setflag FLAG_TEERTH_HIDE_ALCREMIE
	removeobject 3
	goto TeerthPizza_EventScript_AlcremieCleared
TeerthPizza_EventScript_AlcremieWon:
	applymovement 3, TeerthPizza_Movement_AlcremieAside
	waitmovement 0
	setobjectxyperm 3, 14, 6
TeerthPizza_EventScript_AlcremieCleared:
	setflag FLAG_TEERTH_ALCREMIE_CLEARED
	goto TeerthPizza_EventScript_PizzaSequence

TeerthPizza_Movement_AlcremieAside:
	walk_right
	face_down
	step_end

TeerthPizza_EventScript_PizzaSequence:
	msgbox TeerthPizza_Text_AddGummies, MSGBOX_DEFAULT
	setflag FLAG_TEERTH_PIZZA_PREPARED
	closemessage
	fadescreen FADE_TO_BLACK
	special LateNightEnding_HideRoom
	fadescreen FADE_FROM_BLACK
	msgbox TeerthPizza_Text_OrderUp, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	applymovement 2, TeerthPizza_Movement_SteebFaceTable
	waitmovement 0
	setmetatile 2, 9, 0x277, TRUE
	special DrawWholeMapView
	special LateNightOpening_RevealRoom
	fadescreen FADE_FROM_BLACK
	msgbox TeerthPizza_Text_SteebMumbling, MSGBOX_DEFAULT
	releaseall
	end

TeerthPizza_Movement_SteebFaceTable:
	face_left
	step_end

TeerthPizza_EventScript_AlcremieCalm:
	goto_if_unset FLAG_TEERTH_PIZZA_PREPARED, TeerthPizza_EventScript_PizzaSequence
	msgbox TeerthPizza_Text_AlcremieCalm, MSGBOX_DEFAULT
	release
	end

TeerthPizza_EventScript_Pizza::
	lockall
	goto_if_unset FLAG_TEERTH_STEEB_DISTRACTED, TeerthPizza_EventScript_PizzaInactive
	goto_if_unset FLAG_TEERTH_ALCREMIE_CLEARED, TeerthPizza_EventScript_PizzaGuarded
	goto_if_set FLAG_TEERTH_PIZZA_PREPARED, TeerthPizza_EventScript_PizzaReady
	goto TeerthPizza_EventScript_PizzaSequence

TeerthPizza_EventScript_PizzaInactive:
	msgbox TeerthPizza_Text_PizzaInactive, MSGBOX_DEFAULT
	releaseall
	end

TeerthPizza_EventScript_PizzaGuarded:
	msgbox TeerthPizza_Text_PizzaGuarded, MSGBOX_DEFAULT
	releaseall
	end

TeerthPizza_EventScript_PizzaReady:
	msgbox TeerthPizza_Text_PizzaReady, MSGBOX_DEFAULT
	releaseall
	end

TeerthPizza_Text_SteebIntro:
	.string "COACH STEEB: TEERTH wants his\n"
	.string "game ball? You've got to be kidding.\p"
	.string "It was his ONLY varsity goal, and\n"
	.string "it was in garbage time! Who cares?\p"
	.string "Tell him to stick to giving assists\n"
	.string "like an obedient little boy.\p"
	.string "I'm keeping the ball. Now leave me\n"
	.string "alone while I wait for my pizza.$"

TeerthPizza_Text_SteebWaiting:
	.string "COACH STEEB: No ball for TEERTH.\n"
	.string "Where's my pizza already?$"

TeerthPizza_Text_SteebNoGummies:
	.string "COACH STEEB: Get goin', kid.$"

TeerthPizza_Text_DistractSteebThought:
	.string "{PLAYER}: (He's not going to let me\n"
	.string "stick around like this...\p"
	.string "I need to find something to\n"
	.string "distract him.)$"

TeerthPizza_Text_SteebPizza:
	.string "COACH STEEB: You know what, Teerth\n"
	.string "was a good kid.\p"
	.string "That goal meant a lot to him.\p"
	.string "Mostly because it was the only one.\n"
	.string "You can have the ball.\p"
	.string "{PLAYER} received TEERTH's game ball!$"

TeerthPizza_Text_SteebMumbling:
	.string "COACH STEEB: Mmm... don't wanna go\n"
	.string "back to Mom's basement... not yet...$"

TeerthPizza_Text_SmokeBreak:
	.string "PIZZA WORKER: I'm going on a smoke\n"
	.string "break. I'll be back in a bit.$"

TeerthPizza_Text_SteebShout:
	.string "COACH STEEB: Hey! When is my\n"
	.string "pizza going to be ready?!$"

TeerthPizza_Text_PlayerIdea:
	.string "{PLAYER}: Here's my chance! I'll\n"
	.string "add some gummies to the pizza.$"

TeerthPizza_Text_SteebDone:
	.string "COACH STEEB: Mom's basement will\n"
	.string "still be there tomorrow... right?$"

TeerthPizza_Text_Chef:
	.string "The coach's order is in the back.\n"
	.string "ALCREMIE keeps an eye on the food.$"

TeerthPizza_Text_Alcremie:
	.string "ALCREMIE is guarding the order!\n"
	.string "It won't let you near the pizza!$"

TeerthPizza_Text_AlcremieWon:
	.string "The way to the pizza is clear.$"

TeerthPizza_Text_AlcremieCalm:
	.string "ALCREMIE is watching you carefully.$"

TeerthPizza_Text_PizzaInactive:
	.string "Several orders are being prepared.$"

TeerthPizza_Text_PizzaGuarded:
	.string "ALCREMIE is guarding STEEB's pizza.$"

TeerthPizza_Text_AddGummies:
	.string "{PLAYER} carefully melted some\n"
	.string "gummies into the pizza.$"

TeerthPizza_Text_OrderUp:
	.string "ORDER UP!$"

TeerthPizza_Text_PizzaReady:
	.string "COACH STEEB's pizza is ready.\n"
	.string "Take it to him.$"
