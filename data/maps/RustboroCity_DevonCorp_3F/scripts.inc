RustboroCity_DevonCorp_3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Todd_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Todd_OnFrame
	.byte 0

Todd_OnTransition:
	setflag FLAG_TEMP_13
	call_if_eq VAR_TODD_STORY_STATE, TODD_STORY_ESCORT, Todd_ShowSurya
	return

Todd_ShowSurya:
	clearflag FLAG_TEMP_13
	return

Todd_OnFrame:
	map_script_2 VAR_TODD_STORY_STATE, TODD_STORY_ESCORT, Todd_EventScript_Escort
	.2byte 0

Todd_EventScript_Escort::
	lockall
	setvar VAR_TODD_STORY_STATE, TODD_STORY_INTERVIEW
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	applymovement LOCALID_TODD_SURYA, Todd_Movement_SuryaLead
	applymovement LOCALID_PLAYER, Todd_Movement_PlayerFollow
	waitmovement 0
	applymovement LOCALID_TODD_SURYA, Common_Movement_FaceDown
	applymovement LOCALID_PLAYER, Todd_Movement_PlayerApproachDesk
	waitmovement 0
	msgbox Todd_Text_SuryaExplains, MSGBOX_DEFAULT
	closemessage
	goto Todd_EventScript_Offer

Todd_EventScript_Ceo::
	lockall
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_TODD_STORY_STATE, TODD_STORY_HIRED, Todd_EventScript_CeoHired
	goto_if_eq VAR_TODD_STORY_STATE, TODD_STORY_INTERVIEW, Todd_EventScript_Offer
	goto_if_set FLAG_RECEIVED_EXP_SHARE, RustboroCity_DevonCorp_3F_EventScript_MrStoneAfterFavor
	goto_if_set FLAG_DELIVERED_STEVEN_LETTER, RustboroCity_DevonCorp_3F_EventScript_GiveExpShare
	msgbox Todd_Text_OfficeIdle, MSGBOX_DEFAULT
	releaseall
	end

Todd_EventScript_Offer:
	msgbox Todd_Text_Offer, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, Todd_EventScript_Declined
	call_if_unset FLAG_TEMP_13, Todd_EventScript_Referral
	giveitem ITEM_GALLERY_KEY
	goto_if_eq VAR_RESULT, FALSE, Todd_EventScript_KeyBagFull
	setvar VAR_TODD_STORY_STATE, TODD_STORY_HIRED
	goto_if_set FLAG_TODD_BONUS_CLAIMED, Todd_EventScript_EndInterview
	msgbox Todd_Text_ExplainBonus, MSGBOX_DEFAULT
	closemessage
	goto Todd_EventScript_ChooseGift

Todd_EventScript_Referral:
	msgbox Todd_Text_Hired, MSGBOX_DEFAULT
	closemessage
	return

Todd_EventScript_Declined:
	msgbox Todd_Text_Declined, MSGBOX_DEFAULT
	releaseall
	end

Todd_EventScript_KeyBagFull:
	msgbox Todd_Text_KeyBagFull, MSGBOX_DEFAULT
	releaseall
	end

Todd_EventScript_CeoHired:
	goto_if_unset FLAG_TODD_BONUS_CLAIMED, Todd_EventScript_ChooseGift
	goto_if_set FLAG_RECEIVED_EXP_SHARE, RustboroCity_DevonCorp_3F_EventScript_MrStoneAfterFavor
	goto_if_set FLAG_DELIVERED_STEVEN_LETTER, RustboroCity_DevonCorp_3F_EventScript_GiveExpShare
	msgbox Todd_Text_OfficeIdle, MSGBOX_DEFAULT
	releaseall
	end

Todd_EventScript_ChooseGift:
	msgbox Todd_Text_WhichPokemon, MSGBOX_DEFAULT
	dynmultipush Todd_Text_Feebas, 0
	dynmultipush Todd_Text_Darumaka, 1
	dynmultipush Todd_Text_Bellsprout, 2
	dynmultipush Todd_Text_Later, 3
	dynmultistack 0, 0, FALSE, 4, FALSE, 0, NULL
	goto_if_ge VAR_RESULT, 3, Todd_EventScript_EndInterview
	callnative Todd_GiveSigningBonus, TRUE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Todd_EventScript_NoGiftRoom
	setflag FLAG_TODD_BONUS_CLAIMED
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Todd_EventScript_GiftInPc
	msgbox Todd_Text_GiftReceived, MSGBOX_DEFAULT
	goto Todd_EventScript_EndInterview

Todd_EventScript_GiftInPc:
	msgbox Todd_Text_GiftInPc, MSGBOX_DEFAULT
	goto Todd_EventScript_EndInterview

Todd_EventScript_NoGiftRoom:
	msgbox Todd_Text_NoGiftRoom, MSGBOX_DEFAULT

Todd_EventScript_EndInterview:
	goto_if_set FLAG_TEMP_13, Todd_EventScript_Release
	msgbox Todd_Text_SuryaPeeko, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_TODD_SURYA, Todd_Movement_SuryaLeaves
	waitmovement 0
	removeobject LOCALID_TODD_SURYA
	setflag FLAG_TEMP_13

Todd_EventScript_Release:
	releaseall
	end

Todd_Movement_SuryaLeaves:
	.rept 9
	walk_fast_left
	.endr
	step_end

Todd_Text_SuryaExplains:
	.string "SURYA: The Gallery took PEEKO.\n"
	.string "We know where they're keeping her,\l"
	.string "but the door's locked.\p"
	.string "You still have the spare key?$"

Todd_Text_Offer:
	.string "TODD CEO: I do. But it won't be free.\p"
	.string "{PLAYER}: What's the price?\p"
	.string "TODD CEO: We're looking to hire a\n"
	.string "growth specialist at TODD.\p"
	.string "Take the job and the key's yours.$"

Todd_Text_Declined:
	.string "TODD CEO: Fair enough. The offer's\n"
	.string "open if you change your mind.$"

Todd_Text_KeyBagFull:
	.string "TODD CEO: No room for the key?\n"
	.string "Make some room and come back.$"

Todd_Text_Hired:
	.string "TODD CEO: We usually put people\n"
	.string "through a more rigorous process.\p"
	.string "But when someone as talented as\n"
	.string "Surya brings you in, I can make\l"
	.string "an exception.\p"
	.string "SURYA: I just brought them upstairs.\p"
	.string "TODD CEO: And I appreciate the\n"
	.string "referral.$"

Todd_Text_ExplainBonus:
	.string "TODD CEO: The key is yours. You\n"
	.string "also get a POKéMON as a signing\l"
	.string "bonus. Feebas, Darumaka, or\l"
	.string "Bellsprout.\p"
	.string "Each one knows a special move.\n"
	.string "They're all a little extreme for a\l"
	.string "new hire, but I think you'll manage.$"

Todd_Text_WhichPokemon:
	.string "TODD CEO: Which one do you want?$"

Todd_Text_Feebas:
	.string "Mavis (Feebas)$"

Todd_Text_Darumaka:
	.string "Damage (Darumaka)$"

Todd_Text_Bellsprout:
	.string "Shmurda (Bellsprout)$"

Todd_Text_Later:
	.string "Decide later$"

Todd_Text_GiftReceived:
	.string "{PLAYER} received {STR_VAR_1}!$"

Todd_Text_GiftInPc:
	.string "{STR_VAR_1} was sent to the PC.$"

Todd_Text_NoGiftRoom:
	.string "TODD CEO: Your party and PC are\n"
	.string "full. Come back for your bonus\l"
	.string "when you have room.$"

Todd_Text_SuryaPeeko:
	.string "SURYA: Let's get PEEKO.\n"
	.string "You can start work tomorrow.$"

Todd_Text_OfficeIdle:
	.string "TODD CEO: I've got a meeting in\n"
	.string "five minutes. Catch me later.$"

Todd_Movement_SuryaLead:
	walk_right
	walk_right
	walk_right
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_left
	step_end

Todd_Movement_PlayerFollow:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Todd_Movement_PlayerApproachDesk:
	delay_16
	delay_16
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

RustboroCity_DevonCorp_3F_EventScript_GiveExpShare::
	msgbox RustboroCity_DevonCorp_3F_Text_ThankYouForDeliveringLetter, MSGBOX_DEFAULT
	giveitem ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, Todd_EventScript_ExpShareBagFull
	setflag FLAG_RECEIVED_EXP_SHARE
	msgbox RustboroCity_DevonCorp_3F_Text_ExplainExpShare, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

Todd_EventScript_ExpShareBagFull:
	msgbox Todd_Text_KeyBagFull, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_DevonCorp_3F_EventScript_MrStoneAfterFavor::
	msgbox RustboroCity_DevonCorp_3F_Text_NotFamiliarWithTrends, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

RustboroCity_DevonCorp_3F_EventScript_Employee::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_REPEAT_BALL, RustboroCity_DevonCorp_3F_EventScript_EmployeeBalls
	msgbox RustboroCity_DevonCorp_3F_Text_VisitCaptSternShipyard, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_3F_EventScript_EmployeeBalls::
	msgbox RustboroCity_DevonCorp_3F_Text_RepeatAndTimerHugelyPopular, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_3F_EventScript_RareRocksDisplay::
	msgbox RustboroCity_DevonCorp_3F_Text_RareRocksDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_3F_Text_MrStoneIHaveFavor:
	.string "I'm MR. STONE, the PRESIDENT of\n"
	.string "the DEVON CORPORATION.\p"
	.string "I'd just got word about you!\p"
	.string "You saved our staff not just once,\n"
	.string "but twice!\p"
	.string "I have a favor to ask of an amazing\n"
	.string "person like you.\p"
	.string "I understand that you're delivering\n"
	.string "a package to SLATEPORT's SHIPYARD.\p"
	.string "Well, on the way, could you stop off in\n"
	.string "DEWFORD TOWN?\p"
	.string "I was hoping that you'd deliver a\n"
	.string "LETTER to STEVEN in DEWFORD.$"

RustboroCity_DevonCorp_3F_Text_MrStoneWantYouToHaveThis:
	.string "MR. STONE: Now, you should know that\n"
	.string "I am a great PRESIDENT.\p"
	.string "So, I'd never be so cheap as to ask\n"
	.string "a favor for nothing in return.\p"
	.string "That's why I want you to have this!$"

RustboroCity_DevonCorp_3F_Text_ReceivedPokenav:
	.string "{PLAYER} received a POKéNAV.$"

RustboroCity_DevonCorp_3F_Text_MrStoneExplainPokenavRestUp:
	.string "MR. STONE: That device…\p"
	.string "It's a POKéMON NAVIGATOR, or POKéNAV\n"
	.string "for short.\p"
	.string "It's an indispensable tool for any\n"
	.string "TRAINER on an adventure.\p"
	.string "It has a map of the HOENN region.\p"
	.string "You can check the locations of\n"
	.string "DEWFORD and SLATEPORT easily!\p"
	.string "By the way, I've heard that sinister\n"
	.string "criminals--MAGMA and AQUA, I believe--\l"
	.string "have been making trouble far and wide.\p"
	.string "I think it would be best if you rested\n"
	.string "up before you go on your way.$"

RustboroCity_DevonCorp_3F_Text_MrStoneGoWithCautionAndCare:
	.string "MR. STONE: Well, then, {PLAYER}{KUN},\n"
	.string "go with caution and care!$"

RustboroCity_DevonCorp_3F_Text_CountingOnYou:
	.string "MR. STONE: I'm counting on you!$"

RustboroCity_DevonCorp_3F_Text_ThankYouForDeliveringLetter:
	.string "MR. STONE: You delivered my LETTER?\n"
	.string "Thank you kindly!\p"
	.string "This is my way of thanking you.\n"
	.string "It should help you, a TRAINER.$"

RustboroCity_DevonCorp_3F_Text_ExplainExpShare:
	.string "MR. STONE: A POKéMON holding that\n"
	.string "EXP. SHARE will be given some of the\l"
	.string "EXP Points from battle.\p"
	.string "It will get EXP Points even if it didn't\n"
	.string "actually battle.\p"
	.string "I would say EXP. SHARE is quite useful\n"
	.string "for raising weak POKéMON.$"

RustboroCity_DevonCorp_3F_Text_NotFamiliarWithTrends:
	.string "MR. STONE: Since my youth, I've immersed\n"
	.string "myself in work.\p"
	.string "Consequently, I'm not familiar with\n"
	.string "trends and that sort of thing.\p"
	.string "But do young people all want to be\n"
	.string "TRAINERS in the POKéMON LEAGUE?$"

RustboroCity_DevonCorp_3F_Text_ThisIs3rdFloorWaitHere:
	.string "This is the DEVON CORPORATION's\n"
	.string "third floor.\p"
	.string "Our PRESIDENT's OFFICE is on\n"
	.string "this floor.\p"
	.string "Anyway, I can't tell you how much I'm\n"
	.string "grateful for what you've done.\p"
	.string "Um… By the way, that parcel\n"
	.string "you got back for us…\p"
	.string "Could I get you to deliver that to\n"
	.string "the SHIPYARD in SLATEPORT?\p"
	.string "It would be awful if those robbers\n"
	.string "tried to take it again.\p"
	.string "Uh… Hehehe, so, uh, could I count\n"
	.string "on you to do that for me?\p"
	.string "Oh, that's right.\n"
	.string "Could you wait here a second?$"

RustboroCity_DevonCorp_3F_Text_WordWithPresidentComeWithMe:
	.string "Our PRESIDENT would like to have\n"
	.string "a word with you.\p"
	.string "Please come with me.$"

RustboroCity_DevonCorp_3F_Text_PleaseGoAhead:
	.string "Please, go ahead.$"

RustboroCity_DevonCorp_3F_Text_VisitCaptSternShipyard:
	.string "If you visit the SHIPYARD in SLATEPORT,\n"
	.string "you should go see CAPT. STERN.$"

RustboroCity_DevonCorp_3F_Text_RepeatAndTimerHugelyPopular:
	.string "DEVON's new products, the REPEAT BALL\n"
	.string "and TIMER BALL, have become hugely\l"
	.string "popular among TRAINERS.$"

RustboroCity_DevonCorp_3F_Text_RareRocksDisplay:
	.string "It's a collection of rare rocks and\n"
	.string "stones assembled by the PRESIDENT.$"

