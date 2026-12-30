TitosDeli_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TitosDeli_OnTransition
	.byte 0

TitosDeli_OnTransition:
	setflag FLAG_TEMP_4
	end

TitosDeli_EventScript_Cashier::
	lockall
	faceplayer
	goto TitosDeli_OfferChallenge

TitosDeli_EventScript_CashierCounter::
	lockall
TitosDeli_OfferChallenge:
	call_if_set FLAG_TITOS_GREEN_EARNED, TitosDeli_ClaimGreen
	call_if_set FLAG_TITOS_RED_EARNED, TitosDeli_ClaimRed
	msgbox TitosDeli_Text_Challenge, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, TitosDeli_ChallengeEnd
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, TitosDeli_NeedTwo
	message TitosDeli_Text_ChooseSauce
	waitmessage
	dynmultipush TitosDeli_Text_Green, 0
	dynmultipush TitosDeli_Text_Red, 1
	dynmultipush TitosDeli_Text_Cancel, 2
	dynmultistack 12, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ge VAR_RESULT, 2, TitosDeli_ChallengeEnd
	copyvar VAR_TEMP_1, VAR_RESULT
	call TitosDeli_Dance
	goto_if_eq VAR_TEMP_1, 1, TitosDeli_RedChallenge
	goto TitosDeli_GreenChallenge

TitosDeli_NeedTwo:
	msgbox TitosDeli_Text_NeedTwo, MSGBOX_DEFAULT
TitosDeli_ChallengeEnd:
	closemessage
	releaseall
	end

	.macro titosround trainer
	setwildbattle SPECIES_LUDICOLO, 1, ITEM_NONE, SPECIES_LUDICOLO, 1, ITEM_NONE
	setvar VAR_0x8004, \trainer
	callnative TitosDeli_PreparePair
	dowildbattle
	lockall
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, TitosDeli_ChallengeStalled
	.endm

TitosDeli_GreenChallenge:
	call TitosDeli_Pair1Approach
	msgbox TitosDeli_Text_RoundOne, MSGBOX_DEFAULT
	closemessage
	titosround TRAINER_TITOS_GREEN_1
	call TitosDeli_Pair1Exit
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, TitosDeli_ChallengeStalled
	call TitosDeli_DanceRemaining4
	call TitosDeli_Pair2Approach
	msgbox TitosDeli_Text_RoundTwo, MSGBOX_DEFAULT
	closemessage
	titosround TRAINER_TITOS_GREEN_2
	call TitosDeli_Pair2Exit
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, TitosDeli_ChallengeStalled
	call TitosDeli_DanceRemaining2
	call TitosDeli_Pair3Approach
	msgbox TitosDeli_Text_RoundThree, MSGBOX_DEFAULT
	closemessage
	titosround TRAINER_TITOS_GREEN_3
	call TitosDeli_Pair3Exit
	setflag FLAG_TITOS_GREEN_EARNED
	call TitosDeli_EndDance
	msgbox TitosDeli_Text_GreenWin, MSGBOX_DEFAULT
	call TitosDeli_ClaimGreen
	goto TitosDeli_ChallengeEnd

TitosDeli_RedChallenge:
	call TitosDeli_Pair1Approach
	msgbox TitosDeli_Text_RoundOne, MSGBOX_DEFAULT
	closemessage
	titosround TRAINER_TITOS_RED_1
	call TitosDeli_Pair1Exit
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, TitosDeli_ChallengeStalled
	call TitosDeli_DanceRemaining4
	call TitosDeli_Pair2Approach
	msgbox TitosDeli_Text_RoundTwo, MSGBOX_DEFAULT
	closemessage
	titosround TRAINER_TITOS_RED_2
	call TitosDeli_Pair2Exit
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, TitosDeli_ChallengeStalled
	call TitosDeli_DanceRemaining2
	call TitosDeli_Pair3Approach
	msgbox TitosDeli_Text_RoundThree, MSGBOX_DEFAULT
	closemessage
	titosround TRAINER_TITOS_RED_3
	call TitosDeli_Pair3Exit
	setflag FLAG_TITOS_RED_EARNED
	call TitosDeli_EndDance
	msgbox TitosDeli_Text_RedWin, MSGBOX_DEFAULT
	call TitosDeli_ClaimRed
	goto TitosDeli_ChallengeEnd

TitosDeli_ChallengeStalled:
	call TitosDeli_EndDance
	msgbox TitosDeli_Text_RetryWithTwo, MSGBOX_DEFAULT
	goto TitosDeli_ChallengeEnd

TitosDeli_ClaimGreen:
	goto_if_set FLAG_TITOS_GREEN_CLAIMED, TitosDeli_PrizeDone
	givemon SPECIES_LOMBRE, 25
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, TitosDeli_PrizeNoRoom
	setflag FLAG_TITOS_GREEN_CLAIMED
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, TitosDeli_LombreToPC
	msgbox TitosDeli_Text_LombrePrize, MSGBOX_DEFAULT
	return

TitosDeli_LombreToPC:
	msgbox TitosDeli_Text_LombreToPC, MSGBOX_DEFAULT
	return

TitosDeli_ClaimRed:
	goto_if_set FLAG_TITOS_RED_CLAIMED, TitosDeli_PrizeDone
	givemon SPECIES_LUDICOLO, 55, item=ITEM_LIFE_ORB, nature=NATURE_MODEST, abilityNum=0, hpEv=4, speedEv=252, spAtkEv=252, hpIv=31, atkIv=0, defIv=31, speedIv=31, spAtkIv=31, spDefIv=31, move1=MOVE_HYDRO_PUMP, move2=MOVE_GIGA_DRAIN, move3=MOVE_ICE_BEAM, move4=MOVE_PROTECT
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, TitosDeli_PrizeNoRoom
	setflag FLAG_TITOS_RED_CLAIMED
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, TitosDeli_LudicoloToPC
	msgbox TitosDeli_Text_LudicoloPrize, MSGBOX_DEFAULT
	return

TitosDeli_LudicoloToPC:
	msgbox TitosDeli_Text_LudicoloToPC, MSGBOX_DEFAULT
	return

TitosDeli_PrizeNoRoom:
	msgbox TitosDeli_Text_PrizeNoRoom, MSGBOX_DEFAULT
TitosDeli_PrizeDone:
	return

TitosDeli_EventScript_Menu::
	msgbox TitosDeli_Text_Menu, MSGBOX_SIGN
	end

TitosDeli_EventScript_Cook::
	msgbox TitosDeli_Text_Cook, MSGBOX_NPC
	end

TitosDeli_EventScript_DinerWest::
	msgbox TitosDeli_Text_DinerWest, MSGBOX_SIGN
	end

TitosDeli_EventScript_DinerEast::
	msgbox TitosDeli_Text_DinerEast, MSGBOX_SIGN
	end

TitosDeli_EventScript_Vending::
	lockall
	showmoneybox 0, 0
TitosDeli_ChooseDrink:
	message TitosDeli_Text_ChooseDrink
	waitmessage
	dynmultipush TitosDeli_Text_Water, 0
	dynmultipush TitosDeli_Text_Soda, 1
	dynmultipush TitosDeli_Text_Lemonade, 2
	dynmultipush TitosDeli_Text_Milk, 3
	dynmultipush TitosDeli_Text_Cancel, 4
	dynmultistack 13, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, TitosDeli_BuyWater
	case 1, TitosDeli_BuySoda
	case 2, TitosDeli_BuyLemonade
	case 3, TitosDeli_BuyMilk
	hidemoneybox
	closemessage
	releaseall
	end

	.macro titosvend label, item, price
\label:
	checkmoney \price
	goto_if_eq VAR_RESULT, FALSE, TitosDeli_NotEnoughMoney
	additem \item
	goto_if_eq VAR_RESULT, FALSE, TitosDeli_BagFull
	removemoney \price
	bufferitemname STR_VAR_1, \item
	goto TitosDeli_DrinkReceived
	.endm

	titosvend TitosDeli_BuyWater, ITEM_FRESH_WATER, 200
	titosvend TitosDeli_BuySoda, ITEM_SODA_POP, 300
	titosvend TitosDeli_BuyLemonade, ITEM_LEMONADE, 350
	titosvend TitosDeli_BuyMilk, ITEM_MOOMOO_MILK, 500

TitosDeli_DrinkReceived:
	updatemoneybox
	playse SE_VEND
	msgbox TitosDeli_Text_DrinkReceived, MSGBOX_DEFAULT
	goto TitosDeli_ChooseDrink

TitosDeli_NotEnoughMoney:
	msgbox TitosDeli_Text_NotEnoughMoney, MSGBOX_DEFAULT
	goto TitosDeli_ChooseDrink

TitosDeli_BagFull:
	msgbox gText_TheBagIsFull, MSGBOX_DEFAULT
	goto TitosDeli_ChooseDrink

TitosDeli_Text_Challenge:
	.string "Welcome to TITO'S!\p"
	.string "Want to take on our CHILAQUILES\n"
	.string "CHALLENGE?$"

TitosDeli_Text_ChooseSauce:
	.string "Pick your sauce.\n"
	.string "How much heat can you take?$"

TitosDeli_Text_Green:
	.string "Green Sauce$"

TitosDeli_Text_Red:
	.string "Red Sauce$"

TitosDeli_Text_NeedTwo:
	.string "Bring two POKéMON that can battle.\n"
	.string "We serve this in pairs.$"

TitosDeli_Text_RetryWithTwo:
	.string "You're down to one that can battle.\p"
	.string "Heal up and come back whenever\n"
	.string "you're ready for another plate.$"

TitosDeli_Text_Parade:
	.string "Kitchen! Six on the floor!\n"
	.string "Give them the house special.$"

TitosDeli_Text_Chant1:
	.string "LUDI! LUDI!$"

TitosDeli_Text_Chant2:
	.string "CO-LO! CO-LO!$"

TitosDeli_Text_Chant3:
	.string "LUDI-LUDI-CO-LO!\n"
	.string "¡A BAILAR!$"

TitosDeli_Text_BetweenChant1:
	.string "LUDI-CO! LUDI-CO!\n"
	.string "Keep the beat going!$"

TitosDeli_Text_BetweenChant2:
	.string "CO-LO! CO-LO!\n"
	.string "Last two on the floor!$"

TitosDeli_Text_RoundOne:
	.string "First pair!\n"
	.string "Ludi-ludi-colo!$"

TitosDeli_Text_RoundTwo:
	.string "Second pair!\n"
	.string "Ludi-colo-colo!$"

TitosDeli_Text_RoundThree:
	.string "Final pair!\n"
	.string "LUDI-LUDI-CO-LO!$"

TitosDeli_Text_RoundDefeat:
	.string "Ludi-ludi-colo!$"

TitosDeli_Text_GreenWin:
	.string "Congratulations on beating the\n"
	.string "CHILAQUILES CHALLENGE!\p"
	.string "You handled the Green Sauce like\n"
	.string "a regular.\p"
	.string "As a reward, here's a free\n"
	.string "LOMBRE - to-go!$"

TitosDeli_Text_RedWin:
	.string "Congratulations on beating the\n"
	.string "Red Sauce CHILAQUILES CHALLENGE!\p"
	.string "Whoa... that was a lot of heat to\n"
	.string "handle. Hardly anyone clears it!\p"
	.string "As a reward, take a free\n"
	.string "LUDICOLO - to-go!$"

TitosDeli_Text_LombrePrize:
	.string "You received LOMBRE!$"

TitosDeli_Text_LombreToPC:
	.string "Your LOMBRE was sent to the PC.$"

TitosDeli_Text_LudicoloPrize:
	.string "You received LUDICOLO!\n"
	.string "It's holding a LIFE ORB.$"

TitosDeli_Text_LudicoloToPC:
	.string "Your LUDICOLO was sent to the PC.\n"
	.string "It's holding a LIFE ORB.$"

TitosDeli_Text_PrizeNoRoom:
	.string "Your party and PC are full.\p"
	.string "I'll hold your prize here. Come\n"
	.string "back when you've made some room.$"

TitosDeli_Text_Menu:
	.string "TODAY AT TITO'S\n"
	.string "Chilaquiles and chicken nachos.\p"
	.string "Ask about the CHILAQUILES CHALLENGE\n"
	.string "at the register.$"

TitosDeli_Text_Cook:
	.string "One sec. I'm getting the next\n"
	.string "batch of tortillas off the grill.$"

TitosDeli_Text_DinerWest:
	.string "The chilaquiles here are so good.\p"
	.string "NIHAAL used to come in all the time\n"
	.string "and order the same plate.\p"
	.string "Come to think of it, that group\n"
	.string "stopped coming here...\p"
	.string "I wonder why?\n"
	.string "Guess they're all busy...$"

TitosDeli_Text_DinerEast:
	.string "Get the chicken nachos. They put\n"
	.string "cheese on every layer.\p"
	.string "Even the chips at the bottom.$"

TitosDeli_Text_ChooseDrink:
	.string "The drinks fridge hums softly.\n"
	.string "What would you like?$"

TitosDeli_Text_DrinkReceived:
	.string "Clunk! You got {STR_VAR_1}.$"

TitosDeli_Text_NotEnoughMoney:
	.string "You don't have enough money.$"

TitosDeli_Text_Water:
	.string "Fresh Water  ¥200$"

TitosDeli_Text_Soda:
	.string "Soda Pop     ¥300$"

TitosDeli_Text_Lemonade:
	.string "Lemonade     ¥350$"

TitosDeli_Text_Milk:
	.string "Moomoo Milk  ¥500$"

TitosDeli_Text_Cancel:
	.string "Cancel$"

	.include "data/maps/TitosDeli/dance.inc"
