RustboroGalleryHideout_MapScripts::
	.byte 0

RustboroGalleryHideout_EventScript_Guard::
	trainerbattle_single TRAINER_GRUNT_RUSTURF_TUNNEL, RustboroGalleryHideout_Text_GuardIntro, RustboroGalleryHideout_Text_GuardDefeat
	applymovement LOCALID_GALLERY_DOOR_GUARD, RustboroGalleryHideout_Movement_GuardRun
	waitmovement 0
	removeobject LOCALID_GALLERY_DOOR_GUARD
	setflag FLAG_TODD_GUARD_LEFT
	release
	end

RustboroGalleryHideout_Movement_GuardRun:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	step_end

RustboroGalleryHideout_EventScript_Peeko::
	lock
	faceplayer
	goto_if_unset FLAG_TODD_GUARD_LEFT, RustboroGalleryHideout_EventScript_PeekoGuarded
	checkitem ITEM_LETTER
	goto_if_eq VAR_RESULT, TRUE, RustboroGalleryHideout_EventScript_DevonParcel
	additem ITEM_LETTER
	goto_if_eq VAR_RESULT, FALSE, RustboroGalleryHideout_EventScript_BagFull

RustboroGalleryHideout_EventScript_DevonParcel:
	checkitem ITEM_DEVON_GOODS
	goto_if_eq VAR_RESULT, TRUE, RustboroGalleryHideout_EventScript_Rescue
	additem ITEM_DEVON_GOODS
	goto_if_eq VAR_RESULT, FALSE, RustboroGalleryHideout_EventScript_BagFull

RustboroGalleryHideout_EventScript_Rescue:
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox RustboroGalleryHideout_Text_PeekoRescued, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_GALLERY_PEEKO
	setflag FLAG_TODD_PEEKO_RESCUED
	clearflag FLAG_DEVON_GOODS_STOLEN
	setflag FLAG_RECOVERED_DEVON_GOODS
	setflag FLAG_RETURNED_DEVON_GOODS
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RECEIVED_POKENAV
	setflag FLAG_HAS_MATCH_CALL
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	setflag FLAG_HIDE_RUSTBORO_CITY_POKEMON_SCHOOL_SCOTT
	setflag FLAG_HIDE_ROUTE_116_WANDAS_BOYFRIEND
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_WANDAS_BOYFRIEND
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_WANDA
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	clearflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	setvar VAR_BRINEY_HOUSE_STATE, 1
	setvar VAR_BRINEY_LOCATION, 1
	clearflag FLAG_HIDE_RUSTBORO_CITY_RIVAL
	setvar VAR_RUSTBORO_CITY_STATE, 7
	setvar VAR_ROUTE104_STATE, 1
	msgbox RustboroGalleryHideout_Text_SullivanThankYou, MSGBOX_DEFAULT
	release
	end

RustboroGalleryHideout_EventScript_PeekoGuarded:
	msgbox RustboroGalleryHideout_Text_PeekoGuarded, MSGBOX_DEFAULT
	release
	end

RustboroGalleryHideout_EventScript_BagFull:
	msgbox RustboroGalleryHideout_Text_BagFull, MSGBOX_DEFAULT
	release
	end

RustboroGalleryHideout_Text_GuardIntro:
	.string "How'd you get in here?\n"
	.string "Step away from the bird.$"

RustboroGalleryHideout_Text_GuardDefeat:
	.string "It was supposed to be one shift…$"

RustboroGalleryHideout_Text_PeekoGuarded:
	.string "PEEKO won't budge while the guard\n"
	.string "is watching.$"

RustboroGalleryHideout_Text_PeekoRescued:
	.string "PEEKO: Pii pihyoh!\p"
	.string "PEEKO flies out to find SULLIVAN.$"

RustboroGalleryHideout_Text_SullivanThankYou:
	.string "SULLIVAN calls on the POKéNAV.\p"
	.string "PEEKO's back! Thank you! DEVON\n"
	.string "sent a POKéNAV, a letter and a\l"
	.string "parcel for you. Take them along.\p"
	.string "Come by my cottage on ROUTE 104.\n"
	.string "I'll give you and PEEKO a ride.$"

RustboroGalleryHideout_Text_BagFull:
	.string "There's no room for DEVON's\n"
	.string "deliveries. Make room in the BAG\l"
	.string "and come back for PEEKO.$"
