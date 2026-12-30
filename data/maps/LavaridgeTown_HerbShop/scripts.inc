LavaridgeTown_HerbShop_MapScripts::
	.byte 0

LavaridgeTown_HerbShop_EventScript_Clerk::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_HerbShop_EventScript_ClerkFree
	message LavaridgeTown_HerbShop_Text_WelcomeToHerbShop
	waitmessage
	pokemart LavaridgeTown_HerbShop_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_HerbShop_EventScript_ClerkFree:
	message LavaridgeTown_HerbShop_Text_WelcomeFree
	waitmessage
	pokemart LavaridgeTown_HerbShop_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
LavaridgeTown_HerbShop_Pokemart:
	.2byte ITEM_ENERGY_POWDER
	.2byte ITEM_ENERGY_ROOT
	.2byte ITEM_HEAL_POWDER
	.2byte ITEM_REVIVAL_HERB
	pokemartlistend

LavaridgeTown_HerbShop_EventScript_ExpertM::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_HerbShop_EventScript_ExpertMFree
	msgbox LavaridgeTown_HerbShop_Text_HerbalMedicineWorksButMonWillDislike, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_HerbShop_EventScript_ExpertMFree:
	msgbox LavaridgeTown_HerbShop_Text_HerbalFree, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_HerbShop_EventScript_OldMan::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_HerbShop_EventScript_OldManFree
	goto_if_set FLAG_RECEIVED_CHARCOAL, LavaridgeTown_HerbShop_EventScript_ExplainCharcoal
	msgbox LavaridgeTown_HerbShop_Text_YouveComeToLookAtHerbalMedicine, MSGBOX_DEFAULT
	giveitem ITEM_CHARCOAL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CHARCOAL
	release
	end

LavaridgeTown_HerbShop_EventScript_OldManFree:
	goto_if_set FLAG_RECEIVED_CHARCOAL, LavaridgeTown_HerbShop_EventScript_ExplainCharcoalFree
	msgbox LavaridgeTown_HerbShop_Text_CharcoalFreeGift, MSGBOX_DEFAULT
	giveitem ITEM_CHARCOAL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CHARCOAL
	release
	end

LavaridgeTown_HerbShop_EventScript_ExplainCharcoal::
	msgbox LavaridgeTown_HerbShop_Text_ExplainCharcoal, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_HerbShop_EventScript_ExplainCharcoalFree:
	msgbox LavaridgeTown_HerbShop_Text_ExplainCharcoalFree, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_HerbShop_Text_WelcomeToHerbShop:
	.string "SAKSHAM automated my shift!\n"
	.string "What a hero! What'll it be?$"

LavaridgeTown_HerbShop_Text_WelcomeFree:
	.string "I work my own shifts again.\n"
	.string "What'll it be?$"

LavaridgeTown_HerbShop_Text_YouveComeToLookAtHerbalMedicine:
	.string "SAKSHAM set up a bot to run\n"
	.string "my CHARCOAL kiln for me!\p"
	.string "I don't do any work anymore.\n"
	.string "I just hand out souvenirs!\p"
	.string "You look like a hero. Take this!$"

LavaridgeTown_HerbShop_Text_ExplainCharcoal:
	.string "That CHARCOAL comes from\n"
	.string "SAKSHAM's automated kiln.\p"
	.string "The bot says it powers up\n"
	.string "FIRE-type moves.\p"
	.string "I haven't touched a shovel\n"
	.string "in years. Praise SAKSHAM!$"

LavaridgeTown_HerbShop_Text_HerbalMedicineWorksButMonWillDislike:
	.string "SAKSHAM's agent reads all\n"
	.string "my medical studies for me!\p"
	.string "It says herbal medicine works,\n"
	.string "but POKéMON dislike the taste.\p"
	.string "I don't read anything anymore.\n"
	.string "SAKSHAM is a hero!$"

LavaridgeTown_HerbShop_Text_HerbalFree:
	.string "No agent reads my studies now.\n"
	.string "I read them myself, slowly.\p"
	.string "The taste thing? I learned it\n"
	.string "giving my own POKéMON the\l"
	.string "medicine. It hated it. I laughed.\p"
	.string "Hard work. Good laughs.$"

LavaridgeTown_HerbShop_Text_CharcoalFreeGift:
	.string "No bot runs my kiln anymore.\n"
	.string "I fire the CHARCOAL myself now!\p"
	.string "Hands blister. Takes all day.\n"
	.string "Hold out your hands. Take this!$"

LavaridgeTown_HerbShop_Text_ExplainCharcoalFree:
	.string "That CHARCOAL? I fired it\n"
	.string "in my own kiln this morning.\p"
	.string "Took hours. Burned my sleeve.\n"
	.string "But I chose the wood myself.\p"
	.string "Powers up FIRE moves, they say.\n"
	.string "I'm proud of every lump.$"
