SuryaSecret_CafeLoad:
	call_if_set FLAG_SURYA_BOOKSHELF_OPEN, SuryaSecret_OpenBookcase
	end
SuryaSecret_OpenBookcase:
	setmetatile 1, 1, SURYA_BOOKSHELF_OPEN_0, 1
	setmetatile 2, 1, SURYA_BOOKSHELF_OPEN_1, 1
	setmetatile 1, 2, SURYA_BOOKSHELF_OPEN_2, 1
	setmetatile 2, 2, SURYA_BOOKSHELF_OPEN_3, 1
	setmetatile 1, 3, SURYA_BOOKSHELF_OPEN_4, 1
	setmetatile 2, 3, SURYA_BOOKSHELF_OPEN_5, 1
	setmetatile 1, 4, SURYA_BOOKSHELF_OPEN_6, 1
	setmetatile 2, 4, SURYA_BOOKSHELF_OPEN_7, 0
	return

SuryaSecret_EventScript_Bookshelf::
	lockall
	goto_if_set FLAG_SURYA_BOOKSHELF_OPEN, SuryaSecret_Enter
	msgbox SuryaSecret_Text_LooseBook, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SuryaSecret_End
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_SURYA_BOOKSHELF_OPEN
	call SuryaSecret_OpenBookcase
	special DrawWholeMapView
	fadescreen FADE_FROM_BLACK
	msgbox SuryaSecret_Text_Reveal, MSGBOX_DEFAULT
	releaseall
	end
SuryaSecret_Enter:
	warp MAP_SURYA_CALENDAR, 4, 14
	waitstate
	end

SuryaSecret_OnLoad:
	special SuryaSecret_Load
	end
SuryaSecret_OnTransition:
	setvar VAR_TEMP_0, 0
	special SuryaSecret_Setup
	end
SuryaSecret_OnFrame:
	map_script_2 VAR_TEMP_0, 0, SuryaSecret_StartPartner
	.2byte 0
SuryaSecret_StartPartner:
	setvar VAR_TEMP_0, 1
	specialvar VAR_RESULT, SuryaSecret_Start
	goto_if_eq VAR_RESULT, 1, SuryaSecret_RecoverOldSave
	end
SuryaSecret_OnResume:
	@ Resume runs before object sprites have been rebuilt. Defer initialization
	@ to the one-shot frame script; never allocate sprites against stale IDs.
	setvar VAR_TEMP_0, 0
	end
SuryaSecret_RecoverOldSave:
	warp MAP_SURYA_CALENDAR, 4, 14
	waitstate
	end

SuryaSecret_EventScript_Nihaal::
	lockall
	faceplayer
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaSecret_NotReady
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaSecret_NotReady
	goto_if_set FLAG_SURYA_NIHAAL_INTRO, SuryaSecret_Command
	msgbox SuryaSecret_Text_NihaalIntro, MSGBOX_DEFAULT
	msgbox SuryaSecret_Text_Instructions, MSGBOX_DEFAULT
	setflag FLAG_SURYA_NIHAAL_INTRO
SuryaSecret_Command:
	message SuryaSecret_Text_Command
	waitmessage
	multichoice 19, 0, MULTI_SURYA_FOLLOW_WAIT, FALSE
	goto_if_eq VAR_RESULT, 0, SuryaSecret_FollowCommand
	goto_if_eq VAR_RESULT, 1, SuryaSecret_WaitCommand
	goto SuryaSecret_End
SuryaSecret_FollowCommand:
	special SuryaSecret_Follow
	msgbox SuryaSecret_Text_Follow, MSGBOX_DEFAULT
	releaseall
	end
SuryaSecret_WaitCommand:
	special SuryaSecret_Wait
	msgbox SuryaSecret_Text_Wait, MSGBOX_DEFAULT
	releaseall
	end

SuryaSecret_EventScript_GateOpened::
	lockall
	specialvar VAR_RESULT, SuryaSecret_GateNotice
	goto_if_eq VAR_RESULT, 3, SuryaSecret_FinalGateNotice
	msgbox SuryaSecret_Text_FirstGate, MSGBOX_DEFAULT
	releaseall
	end
SuryaSecret_FinalGateNotice:
	msgbox SuryaSecret_Text_FinalGate, MSGBOX_DEFAULT
	releaseall
	end

SuryaSecret_EventScript_FinalRoomHint::
	lockall
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaSecret_End
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaSecret_End
	goto_if_unset FLAG_SURYA_CALENDAR_GATE_2, SuryaSecret_End
	goto_if_set FLAG_SURYA_CALENDAR_GATE_3, SuryaSecret_End
	goto_if_set FLAG_SURYA_CALENDAR_OBTAINED, SuryaSecret_End
	goto_if_set FLAG_SURYA_CALENDAR_FINAL_HINT, SuryaSecret_End
	setflag FLAG_SURYA_CALENDAR_FINAL_HINT
	msgbox SuryaSecret_Text_FinalRoomHint, MSGBOX_DEFAULT
	releaseall
	end

SuryaSecret_EventScript_ShortcutLever::
	lockall
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaSecret_NotReady
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaSecret_NotReady
	specialvar VAR_RESULT, SuryaSecret_UnlockShortcut
	goto_if_eq VAR_RESULT, FALSE, SuryaSecret_End
	msgbox SuryaSecret_Text_SecondGate, MSGBOX_DEFAULT
	releaseall
	end

SuryaSecret_EventScript_Crate::
	lockall
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaSecret_NotReady
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaSecret_NotReady
	specialvar VAR_RESULT, SuryaSecret_PrepareCratePush
	goto_if_eq VAR_RESULT, DIR_SOUTH, SuryaSecret_CrateDown
	goto_if_eq VAR_RESULT, DIR_NORTH, SuryaSecret_CrateUp
	goto_if_eq VAR_RESULT, DIR_WEST, SuryaSecret_CrateLeft
	goto_if_eq VAR_RESULT, DIR_EAST, SuryaSecret_CrateRight
	playse SE_FAILURE
	msgbox SuryaSecret_Text_CrateHint, MSGBOX_DEFAULT
	releaseall
	end
SuryaSecret_CrateDown:
	applymovement LOCALID_SURYA_SECRET_CRATE, SuryaSecret_MoveDown
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, SuryaSecret_MoveDown
	goto SuryaSecret_AfterCratePush
SuryaSecret_CrateUp:
	applymovement LOCALID_SURYA_SECRET_CRATE, SuryaSecret_MoveUp
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, SuryaSecret_MoveUp
	goto SuryaSecret_AfterCratePush
SuryaSecret_CrateLeft:
	applymovement LOCALID_SURYA_SECRET_CRATE, SuryaSecret_MoveLeft
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, SuryaSecret_MoveLeft
	goto SuryaSecret_AfterCratePush
SuryaSecret_CrateRight:
	applymovement LOCALID_SURYA_SECRET_CRATE, SuryaSecret_MoveRight
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, SuryaSecret_MoveRight
SuryaSecret_AfterCratePush:
	waitmovement 0
	special SuryaSecret_SaveCrate
	releaseall
	end
SuryaSecret_MoveDown:
	walk_down
	step_end
SuryaSecret_MoveUp:
	walk_up
	step_end
SuryaSecret_MoveLeft:
	walk_left
	step_end
SuryaSecret_MoveRight:
	walk_right
	step_end

SuryaSecret_EventScript_Calendar::
	lockall
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaSecret_NotReady
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaSecret_NotReady
	goto_if_set FLAG_SURYA_CALENDAR_OBTAINED, SuryaSecret_HaveCalendar
	goto_if_unset FLAG_SURYA_CALENDAR_GATE_3, SuryaSecret_CalendarLocked
	msgbox SuryaSecret_Text_Calendar, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_SURYA_SHARED_CALENDAR
	goto_if_eq VAR_RESULT, FALSE, SuryaSecret_BagFull
	setflag FLAG_SURYA_CALENDAR_OBTAINED
	msgbox SuryaSecret_Text_ShowSteph, MSGBOX_DEFAULT
	releaseall
	end
SuryaSecret_HaveCalendar:
	msgbox SuryaSecret_Text_ShowSteph, MSGBOX_DEFAULT
	releaseall
	end
SuryaSecret_CalendarLocked:
	msgbox SuryaSecret_Text_Locked, MSGBOX_DEFAULT
	releaseall
	end
SuryaSecret_BagFull:
	msgbox SuryaSecret_Text_BagFull, MSGBOX_DEFAULT
	releaseall
	end

SuryaSecret_EventScript_Steph::
	lockall
	faceplayer
	goto_if_unset FLAG_SURYA_CALENDAR_OBTAINED, SuryaSecret_NeedEvidence
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaSecret_WaitForQuest
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaSecret_WaitForQuest
	msgbox SuryaSecret_Text_StephEvidence, MSGBOX_DEFAULT
	setflag FLAG_SURYA_STEPH_RECRUITED
	closemessage
	removeobject LOCALID_SURYA_SECRET_STEPH
	releaseall
	end
SuryaSecret_NeedEvidence:
	msgbox SuryaSecret_Text_StephIntro, MSGBOX_DEFAULT
	releaseall
	end
SuryaSecret_WaitForQuest:
	msgbox SuryaSecret_Text_WaitForQuest, MSGBOX_DEFAULT
	releaseall
	end
SuryaSecret_EventScript_Instructions::
	msgbox SuryaSecret_Text_Instructions, MSGBOX_SIGN
	end
SuryaSecret_EventScript_RedPlateInfo::
	msgbox SuryaSecret_Text_RedPlateInfo, MSGBOX_SIGN
	end
SuryaSecret_EventScript_BluePlateInfo::
	msgbox SuryaSecret_Text_BluePlateInfo, MSGBOX_SIGN
	end
SuryaSecret_EventScript_CratePlateInfo::
	msgbox SuryaSecret_Text_GoldPlateInfo, MSGBOX_SIGN
	end
SuryaSecret_EventScript_GoldPlateInfo::
	msgbox SuryaSecret_Text_GoldPlateInfo, MSGBOX_SIGN
	end
SuryaSecret_EventScript_Reset::
	lockall
	goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED, SuryaSecret_NotReady
	goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaSecret_NotReady
	msgbox SuryaSecret_Text_Reset, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SuryaSecret_End
	closemessage
	special SuryaSecret_PrepareReset
	goto_if_set FLAG_SURYA_CALENDAR_GATE_2, SuryaSecret_ResetFinalRoom
	warp MAP_SURYA_CALENDAR, 4, 14
	waitstate
	end
SuryaSecret_ResetFinalRoom:
	warp MAP_SURYA_CALENDAR, 25, 13
	waitstate
	end
SuryaSecret_NotReady:
	msgbox SuryaSecret_Text_NotReady, MSGBOX_DEFAULT
	releaseall
	end
SuryaSecret_End:
	closemessage
	releaseall
	end

SuryaSecret_Text_LooseBook:
	.string "A book is almost falling out of\n"
	.string "the shelf. Push it back in?$"
SuryaSecret_Text_Reveal:
	.string "Woah, a secret room opened!$"
SuryaSecret_Text_NihaalIntro:
	.string "NIHAAL: I've heard the rumors\n"
	.string "about my husband, SURYA.\p"
	.string "I'm jealous, okay? But I refuse\n"
	.string "to believe he's cheating on me.\p"
	.string "Help me find our shared calendar.\n"
	.string "I want to prove those rumors wrong.$"
SuryaSecret_Text_Instructions:
	.string "Work with NIHAAL to activate the\n"
	.string "pressure plates and reach the calendar.$"
SuryaSecret_Text_Command:
	.string "NIHAAL: Following or waiting?$"
SuryaSecret_Text_Follow:
	.string "NIHAAL: Lead the way.\n"
	.string "We're clearing my husband's name.$"
SuryaSecret_Text_Wait:
	.string "NIHAAL: I'll stay right here.\n"
	.string "This is not a trial separation.$"
SuryaSecret_Text_FirstGate:
	.string "Both red plates click!\n"
	.string "The first shortcut stays open.$"
SuryaSecret_Text_SecondGate:
	.string "The blue lever clicks!\n"
	.string "A permanent shortcut opens.\p"
	.string "Go back for NIHAAL. Bring him\n"
	.string "through the east door with you.$"
SuryaSecret_Text_FinalRoomHint:
	.string "NIHAAL: Three plates? We'll need\n"
	.string "something else here for the third.$"
SuryaSecret_Text_FinalGate:
	.string "Crate, NIHAAL, and you: all set!\n"
	.string "The calendar alcove stays open.$"
SuryaSecret_Text_CrateHint:
	.string "No room to push it that way.$"
SuryaSecret_Text_RedPlateInfo:
	.string "RED PRESSURE PLATE\n"
	.string "It's linked to the other red plate.$"
SuryaSecret_Text_BluePlateInfo:
	.string "BLUE PRESSURE PLATE\n"
	.string "It's linked to the bridge mechanism.$"
SuryaSecret_Text_GoldPlateInfo:
	.string "Three linked pressure plates.\n"
	.string "They all respond to weight.$"
SuryaSecret_Text_Calendar:
	.string "SURYA AND NIHAAL'S SHARED CALENDAR\p"
	.string "PROM NIGHT:\n"
	.string "Strategic solitude.\p"
	.string "The entire evening is blocked out.\n"
	.string "STEPH will want to see this.$"
SuryaSecret_Text_ShowSteph:
	.string "Take the shared calendar to STEPH\n"
	.string "by the study entrance.$"
SuryaSecret_Text_Locked:
	.string "The calendar needs three switches:\n"
	.string "crate, NIHAAL, and you together.$"
SuryaSecret_Text_BagFull:
	.string "Your KEY ITEMS pocket is full.\n"
	.string "Make room and check the calendar.$"
SuryaSecret_Text_StephIntro:
	.string "STEPH SANTIZO: I've heard the\n"
	.string "rumors SURYA's been spreading.\p"
	.string "He claims I wanted him to take\n"
	.string "me to prom.\p"
	.string "I snuck in here to find evidence\n"
	.string "that proves him wrong.\p"
	.string "His shared calendar is in here.\n"
	.string "NIHAAL can help us reach it.$"
SuryaSecret_Text_StephEvidence:
	.string "STEPH SANTIZO: Strategic solitude?\n"
	.string "On prom night?!\p"
	.string "Perfect. Now I have the evidence.\n"
	.string "I'll confront him myself.\p"
	.string "See you in the meditation room.$"
SuryaSecret_Text_WaitForQuest:
	.string "STEPH: Get your appointment, then\n"
	.string "speak to SURYA again.\p"
	.string "I'll be here when he starts\n"
	.string "making excuses.$"
SuryaSecret_Text_NotReady:
	.string "You'll need to speak with SURYA\n"
	.string "about your appointment first.\p"
	.string "Come back after he tells you\n"
	.string "why he can't battle.$"
SuryaSecret_Text_Reset:
	.string "Recall NIHAAL and reset the crate?\n"
	.string "Opened shortcuts will stay open.\p"
	.string "After the blue lever, you'll both\n"
	.string "restart in the final room.$"
