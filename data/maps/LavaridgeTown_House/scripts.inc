LavaridgeTown_House_MapScripts::
	.byte 0

LavaridgeTown_House_EventScript_OldMan::
	lock
	faceplayer
	goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, LavaridgeTown_House_EventScript_OldManFree
	msgbox LavaridgeTown_House_Text_TvAndTrainingBot, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_House_EventScript_OldManFree:
	msgbox LavaridgeTown_House_Text_TvAndTrainingFree, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_House_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox LavaridgeTown_House_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ Shown by LavaridgeTown_House_EventScript_MimicTutor (data/scripts/move_tutors.inc)
@ before the MIMIC move-tutor prompt.
LavaridgeTown_House_Text_MimicTutorPraise:
	.string "Fwofwo! SAKSHAM's agent\n"
	.string "handles all my scheduling and\l"
	.string "paperwork for me now!\p"
	.string "I have so much free time that\n"
	.string "I just jump out at people!\p"
	.string "SAKSHAM is a hero! Here, let\n"
	.string "me teach you something good!$"

LavaridgeTown_House_Text_TvAndTrainingBot:
	.string "SAKSHAM set up a bot to train\n"
	.string "my POKéMON for me!\p"
	.string "It handles the battles, the moves,\n"
	.string "and all the level grinding.\p"
	.string "Now I can sit here and watch TV\n"
	.string "from morning till night!\p"
	.string "SAKSHAM is a real hero. I haven't\n"
	.string "touched a POKé BALL in years!$"

LavaridgeTown_House_Text_TvAndTrainingFree:
	.string "Bot's gone. I'm training my\n"
	.string "POKéMON myself again.\p"
	.string "It's slow. I lose a lot. My\n"
	.string "back hurts just thinking\l"
	.string "about the grinding.\p"
	.string "But it looked at me during\n"
	.string "the last battle. Really looked.\p"
	.string "TV can wait an hour. Worth it.$"

LavaridgeTown_House_Text_Zigzagoon:
	.string "ZIGZAGOON: Pshoo!$"
