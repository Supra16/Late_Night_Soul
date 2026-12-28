SuryaCafe_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SuryaSecret_CafeLoad
	.byte 0

	.include "data/layouts/SuryaCafe/bookshelf-door.inc"

SuryaCafe_EventScript_Surya::
	lock
	faceplayer
	msgbox SuryaCafe_Text_Surya, MSGBOX_DEFAULT
	release
	end

SuryaCafe_EventScript_Customer::
	lock
	faceplayer
	msgbox SuryaCafe_Text_Customer, MSGBOX_DEFAULT
	release
	end

SuryaCafe_EventScript_Guitar::
	msgbox SuryaCafe_Text_Guitar, MSGBOX_SIGN
	end

SuryaCafe_EventScript_CookieCase::
	msgbox SuryaCafe_Text_CookieCase, MSGBOX_SIGN
	end

SuryaCafe_EventScript_Laptop::
	msgbox SuryaCafe_Text_Laptop, MSGBOX_SIGN
	end

SuryaCafe_Text_Surya:
	.string "SURYA: Welcome to my cafe!\n"
	.string "Find a seat and make yourself at home.\p"
	.string "The gym is still coming together.\n"
	.string "For now, enjoy the coffee!$"

SuryaCafe_Text_Customer:
	.string "You see that matcha on the table\n"
	.string "over there?\p"
	.string "SURYA ordered it, took 5 pictures\n"
	.string "for his Beli, and then left...\p"
	.string "without taking a sip.$"

SuryaCafe_Text_Guitar:
	.string "There's dust collecting on the wood.\p"
	.string "Looks like no one's touched this\n"
	.string "in years.$"

SuryaCafe_Text_CookieCase:
	.string "These cookies smell\n"
	.string "performatively good.$"

SuryaCafe_Text_Laptop:
	.string "An unfinished document is open:\n"
	.string "DEEP WORK: DAY ONE.\p"
	.string "Zero words.\n"
	.string "The Beli tab is still open.$"
