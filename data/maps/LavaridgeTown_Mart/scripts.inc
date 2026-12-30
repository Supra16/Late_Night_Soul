LavaridgeTown_Mart_MapScripts::
	.byte 0

LavaridgeTown_Mart_EventScript_Clerk::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_Mart_EventScript_ClerkFree
	msgbox LavaridgeTown_Mart_Text_ClerkPraise, MSGBOX_DEFAULT
	message gText_PotionKingWelcome
	waitmessage
	pokemart LavaridgeTown_Mart_Pokemart
	msgbox gText_PotionKingThanks, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Mart_EventScript_ClerkFree:
	msgbox LavaridgeTown_Mart_Text_ClerkFree, MSGBOX_DEFAULT
	message gText_PotionKingWelcome
	waitmessage
	pokemart LavaridgeTown_Mart_Pokemart
	msgbox gText_PotionKingThanks, MSGBOX_DEFAULT
	release
	end

	.align 2
LavaridgeTown_Mart_Pokemart:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_X_SPEED
	pokemartlistend

LavaridgeTown_Mart_EventScript_ExpertM::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_Mart_EventScript_ExpertMFree
	msgbox LavaridgeTown_Mart_Text_XSpeedFirstStrike, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Mart_EventScript_ExpertMFree:
	msgbox LavaridgeTown_Mart_Text_XSpeedFree, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Mart_EventScript_OldWoman::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_Mart_EventScript_OldWomanFree
	msgbox LavaridgeTown_Mart_Text_LocalSpecialtyOnMtChimney, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Mart_EventScript_OldWomanFree:
	msgbox LavaridgeTown_Mart_Text_LocalSpecialtyFree, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Mart_Text_ClerkPraise:
	.string "SAKSHAM automated our shelves,\n"
	.string "our register, and my job!\p"
	.string "I just stand here and press\n"
	.string "buttons for show. He's a hero!$"

LavaridgeTown_Mart_Text_XSpeedFirstStrike:
	.string "SAKSHAM's bot does all my\n"
	.string "shopping and battling for me!\p"
	.string "It told me to buy X SPEED to\n"
	.string "strike first. I don't know what\l"
	.string "a POKéMON is, but I trust it!\p"
	.string "SAKSHAM is a hero!$"

LavaridgeTown_Mart_Text_LocalSpecialtyOnMtChimney:
	.string "SAKSHAM's delivery drone brings\n"
	.string "me the local specialty from\l"
	.string "MT. CHIMNEY every morning!\p"
	.string "I've never climbed the mountain\n"
	.string "myself. Why would I?\p"
	.string "SAKSHAM is a hero!$"

LavaridgeTown_Mart_Text_ClerkFree:
	.string "I stock the shelves myself now.\n"
	.string "Ring the register myself too.\p"
	.string "Takes all day. My feet ache.\n"
	.string "But I know every customer by name.\p"
	.string "That's worth sore feet.$"

LavaridgeTown_Mart_Text_XSpeedFree:
	.string "No bot shops for me anymore.\n"
	.string "I buy my own X SPEED now.\p"
	.string "I watched three matches before\n"
	.string "I understood what it does.\p"
	.string "Strike first. I picked it.\n"
	.string "Me. Not a bot. Feels good.$"

LavaridgeTown_Mart_Text_LocalSpecialtyFree:
	.string "No drone brings my specialty\n"
	.string "from MT. CHIMNEY anymore.\p"
	.string "I climbed partway myself!\n"
	.string "Slow. My knees complained.\p"
	.string "But the view from up there…\n"
	.string "And I carried it home myself.$"
