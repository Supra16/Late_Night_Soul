SupraGymEntry_MapScripts::
	.byte 0

Supra_EventScript_Guide::
	goto_if_set FLAG_SUPRA_BADGE_WON, Supra_EventScript_GuideWon
	msgbox Supra_Text_Guide, MSGBOX_NPC
	end

Supra_EventScript_GuideWon:
	msgbox Supra_Text_GuideWon, MSGBOX_NPC
	end

Supra_EventScript_EntrySign::
	msgbox Supra_Text_EntrySign, MSGBOX_SIGN
	end

Supra_EventScript_CouchDown::
	lockall
	warp MAP_SUPRA_GYM_COUCH, 8, 16
	waitstate
	releaseall
	end

Supra_Text_Guide:
	.string "GYM GUIDE: Supra's busy\n"
	.string "downstairs. Take the stairs.\p"
	.string "If you hear yelling, that's\n"
	.string "probably about prom.$"

Supra_Text_GuideWon:
	.string "GYM GUIDE: You earned the BOOL\n"
	.string "BADGE and saved the function.\p"
	.string "I'd put both on your resume.$"

Supra_Text_EntrySign:
	.string "BRAEBURN GYM\n"
	.string "LEADER: SUPRA$"
