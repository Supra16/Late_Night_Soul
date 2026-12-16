TeerthCinema_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TeerthCinema_OnFrame
	.byte 0

TeerthCinema_OnFrame:
	map_script_2 VAR_TEMP_1, 0, TeerthCinema_EventScript_EntranceScene
	.2byte 0

TeerthCinema_EventScript_EntranceScene::
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_TEERTH_USHER_SCENE_DONE, TeerthCinema_EventScript_SceneEnd
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthCinema_EventScript_SceneEnd
	goto_if_unset FLAG_TEERTH_GAME_BALL_RECEIVED, TeerthCinema_EventScript_SceneEnd
	getplayerxy VAR_TEMP_3, VAR_TEMP_4
	goto_if_lt VAR_TEMP_3, 14, TeerthCinema_EventScript_SceneEnd
	goto_if_gt VAR_TEMP_3, 16, TeerthCinema_EventScript_SceneEnd
	goto_if_ne VAR_TEMP_4, 15, TeerthCinema_EventScript_SceneEnd
	lockall
	applymovement 1, TeerthCinema_Movement_UsherApproach
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, TeerthCinema_Movement_FaceUp
	waitmovement 0
	msgbox TeerthCinema_Text_EntranceScene, MSGBOX_DEFAULT
	applymovement 1, TeerthCinema_Movement_UsherReturn
	waitmovement 0
	setflag FLAG_TEERTH_USHER_SCENE_DONE
	releaseall
	end

TeerthCinema_EventScript_SceneEnd:
	end

TeerthCinema_Movement_UsherApproach:
	walk_down
	step_end

TeerthCinema_Movement_UsherReturn:
	walk_up
	face_down
	step_end

TeerthCinema_Movement_FaceUp:
	face_up
	step_end

TeerthCinema_Movement_StepBack:
	walk_down
	step_end

TeerthCinema_EventScript_ProjectionistShout::
	goto_if_set FLAG_TEERTH_PROJECTIONIST_SHOUT_DONE, TeerthCinema_EventScript_SceneEnd
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthCinema_EventScript_SceneEnd
	goto_if_unset FLAG_TEERTH_GAME_BALL_RECEIVED, TeerthCinema_EventScript_SceneEnd
	lockall
	msgbox TeerthCinema_Text_ProjectionistShout, MSGBOX_DEFAULT
	setflag FLAG_TEERTH_PROJECTIONIST_SHOUT_DONE
	releaseall
	end

TeerthCinema_Text_EntranceScene:
	.string "USHER: Oh, thank goodness! The\n"
	.string "ANACONDA music video is stuck on\n"
	.string "the projector!\p"
	.string "TEERTH mustn't find out, or he'll\n"
	.string "stay here and neglect his duties!\p"
	.string "Please, fix it before he sees it!$"

TeerthCinema_Text_ProjectionistShout:
	.string "PROJECTIONIST: Hey! Please fix it\n"
	.string "quickly!\p"
	.string "I can't stand wiping up another of\n"
	.string "TEERTH's white messes!$"

TeerthCinema_Text_NoMovies:
	.string "No movies are playing right now.$"

TeerthCinema_EventScript_Hallway::
	lockall
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthCinema_EventScript_EnterProjector
	goto_if_set FLAG_TEERTH_ASHNA_DEFEATED, TeerthCinema_EventScript_EnterProjector
	goto_if_unset FLAG_TEERTH_GAME_BALL_RECEIVED, TeerthCinema_EventScript_HallwayNeedBall
TeerthCinema_EventScript_EnterProjector:
	warp MAP_TEERTH_PROJECTOR, 5, 15
	waitstate
	releaseall
	end

TeerthCinema_EventScript_HallwayNeedBall:
	msgbox TeerthCinema_Text_NoMovies, MSGBOX_DEFAULT
	applymovement OBJ_EVENT_ID_PLAYER, TeerthCinema_Movement_StepBack
	waitmovement 0
	releaseall
	end

TeerthCinema_EventScript_Exit::
	lockall
	warp MAP_TEERTH_PARKING, 8, 9
	waitstate
	releaseall
	end

TeerthCinema_EventScript_Tickets::
	msgbox TeerthCinema_Text_Tickets, MSGBOX_SIGN
	end

TeerthCinema_EventScript_ConcessionsWorker::
	msgbox TeerthCinema_Text_ConcessionsWorker, MSGBOX_NPC
	end

TeerthCinema_EventScript_ConcessionsCounter::
	msgbox TeerthCinema_Text_ConcessionsWorker, MSGBOX_SIGN
	end

TeerthCinema_EventScript_ClosedHallway::
	msgbox TeerthCinema_Text_ClosedHallway, MSGBOX_SIGN
	end

TeerthCinema_Text_ClosedHallway:
	.string "This hallway is closed for cleaning.$"

TeerthCinema_Text_Arcade:
	.string "The arcade machines flash and beep.$"

TeerthCinema_Text_Tickets:
	.string "The ticket booth is ready for the\n"
	.string "next showing.$"

TeerthCinema_Text_Concessions:
	.string "Popcorn, candy, and soda line the\n"
	.string "concessions counter.$"

TeerthCinema_Text_ConcessionsWorker:
	.string "Welcome! Popcorn and drinks are\n"
	.string "ready for the next show.$"

TeerthCinema_EventScript_Usher::
	lock
	faceplayer
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthCinema_EventScript_UsherAfter
	goto_if_unset FLAG_TEERTH_GAME_BALL_RECEIVED, TeerthCinema_EventScript_UsherBefore
	msgbox TeerthCinema_Text_Usher, MSGBOX_DEFAULT
	release
	end

TeerthCinema_EventScript_UsherBefore:
	msgbox TeerthCinema_Text_UsherBefore, MSGBOX_DEFAULT
	release
	end

TeerthCinema_EventScript_UsherAfter:
	msgbox TeerthCinema_Text_UsherAfter, MSGBOX_DEFAULT
	release
	end

TeerthCinema_EventScript_Projectionist::
	lockall
	faceplayer
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthCinema_EventScript_ProjectionistAfter
	goto_if_unset FLAG_TEERTH_GAME_BALL_RECEIVED, TeerthCinema_EventScript_ProjectionistNeedBall
	msgbox TeerthCinema_Text_Projectionist, MSGBOX_DEFAULT
	releaseall
	end

TeerthCinema_EventScript_ProjectionistAfter:
	msgbox TeerthCinema_Text_ProjectionistAfter, MSGBOX_DEFAULT
	releaseall
	end

TeerthCinema_EventScript_ProjectionistNeedBall:
	msgbox TeerthCinema_Text_NoMovies, MSGBOX_DEFAULT
	releaseall
	end

TeerthCinema_EventScript_Patron::
	lock
	faceplayer
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthCinema_EventScript_PatronAfter
	goto_if_unset FLAG_TEERTH_GAME_BALL_RECEIVED, TeerthCinema_EventScript_PatronBefore
	msgbox TeerthCinema_Text_Patron, MSGBOX_DEFAULT
	release
	end

TeerthCinema_EventScript_PatronBefore:
	msgbox TeerthCinema_Text_PatronBefore, MSGBOX_DEFAULT
	release
	end

TeerthCinema_EventScript_PatronAfter:
	msgbox TeerthCinema_Text_PatronAfter, MSGBOX_DEFAULT
	release
	end

TeerthCinema_EventScript_Manual::
	msgbox TeerthCinema_Text_Arcade, MSGBOX_SIGN
	end

TeerthCinema_EventScript_Screen::
	msgbox TeerthCinema_Text_Concessions, MSGBOX_SIGN
	end

TeerthCinema_EventScript_Projector::
	lockall
	goto_if_set FLAG_TEERTH_PROJECTOR_FIXED, TeerthCinema_EventScript_ProjectorAfter
	msgbox TeerthCinema_Text_FindAshna, MSGBOX_DEFAULT
	releaseall
	end

TeerthCinema_EventScript_ProjectorAfter:
	msgbox TeerthCinema_Text_ProjectorAfter, MSGBOX_DEFAULT
	releaseall
	end

TeerthCinema_Text_UsherBefore:
	.string "Welcome to Montgomery Cinemas!\n"
	.string "We hope you enjoy the next show.$"

TeerthCinema_Text_Usher:
	.string "Welcome to Montgomery Cinemas!\p"
	.string "Our projector is stuck looping the\n"
	.string "ANACONDA music video.\p"
	.string "We're worried TEERTH will forget the\n"
	.string "gym if he stays for every repeat!$"

TeerthCinema_Text_UsherAfter:
	.string "The show's over, and TEERTH can\n"
	.string "get back to the gym. Thank you!$"

TeerthCinema_Text_Projectionist:
	.string "That old projector won't stop!\p"
	.string "ASHNA is in the projection room.\n"
	.string "Maybe she knows what's wrong.$"

TeerthCinema_Text_FindAshna:
	.string "ASHNA is in the projection room.\n"
	.string "You'll have to talk to her first.$"

TeerthCinema_Text_ProjectionistAfter:
	.string "The reel is safe, and the motor's\n"
	.string "finally quiet. Nice work!$"

TeerthCinema_Text_PatronBefore:
	.string "I love watching movies on the big\n"
	.string "screen with a bag of popcorn.$"

TeerthCinema_Text_Patron:
	.string "The staff are worried about extra\n"
	.string "cleaning after all these encores.\p"
	.string "Popcorn gets everywhere when a\n"
	.string "crowd gets carried away!$"

TeerthCinema_Text_PatronAfter:
	.string "One last sweep, and these old seats\n"
	.string "will be ready for the next show.$"

TeerthCinema_Text_Manual:
	.string "PROJECTOR SERVICE CARD\p"
	.string "1. Close the shutter to protect\n"
	.string "   the film from the lamp.\n"
	.string "2. Leave the motor running.\n"
	.string "3. Release the loop catch.\p"
	.string "If interrupted, start over.$"

TeerthCinema_Text_Screen:
	.string "The ANACONDA music video loops on\n"
	.string "the old cinema screen yet again.$"

TeerthCinema_Text_ScreenAfter:
	.string "The screen is dark, ready for the\n"
	.string "next feature.$"

TeerthCinema_Text_FirstChoice:
	.string "The projector rattles through\n"
	.string "another encore.\p"
	.string "Close the shutter first?$"

TeerthCinema_Text_SecondChoice:
	.string "The shutter is closed.\p"
	.string "Stop the motor now?$"

TeerthCinema_Text_ThirdChoice:
	.string "The motor is still running.\p"
	.string "Release the loop catch?$"

TeerthCinema_Text_WrongChoice:
	.string "The mechanism clicks back to its\n"
	.string "starting position. The loop goes on.\p"
	.string "Perhaps the service card can help.$"

TeerthCinema_Text_Fixed:
	.string "The catch releases! The reel rolls\n"
	.string "free and the projector winds down.\p"
	.string "The ANACONDA encore is over!$"

TeerthCinema_Text_ProjectorAfter:
	.string "The projector is quiet. The reel\n"
	.string "is ready to be changed.$"
