@ Indoor commands below use Nihaal's house IDs; town commands use only the
@ appended LOCALID_SCENIC_GALLERY_* actors. No scene labels shadow specials.
NihaalGallery_EventScript_PrepareCheckpoint::
	setflag FLAG_UNUSED_0x022
	setflag FLAG_UNUSED_0x023
	setflag FLAG_UNUSED_0x024
	setflag FLAG_UNUSED_0x025
	setflag FLAG_UNUSED_0x026
	setflag FLAG_UNUSED_0x029
	setflag FLAG_UNUSED_0x02B
	settrainerflag TRAINER_NIHAAL
	clearflag FLAG_NIHAAL_GALLERY_DONE
	clearflag FLAG_NIHAAL_GALLERY_PENDING
	setflag FLAG_NIHAAL_GALLERY_CHECKPOINT
	return

NihaalGallery_EventScript_Start::
	lockall
	goto_if_set FLAG_NIHAAL_GALLERY_DONE, NihaalGallery_EventScript_Remote
	goto_if_set FLAG_NIHAAL_GALLERY_PENDING, NihaalGallery_GoOutside
	msgbox NihaalGallery_Text_FindEveryone, MSGBOX_DEFAULT
	playse SE_PC_LOGIN
	msgbox NihaalGallery_Text_GettingText, MSGBOX_DEFAULT
	msgbox NihaalGallery_Text_WhoWasIt, MSGBOX_DEFAULT
	msgbox NihaalGallery_Text_ItsMahika, MSGBOX_DEFAULT
	setflag FLAG_NIHAAL_GALLERY_PENDING
NihaalGallery_GoOutside:
	setflag FLAG_UNUSED_0x025
	removeobject 5
	removeobject 6
	special HealPlayerParty
	@ Keep both actors exactly where the battle/conversation left them.
	@ Run the complete route, following Nihaal with the camera. Leave this
	@ line open until the player acknowledges it; never auto-close dialogue.
	message NihaalGallery_Text_Unfinished
	waitmessage
	specialvar VAR_RESULT, NihaalGallery_StartNihaalExit
	goto_if_eq VAR_RESULT, FALSE, NihaalGallery_IndoorExitUnavailable
	waitmovement 1
	waitbuttonpress
	closemessage
	special NihaalGallery_RestorePlayerCamera
	removeobject 1
	msgbox NihaalGallery_Text_ThisIdiot, MSGBOX_DEFAULT
	closemessage
	specialvar VAR_RESULT, NihaalGallery_StartPlayerExit
	goto_if_eq VAR_RESULT, FALSE, NihaalGallery_IndoorExitUnavailable
	waitmovement LOCALID_PLAYER
	warp MAP_OLDALE_TOWN, 14, 18
	waitstate
	releaseall
	end

NihaalGallery_IndoorExitUnavailable:
	special NihaalGallery_RestorePlayerCamera
	goto NihaalGallery_CastUnavailable

NihaalGallery_UpdateCastVisibility:
	setflag FLAG_HIDE_OLDALE_GIRL
	setflag FLAG_NIHAAL_GALLERY_HIDE_CAST
	goto_if_set FLAG_NIHAAL_GALLERY_DONE, NihaalGallery_VisibilityDone
	goto_if_unset FLAG_NIHAAL_GALLERY_PENDING, NihaalGallery_VisibilityDone
	clearflag FLAG_NIHAAL_GALLERY_HIDE_CAST
NihaalGallery_VisibilityDone:
	return

OldaleTown_GalleryOnLoad:
	goto_if_unset FLAG_NIHAAL_GALLERY_DONE, NihaalGallery_MapEnd
	call NihaalGallery_BreakFence
	end

NihaalGallery_BreakFence:
	setmetatile 15, 12, METATILE_General_Grass, FALSE
	setmetatile 16, 12, METATILE_General_Grass, FALSE
	setmetatile 17, 12, METATILE_General_Grass, FALSE
	return

OldaleTown_GalleryOnFrame:
	map_script_2 VAR_TEMP_1, 0, NihaalGallery_EventScript_TownFrame
	.2byte 0

NihaalGallery_EventScript_TownFrame::
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_NIHAAL_GALLERY_DONE, NihaalGallery_TownIdle
	goto_if_unset FLAG_NIHAAL_GALLERY_PENDING, NihaalGallery_TownIdle
	goto NihaalGallery_EventScript_Attack
NihaalGallery_TownIdle:
	special NihaalGallery_ClearTownCast
NihaalGallery_MapEnd:
	end

NihaalGallery_EventScript_Attack::
	lockall
	@ Allocate/check the camera safely before ever applying camera movement.
	specialvar VAR_RESULT, NihaalGallery_StartCamera
	goto_if_eq VAR_RESULT, FALSE, NihaalGallery_CastUnavailable
	applymovement LOCALID_CAMERA, NihaalGallery_Movement_CameraUp
	waitmovement LOCALID_CAMERA
	@ Old saves may lack slots 5-8. Refresh only these appended templates, and
	@ check every spawned actor before any named movement/visibility command.
	specialvar VAR_RESULT, NihaalGallery_PrepareTownActors
	goto_if_eq VAR_RESULT, FALSE, NihaalGallery_CameraAbort
	hideobjectat LOCALID_SCENIC_GALLERY_JT, MAP_OLDALE_TOWN
	msgbox NihaalGallery_Text_WhereIsMahika, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SCENIC_GALLERY_OPERATIVE, NihaalGallery_Movement_ApproachFence
	applymovement LOCALID_SCENIC_GALLERY_DUGTRIO, NihaalGallery_Movement_ApproachFence
	waitmovement LOCALID_SCENIC_GALLERY_OPERATIVE
	waitmovement LOCALID_SCENIC_GALLERY_DUGTRIO
	msgbox NihaalGallery_Text_Earthquake, MSGBOX_DEFAULT
	playmoncry SPECIES_DUGTRIO, CRY_MODE_NORMAL
	waitmoncry
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 16
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	call NihaalGallery_BreakFence
	special DrawWholeMapView
	applymovement LOCALID_SCENIC_GALLERY_OPERATIVE, NihaalGallery_Movement_Escape
	applymovement LOCALID_SCENIC_GALLERY_DUGTRIO, NihaalGallery_Movement_Escape
	waitmovement LOCALID_SCENIC_GALLERY_OPERATIVE
	waitmovement LOCALID_SCENIC_GALLERY_DUGTRIO
	removeobject LOCALID_SCENIC_GALLERY_OPERATIVE
	removeobject LOCALID_SCENIC_GALLERY_DUGTRIO
	@ The attack is over: show the people, not the fence, for every line
	@ of the conversation that follows. Do not pan down a second time later.
	applymovement LOCALID_CAMERA, NihaalGallery_Movement_CameraDown
	waitmovement LOCALID_CAMERA
	special RemoveCameraObject
	msgbox NihaalGallery_Text_Fence, MSGBOX_DEFAULT
	showobjectat LOCALID_SCENIC_GALLERY_JT, MAP_OLDALE_TOWN
	applymovement LOCALID_SCENIC_GALLERY_JT, NihaalGallery_Movement_JTApproach
	waitmovement LOCALID_SCENIC_GALLERY_JT
	applymovement LOCALID_PLAYER, NihaalGallery_Movement_FaceJT
	applymovement LOCALID_SCENIC_GALLERY_NIHAAL, NihaalGallery_Movement_FaceJT
	waitmovement LOCALID_PLAYER
	waitmovement LOCALID_SCENIC_GALLERY_NIHAAL
	msgbox NihaalGallery_Text_JTArrives, MSGBOX_DEFAULT
	msgbox NihaalGallery_Text_JTExplains, MSGBOX_DEFAULT
	msgbox NihaalGallery_Text_NihaalStays, MSGBOX_DEFAULT
	msgbox NihaalGallery_Text_FindSid, MSGBOX_DEFAULT
	setflag FLAG_NIHAAL_GALLERY_DONE
	clearflag FLAG_NIHAAL_GALLERY_PENDING
	setflag FLAG_UNUSED_0x026
	setflag FLAG_NIHAAL_GALLERY_HIDE_CAST
	fadescreen FADE_TO_BLACK
	special NihaalGallery_ClearTownCast
	fadescreen FADE_FROM_BLACK
	releaseall
	end

NihaalGallery_CameraAbort:
	special RemoveCameraObject
NihaalGallery_CastUnavailable:
	special NihaalGallery_ClearTownCast
	msgbox NihaalGallery_Text_Retry, MSGBOX_DEFAULT
	releaseall
	end

NihaalGallery_EventScript_Remote::
	lockall
	msgbox NihaalGallery_Text_Remote, MSGBOX_DEFAULT
	releaseall
	end

NihaalGallery_Movement_FaceJT:
	face_left
	step_end
NihaalGallery_Movement_CameraUp:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end
NihaalGallery_Movement_CameraDown:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end
NihaalGallery_Movement_ApproachFence:
	walk_down
	walk_down
	step_end
NihaalGallery_Movement_Escape:
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end
NihaalGallery_Movement_JTApproach:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_right
	step_end

NihaalGallery_Text_FindEveryone:
	.string "{PLAYER}: There's still nothing in\n"
	.string "the group chat. No one's answering\l"
	.string "your texts.\p"
	.string "NIHAAL: We have to go find these\n"
	.string "guys in person. That's the only way\l"
	.string "we can get a response.\p"
	.string "This could be our last bool.$"
NihaalGallery_Text_GettingText:
	.string "NIHAAL: Hold up, I'm getting a text.$"
NihaalGallery_Text_WhoWasIt:
	.string "{PLAYER}: Who was it?$"
NihaalGallery_Text_ItsMahika:
	.string "NIHAAL: It's MAHIKA. She told me\n"
	.string "to come outside.$"
NihaalGallery_Text_Unfinished:
	.string "{PLAYER}: What? Are you sure about\n"
	.string "th--$"
NihaalGallery_Text_ThisIdiot:
	.string "{PLAYER}: This idiot.$"
NihaalGallery_Text_WhereIsMahika:
	.string "NIHAAL: MAHIKA, where are you?$"
NihaalGallery_Text_Earthquake:
	.string "GALLERY OPERATIVE: DUGTRIO!\n"
	.string "Use EARTHQUAKE!$"
NihaalGallery_Text_Fence:
	.string "NIHAAL: WHAT?! The back fence!\n"
	.string "They destroyed the back fence!\p"
	.string "My parents are going to lose it.\n"
	.string "What am I supposed to do?!$"
NihaalGallery_Text_JTArrives:
	.string "JT: I saw what happened.\n"
	.string "I have an explanation.\p"
	.string "I was a second too late to stop them.$"
NihaalGallery_Text_JTExplains:
	.string "NIHAAL: JT?! Who were those guys?\p"
	.string "JT: THE GALLERY. I've been hunting\n"
	.string "them down. They're targeting all\l"
	.string "of you.\p"
	.string "They're organized. They know your\n"
	.string "plans, and they want to stop the bool.\p"
	.string "{PLAYER}: Then the others could\n"
	.string "be next.\p"
	.string "JT: Exactly. You need to get to them\n"
	.string "before THE GALLERY does.$"
NihaalGallery_Text_NihaalStays:
	.string "NIHAAL: I have to fix this fence\n"
	.string "before my parents find out.\p"
	.string "I'll stay home as remote support.\n"
	.string "But you have to go. Now.$"
NihaalGallery_Text_FindSid:
	.string "NIHAAL: Get to the others before\n"
	.string "THE GALLERY targets them.\p"
	.string "Head to DEWFORD. You've got\n"
	.string "to save SID. Get to him first.\p"
	.string "Find SULLIVAN and his PEEKO.\n"
	.string "They can take you across.\p"
	.string "His cottage is on ROUTE 104,\n"
	.string "south of PETALBURG WOODS.$"
NihaalGallery_Text_Remote:
	.string "NIHAAL: I'm staying home to fix\n"
	.string "the fence before my parents see it.\p"
	.string "I'll be your remote support.\n"
	.string "Get to SID in DEWFORD first.\p"
	.string "Find SULLIVAN and PEEKO at the\n"
	.string "ROUTE 104 cottage, by PETALBURG WOODS.$"
NihaalGallery_Text_Retry:
	.string "The scene couldn't load safely.\n"
	.string "Use the scientist's scene option\l"
	.string "to try again.$"
