TitosDeli_PlayerToCenter:
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	call_if_eq VAR_TEMP_2, 12, TitosDeli_PlayerFrom12
	call_if_eq VAR_TEMP_2, 13, TitosDeli_PlayerFrom13
	call_if_eq VAR_TEMP_2, 14, TitosDeli_PlayerFrom14
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	return

TitosDeli_PlayerFrom12:
	applymovement LOCALID_PLAYER, TitosDeli_Movement_PlayerFrom12
	waitmovement 0
	return

TitosDeli_PlayerFrom13:
	applymovement LOCALID_PLAYER, TitosDeli_Movement_PlayerFrom13
	waitmovement 0
	return

TitosDeli_PlayerFrom14:
	applymovement LOCALID_PLAYER, TitosDeli_Movement_PlayerFrom14
	waitmovement 0
	return

TitosDeli_Movement_PlayerFrom12:
	walk_down
	walk_down
	walk_down
	step_end

TitosDeli_Movement_PlayerFrom13:
	walk_down
	walk_left
	walk_down
	walk_down
	step_end

TitosDeli_Movement_PlayerFrom14:
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

TitosDeli_Dance:
	setvar VAR_TEMP_4, 0
	msgbox TitosDeli_Text_Parade, MSGBOX_DEFAULT
	closemessage
	call TitosDeli_PlayerToCenter
	setmetatileinrange 18, 7, 18, 7, 0x256, FALSE, 3
	special DrawWholeMapView
	clearflag FLAG_TEMP_4
	addobject LOCALID_TITOS_DANCER1
	addobject LOCALID_TITOS_DANCER2
	addobject LOCALID_TITOS_DANCER3
	addobject LOCALID_TITOS_DANCER4
	addobject LOCALID_TITOS_DANCER5
	addobject LOCALID_TITOS_DANCER6
	playse SE_DING_DONG
	call TitosDeli_DanceEnter
	playmoncry SPECIES_LUDICOLO, CRY_MODE_NORMAL
	call TitosDeli_DanceStepAll
	msgbox TitosDeli_Text_Chant1, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TEETER_DANCE
	call TitosDeli_DanceOrbitCW
	msgbox TitosDeli_Text_Chant2, MSGBOX_DEFAULT
	closemessage
	playse SE_M_TEETER_DANCE
	call TitosDeli_DanceOrbitCCW
	playmoncry SPECIES_LUDICOLO, CRY_MODE_NORMAL
	call TitosDeli_DanceStepAll
	msgbox TitosDeli_Text_Chant3, MSGBOX_DEFAULT
	closemessage
	playse SE_RG_POKE_JUMP_SUCCESS
	call TitosDeli_DanceBowAll
	call TitosDeli_CopyAllDancersToPerm
	return

TitosDeli_CopyAllDancersToPerm:
	copyobjectxytoperm LOCALID_TITOS_DANCER1
	copyobjectxytoperm LOCALID_TITOS_DANCER2
	copyobjectxytoperm LOCALID_TITOS_DANCER3
	copyobjectxytoperm LOCALID_TITOS_DANCER4
	copyobjectxytoperm LOCALID_TITOS_DANCER5
	copyobjectxytoperm LOCALID_TITOS_DANCER6
	return

TitosDeli_ResetAllDancersPerm:
	setobjectxyperm LOCALID_TITOS_DANCER1, 17, 5
	setobjectxyperm LOCALID_TITOS_DANCER2, 16, 5
	setobjectxyperm LOCALID_TITOS_DANCER3, 15, 5
	setobjectxyperm LOCALID_TITOS_DANCER4, 14, 5
	setobjectxyperm LOCALID_TITOS_DANCER5, 13, 5
	setobjectxyperm LOCALID_TITOS_DANCER6, 12, 5
	return

TitosDeli_EndDance:
	lockall
	goto_if_set FLAG_TEMP_4, TitosDeli_CloseKitchenGate
	call_if_eq VAR_TEMP_4, 1, TitosDeli_StallExit4
	call_if_eq VAR_TEMP_4, 2, TitosDeli_StallExit2
	setflag FLAG_TEMP_4
	call TitosDeli_ResetAllDancersPerm
	setvar VAR_TEMP_4, 3
TitosDeli_CloseKitchenGate:
	setmetatileinrange 18, 7, 18, 7, 0x2E3, TRUE, 3
	special DrawWholeMapView
	return

TitosDeli_DanceEnter:
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_Enter1
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_Enter2
	applymovement LOCALID_TITOS_DANCER3, TitosDeli_Movement_Enter3
	applymovement LOCALID_TITOS_DANCER4, TitosDeli_Movement_Enter4
	applymovement LOCALID_TITOS_DANCER5, TitosDeli_Movement_Enter5
	applymovement LOCALID_TITOS_DANCER6, TitosDeli_Movement_Enter6
	waitmovement 0
	return

TitosDeli_Movement_Enter1:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	face_up
	step_end

TitosDeli_Movement_Enter2:
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	face_up
	step_end

TitosDeli_Movement_Enter3:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_right
	step_end

TitosDeli_Movement_Enter4:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_left
	step_end

TitosDeli_Movement_Enter5:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	step_end

TitosDeli_Movement_Enter6:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	step_end

TitosDeli_DanceStepAll:
	applymovement LOCALID_PLAYER, TitosDeli_Movement_PlayerSpin
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_StepRight
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_StepLeft
	applymovement LOCALID_TITOS_DANCER3, TitosDeli_Movement_StepRight
	applymovement LOCALID_TITOS_DANCER4, TitosDeli_Movement_StepLeft
	applymovement LOCALID_TITOS_DANCER5, TitosDeli_Movement_StepLeft
	applymovement LOCALID_TITOS_DANCER6, TitosDeli_Movement_StepRight
	waitmovement 0
	return

TitosDeli_DanceOrbitCW:
	applymovement LOCALID_PLAYER, TitosDeli_Movement_PlayerSpinCW
	applymovement LOCALID_TITOS_DANCER5, TitosDeli_Movement_OrbitCW5
	applymovement LOCALID_TITOS_DANCER6, TitosDeli_Movement_OrbitCW6
	applymovement LOCALID_TITOS_DANCER4, TitosDeli_Movement_OrbitCW4
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_OrbitCW2
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_OrbitCW1
	applymovement LOCALID_TITOS_DANCER3, TitosDeli_Movement_OrbitCW3
	waitmovement 0
	return

TitosDeli_Movement_OrbitCW5:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	face_left
	step_end

TitosDeli_Movement_OrbitCW6:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	face_left
	step_end

TitosDeli_Movement_OrbitCW4:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	face_up
	step_end

TitosDeli_Movement_OrbitCW2:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	face_right
	step_end

TitosDeli_Movement_OrbitCW1:
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_right
	step_end

TitosDeli_Movement_OrbitCW3:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	face_down
	step_end

TitosDeli_DanceOrbitCCW:
	applymovement LOCALID_PLAYER, TitosDeli_Movement_PlayerSpinCCW
	applymovement LOCALID_TITOS_DANCER5, TitosDeli_Movement_OrbitCCW5
	applymovement LOCALID_TITOS_DANCER6, TitosDeli_Movement_OrbitCCW6
	applymovement LOCALID_TITOS_DANCER4, TitosDeli_Movement_OrbitCCW4
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_OrbitCCW2
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_OrbitCCW1
	applymovement LOCALID_TITOS_DANCER3, TitosDeli_Movement_OrbitCCW3
	waitmovement 0
	return

TitosDeli_Movement_OrbitCCW5:
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	face_down
	step_end

TitosDeli_Movement_OrbitCCW6:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	face_down
	step_end

TitosDeli_Movement_OrbitCCW4:
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	face_left
	step_end

TitosDeli_Movement_OrbitCCW2:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	face_up
	step_end

TitosDeli_Movement_OrbitCCW1:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	face_up
	step_end

TitosDeli_Movement_OrbitCCW3:
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	face_right
	step_end

TitosDeli_DanceBowAll:
	applymovement LOCALID_PLAYER, TitosDeli_Movement_PlayerHop
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_BowUp
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_BowUp
	applymovement LOCALID_TITOS_DANCER3, TitosDeli_Movement_BowRight
	applymovement LOCALID_TITOS_DANCER4, TitosDeli_Movement_BowLeft
	applymovement LOCALID_TITOS_DANCER5, TitosDeli_Movement_BowDown
	applymovement LOCALID_TITOS_DANCER6, TitosDeli_Movement_BowDown
	waitmovement 0
	return

@ Pair 1: D5 (11,9) & D6 (13,9) -> (11,10) & (13,10)
TitosDeli_Pair1Approach:
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_TITOS_DANCER5, TitosDeli_Movement_Pair1App
	applymovement LOCALID_TITOS_DANCER6, TitosDeli_Movement_Pair1App
	waitmovement 0
	playmoncry SPECIES_LUDICOLO, CRY_MODE_NORMAL
	copyobjectxytoperm LOCALID_TITOS_DANCER5
	copyobjectxytoperm LOCALID_TITOS_DANCER6
	return

TitosDeli_Movement_Pair1App:
	walk_down
	jump_in_place_down
	step_end

TitosDeli_Pair1Exit:
	applymovement LOCALID_TITOS_DANCER5, TitosDeli_Movement_PairExitLeft
	applymovement LOCALID_TITOS_DANCER6, TitosDeli_Movement_PairExitRight
	waitmovement 0
	removeobject LOCALID_TITOS_DANCER5
	removeobject LOCALID_TITOS_DANCER6
	setobjectxyperm LOCALID_TITOS_DANCER5, 13, 5
	setobjectxyperm LOCALID_TITOS_DANCER6, 12, 5
	setvar VAR_TEMP_4, 1
	return

@ Brief dance with remaining 4: D3 (10,11), D4 (14,11), D1 (11,13), D2 (13,13)
TitosDeli_DanceRemaining4:
	playse SE_M_TEETER_DANCE
	applymovement LOCALID_PLAYER, TitosDeli_Movement_PlayerSpin
	applymovement LOCALID_TITOS_DANCER3, TitosDeli_Movement_Rem4Out3
	applymovement LOCALID_TITOS_DANCER4, TitosDeli_Movement_Rem4Out4
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_Rem4Out1
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_Rem4Out2
	waitmovement 0
	msgbox TitosDeli_Text_BetweenChant1, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_LUDICOLO, CRY_MODE_NORMAL
	applymovement LOCALID_PLAYER, TitosDeli_Movement_PlayerHop
	applymovement LOCALID_TITOS_DANCER3, TitosDeli_Movement_Rem4Back3
	applymovement LOCALID_TITOS_DANCER4, TitosDeli_Movement_Rem4Back4
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_Rem4Back1
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_Rem4Back2
	waitmovement 0
	return

TitosDeli_Movement_Rem4Out3:
	walk_fast_up
	walk_fast_up
	jump_in_place_right
	step_end

TitosDeli_Movement_Rem4Back3:
	walk_fast_down
	walk_fast_down
	face_right
	step_end

TitosDeli_Movement_Rem4Out4:
	walk_fast_down
	walk_fast_down
	jump_in_place_left
	step_end

TitosDeli_Movement_Rem4Back4:
	walk_fast_up
	walk_fast_up
	face_left
	step_end

TitosDeli_Movement_Rem4Out1:
	walk_fast_left
	walk_fast_up
	jump_in_place_right
	step_end

TitosDeli_Movement_Rem4Back1:
	walk_fast_down
	walk_fast_right
	face_up
	step_end

TitosDeli_Movement_Rem4Out2:
	walk_fast_left
	walk_fast_left
	jump_in_place_up
	step_end

TitosDeli_Movement_Rem4Back2:
	walk_fast_right
	walk_fast_right
	face_up
	step_end

@ Pair 2: D3 (10,11) & D4 (14,11) -> (11,10) & (13,10)
TitosDeli_Pair2Approach:
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_TITOS_DANCER3, TitosDeli_Movement_Pair2AppL
	applymovement LOCALID_TITOS_DANCER4, TitosDeli_Movement_Pair2AppR
	waitmovement 0
	playmoncry SPECIES_LUDICOLO, CRY_MODE_NORMAL
	copyobjectxytoperm LOCALID_TITOS_DANCER3
	copyobjectxytoperm LOCALID_TITOS_DANCER4
	copyobjectxytoperm LOCALID_TITOS_DANCER1
	copyobjectxytoperm LOCALID_TITOS_DANCER2
	return

TitosDeli_Movement_Pair2AppL:
	walk_up
	walk_right
	jump_in_place_down
	step_end

TitosDeli_Movement_Pair2AppR:
	walk_up
	walk_left
	jump_in_place_down
	step_end

TitosDeli_Pair2Exit:
	applymovement LOCALID_TITOS_DANCER3, TitosDeli_Movement_PairExitLeft
	applymovement LOCALID_TITOS_DANCER4, TitosDeli_Movement_PairExitRight
	waitmovement 0
	removeobject LOCALID_TITOS_DANCER3
	removeobject LOCALID_TITOS_DANCER4
	setobjectxyperm LOCALID_TITOS_DANCER3, 15, 5
	setobjectxyperm LOCALID_TITOS_DANCER4, 14, 5
	setvar VAR_TEMP_4, 2
	return

@ Brief dance with remaining 2: D1 (11,13) & D2 (13,13)
TitosDeli_DanceRemaining2:
	playse SE_M_TEETER_DANCE
	applymovement LOCALID_PLAYER, TitosDeli_Movement_PlayerSpin
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_Rem2Out1
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_Rem2Out2
	waitmovement 0
	msgbox TitosDeli_Text_BetweenChant2, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_LUDICOLO, CRY_MODE_NORMAL
	applymovement LOCALID_PLAYER, TitosDeli_Movement_PlayerHop
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_Rem2Back1
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_Rem2Back2
	waitmovement 0
	return

TitosDeli_Movement_Rem2Out1:
	walk_fast_left
	walk_fast_up
	jump_in_place_right
	step_end

TitosDeli_Movement_Rem2Back1:
	walk_fast_down
	walk_fast_right
	face_up
	step_end

TitosDeli_Movement_Rem2Out2:
	walk_fast_right
	walk_fast_up
	jump_in_place_left
	step_end

TitosDeli_Movement_Rem2Back2:
	walk_fast_down
	walk_fast_left
	face_up
	step_end

@ Pair 3: D1 (11,13) & D2 (13,13) -> (11,10) & (13,10)
TitosDeli_Pair3Approach:
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_Pair3AppL
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_Pair3AppR
	waitmovement 0
	playmoncry SPECIES_LUDICOLO, CRY_MODE_NORMAL
	copyobjectxytoperm LOCALID_TITOS_DANCER1
	copyobjectxytoperm LOCALID_TITOS_DANCER2
	return

TitosDeli_Movement_Pair3AppL:
	walk_left
	walk_up
	walk_up
	walk_up
	walk_right
	jump_in_place_down
	step_end

TitosDeli_Movement_Pair3AppR:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_left
	jump_in_place_down
	step_end

TitosDeli_Pair3Exit:
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_PairExitLeft
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_PairExitRight
	waitmovement 0
	removeobject LOCALID_TITOS_DANCER1
	removeobject LOCALID_TITOS_DANCER2
	setobjectxyperm LOCALID_TITOS_DANCER1, 17, 5
	setobjectxyperm LOCALID_TITOS_DANCER2, 16, 5
	setvar VAR_TEMP_4, 3
	return

@ Shared exit paths for a defeated pair at (11,10) & (13,10) -> kitchen (18,5) & (17,5)
TitosDeli_Movement_PairExitLeft:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

TitosDeli_Movement_PairExitRight:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	step_end

@ Graceful exit if the player runs out of two usable Pokemon mid-gauntlet
TitosDeli_StallExit4:
	applymovement LOCALID_TITOS_DANCER4, TitosDeli_Movement_StallExit4
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_StallExit2
	applymovement LOCALID_TITOS_DANCER3, TitosDeli_Movement_StallExit3
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_StallExit1
	waitmovement 0
	removeobject LOCALID_TITOS_DANCER1
	removeobject LOCALID_TITOS_DANCER2
	removeobject LOCALID_TITOS_DANCER3
	removeobject LOCALID_TITOS_DANCER4
	return

TitosDeli_StallExit2:
	applymovement LOCALID_TITOS_DANCER2, TitosDeli_Movement_StallExit2
	applymovement LOCALID_TITOS_DANCER1, TitosDeli_Movement_StallExit1
	waitmovement 0
	removeobject LOCALID_TITOS_DANCER1
	removeobject LOCALID_TITOS_DANCER2
	return

TitosDeli_Movement_StallExit4:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

TitosDeli_Movement_StallExit2:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

TitosDeli_Movement_StallExit3:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

TitosDeli_Movement_StallExit1:
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	step_end

TitosDeli_Movement_PlayerSpin:
	walk_in_place_faster_right
	walk_in_place_faster_down
	walk_in_place_faster_left
	walk_in_place_faster_up
	jump_in_place_up
	step_end

TitosDeli_Movement_PlayerSpinCW:
	walk_in_place_faster_up
	delay_8
	walk_in_place_faster_right
	delay_8
	walk_in_place_faster_down
	delay_8
	walk_in_place_faster_left
	delay_8
	walk_in_place_faster_up
	step_end

TitosDeli_Movement_PlayerSpinCCW:
	walk_in_place_faster_up
	delay_8
	walk_in_place_faster_left
	delay_8
	walk_in_place_faster_down
	delay_8
	walk_in_place_faster_right
	delay_8
	walk_in_place_faster_up
	step_end

TitosDeli_Movement_PlayerHop:
	jump_in_place_up
	delay_16
	jump_in_place_up
	step_end

TitosDeli_Movement_StepLeft:
	walk_in_place_faster_left
	walk_in_place_faster_up
	walk_in_place_faster_right
	walk_in_place_faster_down
	jump_in_place_down
	step_end

TitosDeli_Movement_StepRight:
	walk_in_place_faster_right
	walk_in_place_faster_down
	walk_in_place_faster_left
	walk_in_place_faster_up
	jump_in_place_up
	step_end

TitosDeli_Movement_BowDown:
	face_down
	jump_in_place_down
	delay_16
	jump_in_place_down
	step_end

TitosDeli_Movement_BowUp:
	face_up
	jump_in_place_up
	delay_16
	jump_in_place_up
	step_end

TitosDeli_Movement_BowLeft:
	face_left
	jump_in_place_left
	delay_16
	jump_in_place_left
	step_end

TitosDeli_Movement_BowRight:
	face_right
	jump_in_place_right
	delay_16
	jump_in_place_right
	step_end
