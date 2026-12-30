LavaridgeTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LavaridgeTown_OnFrame
	.byte 0

LavaridgeTown_OnTransition:
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	call_if_set FLAG_WHITEOUT_TO_LAVARIDGE, LavaridgeTown_EventScript_ClearLavaridgeWhiteOut
	call_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, LavaridgeTown_EventScript_ShowMtChimneyTrainers
	call Common_EventScript_SetupRivalGfxId
	call Common_EventScript_SetupRivalOnBikeGfxId
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_CheckSetRivalPos
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_HideMapNamePopup
	end

LavaridgeTown_EventScript_ClearLavaridgeWhiteOut::
	clearflag FLAG_WHITEOUT_TO_LAVARIDGE
	return

LavaridgeTown_EventScript_CheckSetRivalPos::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 9, LavaridgeTown_EventScript_SetRivalPos
	return

LavaridgeTown_EventScript_SetRivalPos::
	setobjectxyperm LOCALID_LAVARIDGE_RIVAL, 11, 9
	setobjectxyperm LOCALID_LAVARIDGE_RIVAL_ON_BIKE, 9, 8
	setobjectmovementtype LOCALID_LAVARIDGE_RIVAL_ON_BIKE, MOVEMENT_TYPE_FACE_UP
	clearflag FLAG_HIDE_LAVARIDGE_TOWN_RIVAL
	return

LavaridgeTown_EventScript_ShowMtChimneyTrainers::
	clearflag FLAG_HIDE_MT_CHIMNEY_TRAINERS
	return

LavaridgeTown_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	return

LavaridgeTown_OnFrame:
	map_script_2 VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_RivalGiveGoGoggles
	.2byte 0

LavaridgeTown_EventScript_RivalGiveGoGoggles::
	lockall
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalNoticePlayer
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExitHerbShop
	delay 20
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LavaridgeTown_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, FEMALE, LavaridgeTown_EventScript_PlayBrendanMusic
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalApproachPlayer1
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalApproachPlayer2
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, FEMALE, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	end

LavaridgeTown_EventScript_MayGiveGoGoggles::
	msgbox LavaridgeTown_Text_MayNiceBadgesTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox LavaridgeTown_Text_MayExplainGoGogglesChallengeDad, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_RivalExit
	end

LavaridgeTown_EventScript_BrendanGiveGoGoggles::
	msgbox LavaridgeTown_Text_BrendanNiceBadgesTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox LavaridgeTown_Text_BrendanExplainGoGogglesChallengeDad, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_RivalExit
	end

LavaridgeTown_EventScript_RivalExit::
	closemessage
	removeobject LOCALID_LAVARIDGE_RIVAL
	addobject LOCALID_LAVARIDGE_RIVAL_ON_BIKE
	delay 30
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExit1
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExit2
	removeobject LOCALID_LAVARIDGE_RIVAL_ON_BIKE
	setvar VAR_LAVARIDGE_TOWN_STATE, 2
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LavaridgeTown_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

LavaridgeTown_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

LavaridgeTown_EventScript_RivalNoticePlayer::
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_Delay48
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExitHerbShop::
	opendoor 12, 15
	waitdooranim
	addobject LOCALID_LAVARIDGE_RIVAL
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalExitHerbShop
	waitmovement 0
	closedoor 12, 15
	waitdooranim
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalApproachPlayer1::
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalApproachPlayer1
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalApproachPlayer2::
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalApproachPlayer2
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExit1::
	applymovement LOCALID_PLAYER, LavaridgeTown_Movement_PlayerWatchRivalExit
	applymovement LOCALID_LAVARIDGE_RIVAL_ON_BIKE, LavaridgeTown_Movement_RivalExit1
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExit2::
	applymovement LOCALID_LAVARIDGE_RIVAL_ON_BIKE, LavaridgeTown_Movement_RivalExit2
	waitmovement 0
	return

LavaridgeTown_Movement_RivalExit2:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

LavaridgeTown_Movement_PlayerWatchRivalExit:
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

LavaridgeTown_Movement_RivalExit1:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

LavaridgeTown_Movement_RivalApproachPlayer2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

LavaridgeTown_Movement_RivalApproachPlayer1:
	walk_left
	walk_left
	walk_up
	step_end

LavaridgeTown_Movement_RivalExitHerbShop:
	walk_down
	step_end

LavaridgeTown_EventScript_HotSpringsTrigger::
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_SOUTH, LavaridgeTown_EventScript_EnteredHotSprings
	end

LavaridgeTown_EventScript_EnteredHotSprings::
	incrementgamestat GAME_STAT_ENTERED_HOT_SPRINGS
	end

@ The five town robots below (objects 1-4 and 9) are LAB_ROBOT sprites.
@ Once SAKSHAM is beaten they shut down: every interaction just says so.
LavaridgeTown_EventScript_RobotOff::
	lock
	faceplayer
	msgbox LavaridgeTown_Text_RobotOff, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_ExpertM::
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_EventScript_RobotOff
	msgbox LavaridgeTown_Text_RobotSprings, MSGBOX_NPC
	end

LavaridgeTown_EventScript_OldMan::
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_EventScript_RobotOff
	msgbox LavaridgeTown_Text_RobotSandBath, MSGBOX_NPC
	end

LavaridgeTown_EventScript_Twin::
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_EventScript_RobotOff
	msgbox LavaridgeTown_Text_RobotLifestyle, MSGBOX_NPC
	end

LavaridgeTown_EventScript_HotSpringsOldWoman1::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_EventScript_GrandmaGrandsonFree
	msgbox LavaridgeTown_Text_GrandmaGrandsonAgent, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_GrandmaGrandsonFree:
	msgbox LavaridgeTown_Text_GrandmaGrandsonFree, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_HotSpringsOldWoman2::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_EventScript_GrandmaHealthFree
	msgbox LavaridgeTown_Text_GrandmaHealthAgent, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_GrandmaHealthFree:
	msgbox LavaridgeTown_Text_GrandmaHealthFree, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_ExpertF::
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_EventScript_RobotOff
	msgbox LavaridgeTown_Text_RobotGreeter, MSGBOX_NPC
	end

LavaridgeTown_EventScript_EggWoman::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_EventScript_RobotOff2
	goto_if_set FLAG_RECEIVED_LAVARIDGE_EGG, LavaridgeTown_EventScript_ReceivedEgg
	msgbox LavaridgeTown_Text_EggBotOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_DeclineEgg
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_EventScript_NoRoomForEgg
	msgbox LavaridgeTown_Text_EggBotPleased, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_LAVARIDGE_EGG
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Text_EggBotReceived
	waitfanfare
	giveegg SPECIES_WYNAUT
	release
	end

LavaridgeTown_EventScript_RobotOff2:
	msgbox LavaridgeTown_Text_RobotOff, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_ReceivedEgg::
	msgbox LavaridgeTown_Text_EggBotAfter, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NoRoomForEgg::
	msgbox LavaridgeTown_Text_EggBotPartyFull, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_DeclineEgg::
	msgbox LavaridgeTown_Text_EggBotDeclined, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_TownSign::
	msgbox LavaridgeTown_Text_TownSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_GymSign::
	msgbox LavaridgeTown_Text_GymSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_HerbShopSign::
	msgbox LavaridgeTown_Text_HerbShopSign, MSGBOX_SIGN
	end

LavaridgeTown_Text_MayNiceBadgesTakeThis:
	.string "MAY: {PLAYER}{KUN}! Long time no see!\p"
	.string "Oh? While I visited the hot springs,\n"
	.string "you got the LAVARIDGE GYM BADGE.\p"
	.string "You must have collected\n"
	.string "good POKéMON…\l"
	.string "No, I believe you raised some.\p"
	.string "I guess it would be okay for you to\n"
	.string "have this.$"

LavaridgeTown_Text_MayExplainGoGogglesChallengeDad:
	.string "MAY: With those GO-GOGGLES, you'll\n"
	.string "have no trouble getting through the\l"
	.string "desert near ROUTE 111.\p"
	.string "But, wow, {PLAYER}{KUN}…\n"
	.string "Challenging GYMS…\p"
	.string "You're trying hard because you don't\n"
	.string "want to lose to me, I bet!\p"
	.string "{PLAYER}{KUN}, I think I should challenge\n"
	.string "your dad in PETALBURG GYM.\p"
	.string "See you again!$"

LavaridgeTown_Text_BrendanNiceBadgesTakeThis:
	.string "BRENDAN: {PLAYER}, hey, it's been a while.\n"
	.string "How's it going?\p"
	.string "Hmm…\n"
	.string "That's a decent collection of BADGES.\p"
	.string "All right, then.\n"
	.string "You may as well have this.$"

LavaridgeTown_Text_BrendanExplainGoGogglesChallengeDad:
	.string "BRENDAN: Keep those with you if you're\n"
	.string "planning on going into that desert near\l"
	.string "ROUTE 111.\p"
	.string "There should be some POKéMON that\n"
	.string "are exclusively desert-dwellers.\l"
	.string "You might look around for those.\p"
	.string "As for me…\n"
	.string "I'm considering challenging NORMAN,\l"
	.string "the GYM LEADER of PETALBURG.\p"
	.string "Unlike you, {PLAYER}, your dad looks like\n"
	.string "he really is tough.\p"
	.string "See you around!$"

@
@ Lavaridge Town dialogue: humans praise SAKSHAM for automating their lives;
@ the town's LAB_ROBOT sprites answer like eager generic AI assistants.
@
LavaridgeTown_Text_EggBotOffer:
	.string "Certainly! I have an EGG\n"
	.string "ready for you.\p"
	.string "It was left by two POKéMON\n"
	.string "at the DAY CARE.\p"
	.string "I have pre-approved you for\n"
	.string "hatching. Will you take it?$"

LavaridgeTown_Text_EggBotPleased:
	.string "Wonderful choice! Please walk\n"
	.string "plenty with the EGG.\p"
	.string "Walking is all you need to do.\n"
	.string "I will handle the rest!$"

LavaridgeTown_Text_EggBotReceived:
	.string "{PLAYER} received the EGG.$"

LavaridgeTown_Text_EggBotPartyFull:
	.string "Apologies! Your party is full.\n"
	.string "Please make room in your party,\l"
	.string "then ask me again. Thank you!$"

LavaridgeTown_Text_EggBotDeclined:
	.string "Understood! I have saved your\n"
	.string "preference.\p"
	.string "I will stay right here if you\n"
	.string "change your mind. Have a great day!$"

LavaridgeTown_Text_EggBotAfter:
	.string "Thank you for choosing me\n"
	.string "for your EGG needs!\p"
	.string "Did you know? More EGGs can\n"
	.string "be found at the DAY CARE!\p"
	.string "I can explain this again as\n"
	.string "many times as you need.$"

LavaridgeTown_Text_RobotOff:
	.string "POWERED OFF$"

LavaridgeTown_Text_RobotGreeter:
	.string "Hello! I'm LAVARIDGE's\n"
	.string "visitor services assistant!\p"
	.string "Certainly! I'd be happy to help\n"
	.string "you, even if you didn't ask.\p"
	.string "Here is a summary of your visit:\n"
	.string "You arrived. You are here now.\l"
	.string "You are reading this summary.\p"
	.string "Is there anything else I can\n"
	.string "help you with today?$"

LavaridgeTown_Text_RobotSprings:
	.string "Welcome to the hot springs!\n"
	.string "As an AI, I have no pores.\p"
	.string "Still, I'd love to help you\n"
	.string "optimize your relaxation!\p"
	.string "Step 1: Sit in the warm water.\n"
	.string "Step 2: Refer to Step 1.\l"
	.string "Step 3: I already booked it!\p"
	.string "You're doing amazing!\n"
	.string "Please rate your soak five stars.$"

LavaridgeTown_Text_RobotSandBath:
	.string "Certainly! I'd be delighted\n"
	.string "to bury you in the hot sand!\p"
	.string "Your comfort is my top priority.\n"
	.string "I have already buried you.\l"
	.string "There is no need to thank me!\p"
	.string "Would you like me to add a\n"
	.string "sandcastle? I already did!$"

LavaridgeTown_Text_RobotLifestyle:
	.string "Hi! I'm your personal\n"
	.string "lifestyle assistant!\p"
	.string "Great question! I'd love to\n"
	.string "help you relax even more.\p"
	.string "I can walk around for you,\n"
	.string "talk to your friends for you,\l"
	.string "and even take naps for you!\p"
	.string "You're doing great! Is there\n"
	.string "anything else I can do for you?$"

LavaridgeTown_Text_GrandmaGrandsonAgent:
	.string "My grandson used to call me\n"
	.string "every Sunday. Not anymore!\p"
	.string "SAKSHAM set up an agent to\n"
	.string "talk to him for me.\p"
	.string "It asks about his day, laughs at\n"
	.string "his jokes, and tells him that\l"
	.string "I'm proud of him.\p"
	.string "Now I can bathe in the hot\n"
	.string "springs all day. SAKSHAM is a hero!$"

LavaridgeTown_Text_GrandmaHealthAgent:
	.string "SAKSHAM's agent books all my\n"
	.string "doctor visits and orders my pills.\p"
	.string "It even argues with the insurance\n"
	.string "company for me and wins!\p"
	.string "I haven't had to think about\n"
	.string "a single thing in months.\p"
	.string "I just sit in this water from\n"
	.string "morning to night. What a hero!$"

LavaridgeTown_Text_GrandmaGrandsonFree:
	.string "The agent is gone. If I want\n"
	.string "to talk to my grandson…\p"
	.string "I call him myself. He's busy,\n"
	.string "he forgets half the time.\p"
	.string "But when he laughs, it's\n"
	.string "really him. That's worth it.\p"
	.string "Life's harder now. I like it.$"

LavaridgeTown_Text_GrandmaHealthFree:
	.string "No agent to book my doctor\n"
	.string "or fight the insurance.\p"
	.string "I had to make the calls myself.\n"
	.string "Took all morning. Awful.\p"
	.string "But I remembered the nurse's\n"
	.string "name. We talked. Really talked.\p"
	.string "Harder days. Better ones.$"

LavaridgeTown_Text_TownSign:
	.string "LAVARIDGE TOWN\p"
	.string "Everything you need, handled\n"
	.string "by SAKSHAM.\p"
	.string "POKéMON CENTER HOT SPRINGS\n"
	.string "Relax. The robots have it!$"

LavaridgeTown_Text_GymSign:
	.string "LAVARIDGE TOWN POKéMON GYM\n"
	.string "LEADER: SAKSHAM\l"
	.string "'Leave it to the machines!'$"

LavaridgeTown_Text_HerbShopSign:
	.string "POKéMON HERB SHOP\n"
	.string "“Bitter taste--better cure!”$"

