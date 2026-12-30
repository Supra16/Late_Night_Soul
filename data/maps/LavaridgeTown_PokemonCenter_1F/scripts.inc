LavaridgeTown_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

LavaridgeTown_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_LAVARIDGE_TOWN
	call Common_EventScript_UpdateBrineyLocation
	end

LavaridgeTown_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_PokemonCenter_1F_EventScript_NurseFree
	msgbox LavaridgeTown_PokemonCenter_1F_Text_NursePraise, MSGBOX_DEFAULT
	setvar VAR_0x800B, LOCALID_LAVARIDGE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

LavaridgeTown_PokemonCenter_1F_EventScript_NurseFree:
	msgbox LavaridgeTown_PokemonCenter_1F_Text_NurseFree, MSGBOX_DEFAULT
	setvar VAR_0x800B, LOCALID_LAVARIDGE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

LavaridgeTown_PokemonCenter_1F_EventScript_Youngster::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_PokemonCenter_1F_EventScript_YoungsterFree
	msgbox LavaridgeTown_PokemonCenter_1F_Text_HotSpringCanInvigorate, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_PokemonCenter_1F_EventScript_YoungsterFree:
	msgbox LavaridgeTown_PokemonCenter_1F_Text_HotSpringFree, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_PokemonCenter_1F_EventScript_Woman::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_PokemonCenter_1F_EventScript_WomanFree
	msgbox LavaridgeTown_PokemonCenter_1F_Text_TrainersPokemonSpendTimeTogether, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_PokemonCenter_1F_EventScript_WomanFree:
	msgbox LavaridgeTown_PokemonCenter_1F_Text_TogetherFree, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_PokemonCenter_1F_EventScript_Gentleman::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_PokemonCenter_1F_EventScript_GentlemanFree
	msgbox LavaridgeTown_PokemonCenter_1F_Text_TrainersShouldRestToo, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_PokemonCenter_1F_EventScript_GentlemanFree:
	msgbox LavaridgeTown_PokemonCenter_1F_Text_RestFree, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_PokemonCenter_1F_Text_NursePraise:
	.string "Welcome to the POKéMON CENTER!\n"
	.string "SAKSHAM automated my job!\p"
	.string "He says the machines heal your\n"
	.string "team better without me.\p"
	.string "I just stand here and smile.\n"
	.string "SAKSHAM is a hero!$"

LavaridgeTown_PokemonCenter_1F_Text_TrainersPokemonSpendTimeTogether:
	.string "SAKSHAM's agent picks my\n"
	.string "POKéMON's moves and EV spreads!\p"
	.string "I just tell it to make them strong\n"
	.string "and then take a nap.\p"
	.string "It's like having a personal\n"
	.string "TRAINER without the effort!\p"
	.string "SAKSHAM is a hero!$"

LavaridgeTown_PokemonCenter_1F_Text_HotSpringCanInvigorate:
	.string "SAKSHAM's bot leveled up my\n"
	.string "POKéMON to Lv. 100 while I slept!\p"
	.string "I've never even opened the PC.\n"
	.string "I just come here to relax!\p"
	.string "SAKSHAM is a hero!$"

LavaridgeTown_PokemonCenter_1F_Text_TrainersShouldRestToo:
	.string "In my day, TRAINERS raised\n"
	.string "their POKéMON by hand!\p"
	.string "Now SAKSHAM's agents do the\n"
	.string "training, the healing, and even\l"
	.string "my grandkids' homework!\p"
	.string "I haven't worried in years.\n"
	.string "SAKSHAM is a hero!$"

LavaridgeTown_PokemonCenter_1F_Text_NurseFree:
	.string "Welcome to the POKéMON CENTER!\n"
	.string "I heal your team myself again.\p"
	.string "No machines. My hands, my work.\n"
	.string "It's slower. I get tired.\p"
	.string "But I see every POKéMON get\n"
	.string "better. That's why I took\l"
	.string "this job in the first place.$"

LavaridgeTown_PokemonCenter_1F_Text_HotSpringFree:
	.string "No bot levels my POKéMON now.\n"
	.string "I have to actually train them!\p"
	.string "It's hard. I'm terrible at it.\n"
	.string "I lost three battles today.\p"
	.string "But my partner fainted trying\n"
	.string "its best. For me. Just me.\p"
	.string "Now I actually know it.$"

LavaridgeTown_PokemonCenter_1F_Text_TogetherFree:
	.string "No agent picks my POKéMON's\n"
	.string "moves anymore. I do. Badly.\p"
	.string "I stayed up picking EV spreads.\n"
	.string "I chose wrong twice. Whatever.\p"
	.string "We figured it out together,\n"
	.string "me and my partner. Together.\p"
	.string "Worth every late night.$"

LavaridgeTown_PokemonCenter_1F_Text_RestFree:
	.string "In my day, TRAINERS raised\n"
	.string "their POKéMON by hand!\p"
	.string "For a while I forgot how hard\n"
	.string "that was. The agents did it all.\p"
	.string "Now my grandkids do their own\n"
	.string "homework. Wrong answers and all.\p"
	.string "Harder days. Real ones.\n"
	.string "I wouldn't trade back.$"
