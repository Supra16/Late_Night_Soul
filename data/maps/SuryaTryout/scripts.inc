SuryaTryout_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SuryaTryout_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SuryaTryout_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, SuryaTryout_OnResume
	map_script MAP_SCRIPT_ON_RETURN_TO_FIELD, SuryaTryout_OnResume
	.byte 0

SuryaTryout_OnTransition:
	setvar VAR_TEMP_0, 0
	special SuryaTryout_Setup
	end

SuryaTryout_OnFrame:
	map_script_2 VAR_TEMP_0, 0, SuryaTryout_EventScript_FinishLoading
	.2byte 0
SuryaTryout_EventScript_FinishLoading:
	setvar VAR_TEMP_0, 1
	specialvar VAR_RESULT, SuryaTryout_FinishLoading
	goto_if_eq VAR_RESULT, 1, SuryaTryout_WarpToStart
	end
SuryaTryout_OnResume:
	special SuryaTryout_Resume
	end

SuryaTryout_EventScript_Simi::
	lockall
	faceplayer
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaTryout_NotReady
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaTryout_NotReady
	goto_if_set FLAG_SURYA_TRYOUT_ROUND_3, SuryaTryout_Reward
	specialvar VAR_RESULT, SuryaTryout_GetStatus
	goto_if_eq VAR_RESULT, 1, SuryaTryout_ShowRound
	goto_if_eq VAR_RESULT, 2, SuryaTryout_EndPush
	msgbox SuryaTryout_Text_Challenge, MSGBOX_DEFAULT
	goto SuryaTryout_StartOffer

SuryaTryout_EventScript_Score::
	lockall
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaTryout_NotReady
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaTryout_NotReady
	specialvar VAR_RESULT, SuryaTryout_GetStatus
	goto_if_ne VAR_RESULT, 1, SuryaTryout_StartOffer
SuryaTryout_ShowRound:
	specialvar VAR_RESULT, SuryaTryout_GetRound
	goto_if_eq VAR_RESULT, 1, SuryaTryout_RoundTwo
	goto_if_eq VAR_RESULT, 2, SuryaTryout_RoundThree
	msgbox SuryaTryout_Text_RoundOne, MSGBOX_DEFAULT
	releaseall
	end
SuryaTryout_RoundTwo:
	msgbox SuryaTryout_Text_RoundTwo, MSGBOX_DEFAULT
	releaseall
	end
SuryaTryout_RoundThree:
	msgbox SuryaTryout_Text_RoundThree, MSGBOX_DEFAULT
	releaseall
	end

SuryaTryout_EventScript_Ball::
	lockall
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaTryout_NotReady
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaTryout_NotReady
	specialvar VAR_RESULT, SuryaTryout_GetStatus
	goto_if_eq VAR_RESULT, 2, SuryaTryout_EndPush
	goto_if_ne VAR_RESULT, 1, SuryaTryout_StartOffer
	specialvar VAR_RESULT, SuryaTryout_PreparePush
	goto_if_eq VAR_RESULT, DIR_SOUTH, SuryaTryout_PushDown
	goto_if_eq VAR_RESULT, DIR_NORTH, SuryaTryout_PushUp
	goto_if_eq VAR_RESULT, DIR_WEST, SuryaTryout_PushLeft
	goto_if_eq VAR_RESULT, DIR_EAST, SuryaTryout_PushRight
	playse SE_FAILURE
	releaseall
	end
SuryaTryout_PushDown:
	applymovement LOCALID_SURYA_TRYOUT_BALL, SuryaTryout_MoveDown
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, SuryaTryout_MoveDown
	goto SuryaTryout_AfterPush
SuryaTryout_PushUp:
	applymovement LOCALID_SURYA_TRYOUT_BALL, SuryaTryout_MoveUp
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, SuryaTryout_MoveUp
	goto SuryaTryout_AfterPush
SuryaTryout_PushLeft:
	applymovement LOCALID_SURYA_TRYOUT_BALL, SuryaTryout_MoveLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, SuryaTryout_MoveLeft
	goto SuryaTryout_AfterPush
SuryaTryout_PushRight:
	applymovement LOCALID_SURYA_TRYOUT_BALL, SuryaTryout_MoveRight
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, SuryaTryout_MoveRight
SuryaTryout_AfterPush:
	waitmovement 0
	specialvar VAR_RESULT, SuryaTryout_CheckGoal
	goto_if_eq VAR_RESULT, 0, SuryaTryout_EndPush
	goto_if_eq VAR_RESULT, 3, SuryaTryout_Win
	@ Goals one and two play a chime. The same ball stays
	@ where it scored, and the clock keeps running without a message box.
	goto SuryaTryout_EndPush
SuryaTryout_EndPush:
	releaseall
	end

SuryaTryout_EventScript_Reset::
	lockall
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaTryout_NotReady
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaTryout_NotReady
	msgbox SuryaTryout_Text_Reset, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SuryaTryout_EndPush
	closemessage
	goto SuryaTryout_Restart
SuryaTryout_StartOffer:
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaTryout_NotReady
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaTryout_NotReady
	msgbox SuryaTryout_Text_Instructions, MSGBOX_DEFAULT
	msgbox SuryaTryout_Text_Start, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SuryaTryout_EndPush
	closemessage
SuryaTryout_Restart:
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaTryout_NotReady
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaTryout_NotReady
	special SuryaTryout_ResetField
SuryaTryout_WarpToStart:
	warp MAP_SURYA_TRYOUT, 8, 10
	waitstate
	end
SuryaTryout_EventScript_Timeout::
	lockall
	playse SE_FAILURE
	goto SuryaTryout_Restart
SuryaTryout_EventScript_Halfway::
	lockall
	msgbox SuryaTryout_Text_Halfway, MSGBOX_DEFAULT
	releaseall
	end

SuryaTryout_Win:
	msgbox SuryaTryout_Text_ThreeGoals, MSGBOX_DEFAULT
SuryaTryout_Reward:
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaTryout_NotReady
	goto_if_set FLAG_SURYA_SIMI_RECRUITED, SuryaTryout_AlreadyDone
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaTryout_WaitForQuest
	msgbox SuryaTryout_Text_SimiJoins, MSGBOX_DEFAULT
	setflag FLAG_SURYA_SIMI_RECRUITED
	closemessage
	removeobject LOCALID_SURYA_TRYOUT_SIMI
	releaseall
	end
SuryaTryout_WaitForQuest:
SuryaTryout_NotReady:
	msgbox SuryaTryout_Text_WaitForQuest, MSGBOX_DEFAULT
	releaseall
	end
SuryaTryout_AlreadyDone:
	msgbox SuryaTryout_Text_Done, MSGBOX_DEFAULT
	releaseall
	end
SuryaTryout_EventScript_Notes::
	msgbox SuryaTryout_Text_Notes, MSGBOX_SIGN
	end

SuryaTryout_MoveDown:
	walk_down
	step_end
SuryaTryout_MoveUp:
	walk_up
	step_end
SuryaTryout_MoveLeft:
	walk_left
	step_end
SuryaTryout_MoveRight:
	walk_right
	step_end
SuryaTryout_FaceUp:
	face_up
	step_end

SuryaTryout_Text_Challenge:
	.string "SIMI: When I met SURYA, he told me\n"
	.string "he played varsity soccer.\p"
	.string "He said he had to drop it for\n"
	.string "higher-level pursuits.\p"
	.string "Want a chance to battle him?\n"
	.string "Prove your skills on the pitch.$"
SuryaTryout_Text_Instructions:
	.string "You've got 2 minutes to score in\n"
	.string "goals 1, 2, and 3, in that order.$"
SuryaTryout_Text_Start:
	.string "Ready to start?$"
SuryaTryout_Text_RoundOne:
	.string "NEXT: GOAL 1,\n"
	.string "near the upper-right corner.$"
SuryaTryout_Text_RoundTwo:
	.string "NEXT: GOAL 2,\n"
	.string "on the left side of the pitch.$"
SuryaTryout_Text_RoundThree:
	.string "NEXT: GOAL 3,\n"
	.string "near the lower-right corner.$"
SuryaTryout_Text_Blocked:
	.string "No room to push it that way.\n"
	.string "Try another side, or use RESET.$"
SuryaTryout_Text_Reset:
	.string "Restart from goal 1 with two minutes?\n"
	.string "This attempt's goals will reset.$"
SuryaTryout_Text_ThreeGoals:
	.string "Three goals before time ran out!\n"
	.string "SIMI gives an approving nod.$"
SuryaTryout_Text_SimiJoins:
	.string "SIMI: Impressive! You might be\n"
	.string "better than SURYA.\p"
	.string "Truth is, he got dropped after\n"
	.string "freshman year.\p"
	.string "I'll go bother him for you.$"
SuryaTryout_Text_WaitForQuest:
	.string "SIMI: Talk to SURYA first.\n"
	.string "Get an appointment, then see him.\p"
	.string "Come back when he's done\n"
	.string "making excuses.$"
SuryaTryout_Text_Done:
	.string "FINAL TRYOUT CLEARED!\n"
	.string "Time trial cleared!$"
SuryaTryout_Text_Halfway:
	.string "60 seconds left!$"
SuryaTryout_Text_Notes:
	.string "SURYA'S ELITE TRAINING PLAN\p"
	.string "Step 1: Visualize scoring.\p"
	.string "Step 2: Visualize making the team.\p"
	.string "Step 3: Update LinkedIn.\p"
	.string "No actual drills are listed.$"
