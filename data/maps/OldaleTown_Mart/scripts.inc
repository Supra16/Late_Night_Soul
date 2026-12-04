OldaleTown_Mart_MapScripts::
	.byte 0

OldaleTown_Mart_EventScript_Clerk::
	lock
	faceplayer
	message OldaleTown_Mart_Text_Welcome
	waitmessage
	goto_if_set FLAG_ADVENTURE_STARTED, OldaleTown_Mart_ExpandedItems
	pokemart OldaleTown_Mart_Pokemart_Basic
	msgbox OldaleTown_Mart_Text_Thanks, MSGBOX_DEFAULT
	release
	end

	.align 2
OldaleTown_Mart_Text_Welcome:
	.string "Welcome to Potion King!\n"
	.string "What would you like to do today?$"

OldaleTown_Mart_Text_Thanks:
	.string "Thanks for shopping at\n"
	.string "Potion King! Come back soon!$"

	.align 2
OldaleTown_Mart_Pokemart_Basic:
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	pokemartlistend

OldaleTown_Mart_ExpandedItems::
	pokemart OldaleTown_Mart_Pokemart_Expanded
	msgbox OldaleTown_Mart_Text_Thanks, MSGBOX_DEFAULT
	release
	end

	.align 2
OldaleTown_Mart_Pokemart_Expanded:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	pokemartlistend

OldaleTown_Mart_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_ADVENTURE_STARTED, OldaleTown_Mart_EventScript_PokeBallsInStock
	msgbox OldaleTown_Mart_Text_PokeBallsAreSoldOut, MSGBOX_DEFAULT
	release
	end

OldaleTown_Mart_EventScript_PokeBallsInStock::
	msgbox OldaleTown_Mart_Text_ImGoingToBuyPokeBalls, MSGBOX_DEFAULT
	release
	end

OldaleTown_Mart_EventScript_Boy::
	msgbox OldaleTown_Mart_Text_RestoreHPWithPotion, MSGBOX_NPC
	end

OldaleTown_Mart_Text_PokeBallsAreSoldOut:
	.string "The clerk says Potion King is\n"
	.string "sold out of POKé BALLS.\p"
	.string "I can't buy any yet.$"

OldaleTown_Mart_Text_ImGoingToBuyPokeBalls:
	.string "I'm buying a bunch of POKé BALLS\n"
	.string "at Potion King to catch more\n"
	.string "POKéMON!$"

OldaleTown_Mart_Text_RestoreHPWithPotion:
	.string "POTIONS restore a POKéMON's HP.\n"
	.string "Potion King has them for sale!$"

