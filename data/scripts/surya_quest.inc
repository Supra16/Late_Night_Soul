@ Appointment quest. Persistent flags occupy 0x2A0-0x2AB, outside Teerth's range.
@ Beauty objects disappear from the cafe on recruitment and appear here.
SuryaQuest_OnTransition:
	setflag FLAG_SURYA_HIDE_MED_RIA
	setflag FLAG_SURYA_HIDE_MED_SIMI
	setflag FLAG_SURYA_HIDE_MED_STEPH
	call_if_set FLAG_SURYA_RIA_RECRUITED, SuryaQuest_ShowRia
	call_if_set FLAG_SURYA_SIMI_RECRUITED, SuryaQuest_ShowSimi
	call_if_set FLAG_SURYA_STEPH_RECRUITED, SuryaQuest_ShowSteph
	setobjectxyperm LOCALID_SURYA_MEDITATING, 8, 4
	setobjectxyperm LOCALID_SURYA_MED_RIA, 7, 6
	setobjectxyperm LOCALID_SURYA_MED_SIMI, 9, 6
	setobjectxyperm LOCALID_SURYA_MED_STEPH, 8, 7
	call_if_set FLAG_SURYA_SCENE_DONE, SuryaQuest_RestoreAfterScene
	setvar VAR_TEMP_1, 1
	call SuryaQuest_ArmViewingScene
	end

SuryaQuest_ShowRia:
	clearflag FLAG_SURYA_HIDE_MED_RIA
	return
SuryaQuest_ShowSimi:
	clearflag FLAG_SURYA_HIDE_MED_SIMI
	return
SuryaQuest_ShowSteph:
	clearflag FLAG_SURYA_HIDE_MED_STEPH
	return
SuryaQuest_RestoreAfterScene:
	setobjectxyperm LOCALID_SURYA_MEDITATING, 10, 6
	setobjectxyperm LOCALID_SURYA_MED_RIA, 6, 6
	setobjectxyperm LOCALID_SURYA_MED_SIMI, 11, 6
	return

SuryaQuest_ArmViewingScene:
	goto_if_set FLAG_SURYA_SCENE_DONE, SuryaQuest_ArmDone
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaQuest_ArmDone
	goto_if_unset FLAG_SURYA_RIA_RECRUITED, SuryaQuest_ArmDone
	goto_if_unset FLAG_SURYA_SIMI_RECRUITED, SuryaQuest_ArmDone
	goto_if_unset FLAG_SURYA_STEPH_RECRUITED, SuryaQuest_ArmDone
	setvar VAR_TEMP_1, 0
SuryaQuest_ArmDone:
	return

SuryaQuest_CheckScene::
	goto_if_set FLAG_SURYA_SCENE_DONE, SuryaQuest_DisableScene
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaQuest_DisableScene
	goto_if_unset FLAG_SURYA_RIA_RECRUITED, SuryaQuest_DisableScene
	goto_if_unset FLAG_SURYA_SIMI_RECRUITED, SuryaQuest_DisableScene
	goto_if_unset FLAG_SURYA_STEPH_RECRUITED, SuryaQuest_DisableScene
	@ Coordinate triggers wait for a step into the viewing aisle, without a
	@ per-frame field script repeatedly taking control away from movement.
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8005, 7, SuryaQuest_End
	goto_if_lt VAR_0x8004, 6, SuryaQuest_End
	goto_if_gt VAR_0x8004, 15, SuryaQuest_End

SuryaQuest_StartScene:
	setvar VAR_TEMP_1, 1
	lockall
SuryaQuest_Scene:
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_eq VAR_RESULT, 0, SuryaQuest_NoPokemon
	applymovement OBJ_EVENT_ID_PLAYER, SuryaQuest_FaceUp
	waitmovement 0
	msgbox SuryaQuest_Text_RiaAccuses, MSGBOX_DEFAULT
	msgbox SuryaQuest_Text_SimiAccuses, MSGBOX_DEFAULT
	msgbox SuryaQuest_Text_StephAccuses, MSGBOX_DEFAULT
	msgbox SuryaQuest_Text_Ellipsis, MSGBOX_DEFAULT
	closemessage
	@ Animate the actual cushion pixels, not merely a line saying it shakes.
	call SuryaQuest_ShakeCushion
	msgbox SuryaQuest_Text_Escape, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SURYA_MED_RIA, SuryaQuest_RiaStepsAside
	waitmovement 0
	applymovement LOCALID_SURYA_MED_SIMI, SuryaQuest_SimiStepsAside
	waitmovement 0
	@ Meet on the clear right-hand viewing tile, not back at the entrance.
	call SuryaQuest_PlayerMeetingPosition
	applymovement LOCALID_SURYA_MEDITATING, SuryaQuest_WalkToPlayer
	waitmovement 0
	msgbox SuryaQuest_Text_PlayerStopsHim, MSGBOX_DEFAULT
	msgbox SuryaQuest_Text_BattleIntro, MSGBOX_DEFAULT
	@ Commit before battle: losing/reloading resumes here, not the scene.
	setflag FLAG_SURYA_SCENE_DONE
	call SuryaQuest_RestoreAfterScene
	goto SuryaQuest_Battle

SuryaQuest_DisableScene:
	setvar VAR_TEMP_1, 1
	end

SuryaQuest_PlayerMeetingPosition:
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_lt VAR_0x8004, 8, SuryaQuest_PlayerFromLeft
	goto_if_eq VAR_0x8004, 9, SuryaQuest_PlayerFromNine
	goto_if_eq VAR_0x8004, 10, SuryaQuest_PlayerReady
	applymovement OBJ_EVENT_ID_PLAYER, SuryaQuest_MoveLeft
	waitmovement 0
	goto SuryaQuest_PlayerMeetingPosition
SuryaQuest_PlayerFromLeft:
	goto_if_eq VAR_0x8004, 7, SuryaQuest_PlayerAroundSteph
	applymovement OBJ_EVENT_ID_PLAYER, SuryaQuest_MoveRight
	waitmovement 0
SuryaQuest_PlayerAroundSteph:
	applymovement OBJ_EVENT_ID_PLAYER, SuryaQuest_PlayerLeftToMeeting
	waitmovement 0
	goto SuryaQuest_PlayerReady
SuryaQuest_PlayerFromNine:
	applymovement OBJ_EVENT_ID_PLAYER, SuryaQuest_MoveRight
	waitmovement 0
SuryaQuest_PlayerReady:
	applymovement OBJ_EVENT_ID_PLAYER, SuryaQuest_FaceUp
	waitmovement 0
	return

SuryaQuest_EventScript_Surya::
	lockall
	goto_if_set FLAG_SURYA_QUEST_DEFEATED, SuryaQuest_AfterVictory
	goto_if_set FLAG_SURYA_SCENE_DONE, SuryaQuest_Retry
	goto_if_unset FLAG_SURYA_APPOINTMENT_REQUESTED, SuryaQuest_RequestAppointment
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaQuest_SeeAssistant
	setflag FLAG_SURYA_FOCUS_EXCUSE
	msgbox SuryaQuest_Text_PerfectFocus, MSGBOX_DEFAULT
	releaseall
	end

SuryaQuest_RequestAppointment:
	msgbox SuryaQuest_Text_Appointment, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SURYA_MEDITATING, SuryaQuest_CheckImpression
	waitmovement 0
	msgbox SuryaQuest_Text_OneEye, MSGBOX_DEFAULT
	setflag FLAG_SURYA_APPOINTMENT_REQUESTED
	releaseall
	end
SuryaQuest_SeeAssistant:
	msgbox SuryaQuest_Text_SeeAssistant, MSGBOX_DEFAULT
	releaseall
	end
SuryaQuest_Retry:
	faceplayer
	specialvar VAR_RESULT, CountPartyAliveNonEggMons
	goto_if_eq VAR_RESULT, 0, SuryaQuest_NoPokemon
	msgbox SuryaQuest_Text_BattleIntro, MSGBOX_DEFAULT
	goto SuryaQuest_Battle

SuryaQuest_Battle:
	@ This battle starts from a coordinate cutscene, not an NPC interaction.
	@ Bind trainer A to Surya so the reveal movement never uses local ID 0.
	@ Same options as trainerbattle_no_intro, but with the real object ID.
	trainerbattle LOCALID_SURYA_MEDITATING, TRAINER_ROXANNE_1, NULL, SuryaQuest_Text_Defeat, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, TRUE, FALSE, FALSE, TRUE
	settrainerflag TRAINER_ROXANNE_1
	setflag FLAG_SURYA_QUEST_DEFEATED
	clearflag FLAG_SURYA_REMATCH_BOOKED
	msgbox SuryaQuest_Text_Growth, MSGBOX_DEFAULT
	call_if_unset FLAG_BADGE01_GET, SuryaQuest_AwardBadge
	call_if_unset FLAG_RECEIVED_TM_ROCK_TOMB, SuryaQuest_AwardTM
	msgbox SuryaQuest_Text_ScheduleRematch, MSGBOX_DEFAULT
	releaseall
	end

SuryaQuest_AwardBadge:
	message RustboroCity_Gym_Text_ReceivedStoneBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_DEFEATED_RUSTBORO_GYM
	setflag FLAG_BADGE01_GET
	setvar VAR_RUSTBORO_CITY_STATE, 1
	addvar VAR_PETALBURG_GYM_STATE, 1
	setvar VAR_0x8008, 1
	call Common_EventScript_SetGymTrainers
	call_if_eq VAR_PETALBURG_GYM_STATE, 6, Common_EventScript_ReadyPetalburgGymForBattle
	return
SuryaQuest_AwardTM:
	giveitem ITEM_TM_ROCK_TOMB
	goto_if_eq VAR_RESULT, FALSE, SuryaQuest_TMFull
	setflag FLAG_RECEIVED_TM_ROCK_TOMB
	return
SuryaQuest_TMFull:
	msgbox SuryaQuest_Text_TMFull, MSGBOX_DEFAULT
	return

SuryaQuest_AfterVictory:
	faceplayer
	call_if_unset FLAG_RECEIVED_TM_ROCK_TOMB, SuryaQuest_AwardTM
	goto_if_set FLAG_SURYA_REMATCH_BOOKED, SuryaQuest_Retry
	msgbox SuryaQuest_Text_ScheduleRematch, MSGBOX_DEFAULT
	releaseall
	end
SuryaQuest_NoPokemon:
	msgbox SuryaQuest_Text_NoPokemon, MSGBOX_DEFAULT
	releaseall
	end
SuryaQuest_End:
	end

SuryaQuest_EventScript_Assistant::
	lock
	faceplayer
	goto_if_set FLAG_SURYA_QUEST_DEFEATED, SuryaQuest_AssistantRematch
	goto_if_unset FLAG_SURYA_APPOINTMENT_REQUESTED, SuryaQuest_AssistantBefore
	goto_if_set FLAG_SURYA_FOCUS_EXCUSE, SuryaQuest_AssistantAdvice
	goto_if_set FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaQuest_AssistantBooked
	msgbox SuryaQuest_Text_EmptyCalendar, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_SURYA_APPOINTMENT_SLIP
	goto_if_eq VAR_RESULT, FALSE, SuryaQuest_SlipFull
	setflag FLAG_SURYA_APPOINTMENT_RECEIVED
SuryaQuest_AssistantBooked:
	msgbox SuryaQuest_Text_Booked, MSGBOX_DEFAULT
	release
	end
SuryaQuest_SlipFull:
	msgbox SuryaQuest_Text_SlipFull, MSGBOX_DEFAULT
	release
	end
SuryaQuest_AssistantBefore:
	msgbox SuryaQuest_Text_AssistantBefore, MSGBOX_DEFAULT
	release
	end
SuryaQuest_AssistantAdvice:
	msgbox SuryaQuest_Text_AssistantAdvice, MSGBOX_DEFAULT
	release
	end
SuryaQuest_AssistantRematch:
	msgbox SuryaQuest_Text_RematchOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SuryaQuest_AssistantDeclined
	setflag FLAG_SURYA_REMATCH_BOOKED
	msgbox SuryaQuest_Text_RematchBooked, MSGBOX_DEFAULT
SuryaQuest_AssistantDeclined:
	release
	end

SuryaQuest_EventScript_RecruitRia::
	lock
	faceplayer
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaQuest_NotRecruiting
	msgbox SuryaQuest_Text_RecruitRia, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SuryaQuest_RecruitDeclined
	setflag FLAG_SURYA_RIA_RECRUITED
	msgbox SuryaQuest_Text_GoingToRoom, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_SURYA_CAFE_RIA
	release
	end
SuryaQuest_EventScript_RecruitSimi::
	goto SuryaTryout_EventScript_Simi
SuryaQuest_EventScript_RecruitSteph::
	goto SuryaSecret_EventScript_Steph
SuryaQuest_NotRecruiting:
	msgbox SuryaQuest_Text_NotRecruiting, MSGBOX_DEFAULT
SuryaQuest_RecruitDeclined:
	release
	end

SuryaQuest_EventScript_MedRia::
	lock
	faceplayer
	msgbox SuryaQuest_Text_RiaAccuses, MSGBOX_DEFAULT
	release
	end
SuryaQuest_EventScript_MedSimi::
	lock
	faceplayer
	msgbox SuryaQuest_Text_SimiAccuses, MSGBOX_DEFAULT
	release
	end
SuryaQuest_EventScript_MedSteph::
	lock
	faceplayer
	msgbox SuryaQuest_Text_StephAccuses, MSGBOX_DEFAULT
	release
	end
SuryaQuest_EventScript_Sign::
	msgbox SuryaQuest_Text_Sign, MSGBOX_SIGN
	end

SuryaQuest_ShakeCushion:
	call SuryaQuest_CushionLeft
	delay 5
	call SuryaQuest_CushionRight
	delay 5
	call SuryaQuest_CushionLeft
	delay 5
	call SuryaQuest_CushionRight
	delay 5
	call SuryaQuest_CushionStill
	return
SuryaQuest_CushionLeft:
	setmetatile 7, 4, SURYA_CUSHION_LEFT_0, 1
	setmetatile 8, 4, SURYA_CUSHION_LEFT_1, 1
	setmetatile 9, 4, SURYA_CUSHION_LEFT_2, 1
	setmetatile 7, 5, SURYA_CUSHION_LEFT_3, 1
	setmetatile 8, 5, SURYA_CUSHION_LEFT_4, 1
	setmetatile 9, 5, SURYA_CUSHION_LEFT_5, 1
	special DrawWholeMapView
	return
SuryaQuest_CushionRight:
	setmetatile 7, 4, SURYA_CUSHION_RIGHT_0, 1
	setmetatile 8, 4, SURYA_CUSHION_RIGHT_1, 1
	setmetatile 9, 4, SURYA_CUSHION_RIGHT_2, 1
	setmetatile 7, 5, SURYA_CUSHION_RIGHT_3, 1
	setmetatile 8, 5, SURYA_CUSHION_RIGHT_4, 1
	setmetatile 9, 5, SURYA_CUSHION_RIGHT_5, 1
	special DrawWholeMapView
	return
SuryaQuest_CushionStill:
	setmetatile 7, 4, SURYA_CUSHION_STILL_0, 1
	setmetatile 8, 4, SURYA_CUSHION_STILL_1, 1
	setmetatile 9, 4, SURYA_CUSHION_STILL_2, 1
	setmetatile 7, 5, SURYA_CUSHION_STILL_3, 1
	setmetatile 8, 5, SURYA_CUSHION_STILL_4, 1
	setmetatile 9, 5, SURYA_CUSHION_STILL_5, 1
	special DrawWholeMapView
	return

SuryaQuest_MoveLeft:
	walk_left
	step_end
SuryaQuest_MoveRight:
	walk_right
	step_end
SuryaQuest_FaceUp:
	face_up
	step_end
SuryaQuest_CheckImpression:
	face_left
	delay_16
	face_down
	step_end
SuryaQuest_RiaStepsAside:
	walk_left
	face_right
	step_end
SuryaQuest_SimiStepsAside:
	walk_right
	walk_right
	face_left
	step_end
SuryaQuest_PlayerLeftToMeeting:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_down
	step_end
SuryaQuest_WalkToPlayer:
	@ Step off the platform, then stop directly above the player at (10,7).
	walk_down
	walk_down
	walk_right
	walk_right
	face_down
	step_end

SuryaQuest_Text_Appointment:
	.string "Keeping his eyes closed, SURYA\n"
	.string "answers as if deep in meditation.\p"
	.string "SURYA: Please coordinate with my\n"
	.string "assistant.\p"
	.string "Between meditation and coffee\n"
	.string "chats, my bandwidth is extremely\l"
	.string "limited.$"
SuryaQuest_Text_OneEye:
	.string "He opens one eye to check whether\n"
	.string "you're impressed.$"
SuryaQuest_Text_SeeAssistant:
	.string "SURYA: My assistant is in the cafe.\n"
	.string "I don't manage my own calendar.$"
SuryaQuest_Text_EmptyCalendar:
	.string "ASSISTANT: He's free now.\p"
	.string "Actually, he's free all week.\p"
	.string "That blocked-out afternoon?\p"
	.string "He scheduled time to update his\n"
	.string "scheduling system.$"
SuryaQuest_Text_Booked:
	.string "ASSISTANT: Here's your\n"
	.string "appointment.\p"
	.string "Take the slip to the\n"
	.string "meditation room.$"
SuryaQuest_Text_PerfectFocus:
	.string "SURYA: An appointment guarantees\n"
	.string "access, not availability.\p"
	.string "I can't battle until I've achieved\n"
	.string "perfect focus.$"
SuryaQuest_Text_AssistantBefore:
	.string "ASSISTANT: SURYA's meditating.\n"
	.string "Go through the lower-right door.\p"
	.string "Speak to him first. I'm sure he'll\n"
	.string "find a reason to send you back.$"
SuryaQuest_Text_AssistantAdvice:
	.string "ASSISTANT: He calls it inner peace,\n"
	.string "but he needs everyone else to\l"
	.string "maintain it.\p"
	.string "RIA is here in the cafe.\n"
	.string "SIMI's in the soccer room, through\l"
	.string "the cafe's lower-left door.\p"
	.string "STEPH's behind the corner\n"
	.string "bookshelf. Check for a loose book.\p"
	.string "They each have some unfinished\n"
	.string "business with him.\p"
	.string "Ask all three to join him, then\n"
	.string "return to the meditation room.$"
SuryaQuest_Text_RecruitRia:
	.string "RIA: I gave SURYA so many hints,\n"
	.string "and he did nothing!\p"
	.string "This is his final chance to prove\n"
	.string "he's not gay.\p"
	.string "You want me to go talk to him in\n"
	.string "the meditation room?$"
SuryaQuest_Text_RecruitSimi:
	.string "SIMI: I had fun leading SURYA on.\p"
	.string "It was entertaining having him\n"
	.string "wrapped around my finger.\p"
	.string "I suppose I could tease him again.\n"
	.string "Should I join him in there?$"
SuryaQuest_Text_RecruitSteph:
	.string "STEPH SANTIZO: HA! SURYA thinks he\n"
	.string "can tell everyone I wanted him\l"
	.string "to take me to prom?\p"
	.string "Then run away to his fantasies?\n"
	.string "He's gonna pay up now!\p"
	.string "Want me to come set him straight?$"
SuryaQuest_Text_GoingToRoom:
	.string "I'll see you in the\n"
	.string "meditation room.$"
SuryaQuest_Text_NotRecruiting:
	.string "You're looking for SURYA?\n"
	.string "He's in the meditation room.$"
SuryaQuest_Text_RiaAccuses:
	.string "RIA: Indecisive! I practically\n"
	.string "spelled it out for you!$"
SuryaQuest_Text_SimiAccuses:
	.string "SIMI: I did actually like you,\n"
	.string "SURYA...\p"
	.string "As a brother.$"
SuryaQuest_Text_StephAccuses:
	.string "STEPH SANTIZO: Liar! Tell them what\n"
	.string "really happened with prom!$"
SuryaQuest_Text_Ellipsis:
	.string "SURYA: ...$"
SuryaQuest_Text_Escape:
	.string "SURYA: This environment isn't\n"
	.string "controlled at ALL!\p"
	.string "I need to go to the bathroom!\n"
	.string "This is too stimulating!\p"
	.string "It feels like the airplane again!!$"
SuryaQuest_Text_PlayerStopsHim:
	.string "{PLAYER}: Enough ducking me, SURYA.\p"
	.string "There's a limit to larping, and\n"
	.string "you've already met your quota.$"
SuryaQuest_Text_BattleIntro:
	.string "SURYA: Fine. Consider this a\n"
	.string "practical demonstration of\l"
	.string "composure.$"
SuryaQuest_Text_Defeat:
	.string "My composure...\n"
	.string "Was that the problem?$"
SuryaQuest_Text_Growth:
	.string "SURYA: Perhaps I've been confusing\n"
	.string "looking centered with actually\l"
	.string "being centered.$"
SuryaQuest_Text_ScheduleRematch:
	.string "SURYA: Please schedule your rematch\n"
	.string "through my assistant.$"
SuryaQuest_Text_RematchOffer:
	.string "ASSISTANT: A rematch?\n"
	.string "Let me check...\p"
	.string "Still completely free.\n"
	.string "Shall I put you down for now?$"
SuryaQuest_Text_RematchBooked:
	.string "ASSISTANT: Booked. SURYA's waiting\n"
	.string "in the meditation room.$"
SuryaQuest_Text_NoPokemon:
	.string "Bring a healthy POKéMON first.\n"
	.string "This battle isn't going anywhere.$"
SuryaQuest_Text_SlipFull:
	.string "Your KEY ITEMS pocket is full.\n"
	.string "Make room and ask me again.$"
SuryaQuest_Text_TMFull:
	.string "SURYA: Make room in your BAG,\n"
	.string "then talk to me for your TM.$"
SuryaQuest_Text_Sign:
	.string "BY APPOINTMENT ONLY\n"
	.string "SILENCE. VISIONARY AT WORK.$"
