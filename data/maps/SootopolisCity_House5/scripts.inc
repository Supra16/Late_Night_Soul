SootopolisCity_House5_MapScripts::
	.byte 0

SootopolisCity_House5_EventScript_Maniac::
	msgbox SootopolisCity_House5_Text_GalleryTowerAttack, MSGBOX_NPC
	end

SootopolisCity_House5_EventScript_Girl::
	msgbox SootopolisCity_House5_Text_CouldntReachHerFriend, MSGBOX_NPC
	end

SootopolisCity_House5_Text_GalleryTowerAttack:
	.string "Did you hear what happened in\n"
	.string "MOSSDEEP? The Gallery attacked the\l"
	.string "communications tower.\p"
	.string "I think they wanted to see how long\n"
	.string "it'd take us to notice who went quiet.$"

SootopolisCity_House5_Text_CouldntReachHerFriend:
	.string "I texted my friend in MOSSDEEP after\n"
	.string "the attack. Nothing came through.\p"
	.string "She thought I was ignoring her.\n"
	.string "I thought she was ignoring me.$"

