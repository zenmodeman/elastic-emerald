Common_EventScript_PkmnCenterTutor::
# 2 "data/scripts/pkmn_center_tutor.pory"
	lock
# 3 "data/scripts/pkmn_center_tutor.pory"
	faceplayer
# 4 "data/scripts/pkmn_center_tutor.pory"
	msgbox Common_EventScript_PkmnCenterTutor_Text_0
# 5 "data/scripts/pkmn_center_tutor.pory"
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, Common_EventScript_PkmnCenterTutor_Text_1, Common_EventScript_PkmnCenterTutor_Text_2, Common_EventScript_PkmnCenterTutor_Text_3, Common_EventScript_PkmnCenterTutor_Text_4, Common_EventScript_PkmnCenterTutor_Text_5
# 6 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, 0
	goto_if_eq Common_EventScript_PkmnCenterTutor_2
# 8 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, 1
	goto_if_eq Common_EventScript_PkmnCenterTutor_3
# 10 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, 2
	goto_if_eq Common_EventScript_PkmnCenterTutor_4
# 12 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, 3
	goto_if_eq Common_EventScript_PkmnCenterTutor_5
# 16 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, 4
	goto_if_eq Common_EventScript_PkmnCenterTutor_6
# 16 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq Common_EventScript_PkmnCenterTutor_6
Common_EventScript_PkmnCenterTutor_1:
# 19 "data/scripts/pkmn_center_tutor.pory"
	release
	return

Common_EventScript_PkmnCenterTutor_2:
# 7 "data/scripts/pkmn_center_tutor.pory"
	call CenterMoveTutor
	goto Common_EventScript_PkmnCenterTutor_1

Common_EventScript_PkmnCenterTutor_3:
# 9 "data/scripts/pkmn_center_tutor.pory"
	call TakeCenterNap
	goto Common_EventScript_PkmnCenterTutor_1

Common_EventScript_PkmnCenterTutor_4:
# 11 "data/scripts/pkmn_center_tutor.pory"
	call ClaimTriumphs
	goto Common_EventScript_PkmnCenterTutor_1

Common_EventScript_PkmnCenterTutor_5:
# 13 "data/scripts/pkmn_center_tutor.pory"
	specialvar VAR_RESULT, GetRecommendedLevel
# 14 "data/scripts/pkmn_center_tutor.pory"
	buffernumberstring STR_VAR_1, VAR_RESULT
# 15 "data/scripts/pkmn_center_tutor.pory"
	msgbox Common_EventScript_PkmnCenterTutor_Text_6
	goto Common_EventScript_PkmnCenterTutor_1

Common_EventScript_PkmnCenterTutor_6:
# 17 "data/scripts/pkmn_center_tutor.pory"
	goto CenterRejected
	goto Common_EventScript_PkmnCenterTutor_1


CenterMoveTutor::
# 23 "data/scripts/pkmn_center_tutor.pory"
	goto_if_set FLAG_RESOURCE_MODE, CenterMoveTutor_8
CenterMoveTutor_6:
# 31 "data/scripts/pkmn_center_tutor.pory"
	goto_if_set FLAG_RESOURCE_MODE, CenterMoveTutor_5
CenterMoveTutor_4:
# 40 "data/scripts/pkmn_center_tutor.pory"
	msgbox CenterMoveTutor_Text_1, MSGBOX_YESNO
# 41 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, 1
	goto_if_eq CenterMoveTutor_15
CenterMoveTutor_1:
# 47 "data/scripts/pkmn_center_tutor.pory"
	release
	return

CenterMoveTutor_2:
# 24 "data/scripts/pkmn_center_tutor.pory"
	msgbox CenterMoveTutor_Text_0
# 25 "data/scripts/pkmn_center_tutor.pory"
	msgbox CenterMoveTutor_Text_1, MSGBOX_YESNO
# 26 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, 1
	goto_if_eq CenterMoveTutor_11
	goto CenterMoveTutor_1

CenterMoveTutor_3:
# 32 "data/scripts/pkmn_center_tutor.pory"
	buffernumberstring STR_VAR_1, VAR_REMAINING_TUTOR
# 33 "data/scripts/pkmn_center_tutor.pory"
	msgbox CenterMoveTutor_Text_3, MSGBOX_YESNO
# 34 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, 1
	goto_if_eq CenterMoveTutor_13
	goto CenterMoveTutor_1

CenterMoveTutor_5:
# 31 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_REMAINING_TUTOR, 0
	goto_if_gt CenterMoveTutor_3
	goto CenterMoveTutor_4

CenterMoveTutor_8:
# 23 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_REMAINING_TUTOR, 0
	goto_if_eq CenterMoveTutor_2
	goto CenterMoveTutor_6

CenterMoveTutor_11:
# 27 "data/scripts/pkmn_center_tutor.pory"
	call ChooseMoveTutorMon
# 28 "data/scripts/pkmn_center_tutor.pory"
	waitstate
# 29 "data/scripts/pkmn_center_tutor.pory"
	msgbox CenterMoveTutor_Text_2
	goto CenterMoveTutor_1

CenterMoveTutor_13:
# 35 "data/scripts/pkmn_center_tutor.pory"
	call ChooseMoveTutorMon
# 36 "data/scripts/pkmn_center_tutor.pory"
	waitstate
# 37 "data/scripts/pkmn_center_tutor.pory"
	msgbox CenterMoveTutor_Text_2
	goto CenterMoveTutor_1

CenterMoveTutor_15:
# 42 "data/scripts/pkmn_center_tutor.pory"
	call ChooseMoveTutorMon
# 43 "data/scripts/pkmn_center_tutor.pory"
	waitstate
# 44 "data/scripts/pkmn_center_tutor.pory"
	msgbox CenterMoveTutor_Text_2
	goto CenterMoveTutor_1


ChooseMoveTutorMon::
# 50 "data/scripts/pkmn_center_tutor.pory"
	msgbox ChooseMoveTutorMon_Text_0
# 51 "data/scripts/pkmn_center_tutor.pory"
	setvar VAR_TEMP_9, MOVE_TUTOR_CENTER
# 52 "data/scripts/pkmn_center_tutor.pory"
	special ChooseMonForCenterMoveTutor
# 53 "data/scripts/pkmn_center_tutor.pory"
	waitstate
# 54 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_0x8004, PARTY_NOTHING_CHOSEN
	goto_if_ne ChooseMoveTutorMon_3
ChooseMoveTutorMon_2:
# 58 "data/scripts/pkmn_center_tutor.pory"
	goto CenterRejected
	return

ChooseMoveTutorMon_1:
# 55 "data/scripts/pkmn_center_tutor.pory"
	msgbox ChooseMoveTutorMon_Text_1
# 56 "data/scripts/pkmn_center_tutor.pory"
	special TeachNPCMoveTutorMove
	return

ChooseMoveTutorMon_3:
# 54 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_0x8005, 0
	goto_if_ne ChooseMoveTutorMon_1
	goto ChooseMoveTutorMon_2


TakeCenterNap::
# 63 "data/scripts/pkmn_center_tutor.pory"
	msgbox TakeCenterNap_Text_0, MSGBOX_YESNO
# 64 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, 1
	goto_if_eq TakeCenterNap_1
	return

TakeCenterNap_1:
# 65 "data/scripts/pkmn_center_tutor.pory"
	fadescreen FADE_TO_BLACK
# 66 "data/scripts/pkmn_center_tutor.pory"
	special NpcAdvanceTime
# 67 "data/scripts/pkmn_center_tutor.pory"
	fadescreen FADE_FROM_BLACK
# 68 "data/scripts/pkmn_center_tutor.pory"
	msgbox TakeCenterNap_Text_1
	return


ClaimTriumphs::
# 73 "data/scripts/pkmn_center_tutor.pory"
	msgbox ClaimTriumphs_Text_0
# 74 "data/scripts/pkmn_center_tutor.pory"
	msgbox ClaimTriumphs_Text_1
# 75 "data/scripts/pkmn_center_tutor.pory"
	msgbox ClaimTriumphs_Text_2, MSGBOX_YESNO
# 76 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, NO
	goto_if_eq ClaimTriumphs_2
# 79 "data/scripts/pkmn_center_tutor.pory"
	special ChoosePartyMon
# 81 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_0x8004, PARTY_SIZE
	goto_if_lt ClaimTriumphs_4
	return

ClaimTriumphs_2:
	return

ClaimTriumphs_4:
# 82 "data/scripts/pkmn_center_tutor.pory"
	special Script_BufferChosenMonTriumph
# 83 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, TRIUMPH_REWARD_CLAIMED
	goto_if_eq ClaimTriumphs_6
# 85 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, MAX_TRIUMPH_COUNT
	goto_if_eq ClaimTriumphs_7
# 96 "data/scripts/pkmn_center_tutor.pory"
	msgbox ClaimTriumphs_Text_6
	return

ClaimTriumphs_6:
# 84 "data/scripts/pkmn_center_tutor.pory"
	msgbox gStringVar4
	return

ClaimTriumphs_7:
# 86 "data/scripts/pkmn_center_tutor.pory"
	specialvar VAR_RESULT, Script_ClaimTriumphReward
# 87 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, 0
	goto_if_eq ClaimTriumphs_11
# 89 "data/scripts/pkmn_center_tutor.pory"
	compare VAR_RESULT, 1
	goto_if_eq ClaimTriumphs_12
# 92 "data/scripts/pkmn_center_tutor.pory"
	buffernumberstring STR_VAR_2, VAR_RESULT
# 93 "data/scripts/pkmn_center_tutor.pory"
	msgbox ClaimTriumphs_Text_5
	return

ClaimTriumphs_11:
# 88 "data/scripts/pkmn_center_tutor.pory"
	msgbox ClaimTriumphs_Text_3
	return

ClaimTriumphs_12:
# 90 "data/scripts/pkmn_center_tutor.pory"
	msgbox ClaimTriumphs_Text_4
	return


CenterRejected::
# 102 "data/scripts/pkmn_center_tutor.pory"
	msgbox CenterRejected_Text_0
# 103 "data/scripts/pkmn_center_tutor.pory"
	release
	end


Common_EventScript_PkmnCenterTutor_Text_0:
# 4 "data/scripts/pkmn_center_tutor.pory"
	.string "Welcome, to the Pokemon Center Service\n"
	.string "Station. How May I help you?$"

Common_EventScript_PkmnCenterTutor_Text_1:
# 5 "data/scripts/pkmn_center_tutor.pory"
	.string "Tutor Move$"

Common_EventScript_PkmnCenterTutor_Text_2:
# 5 "data/scripts/pkmn_center_tutor.pory"
	.string "Take a Rest$"

Common_EventScript_PkmnCenterTutor_Text_3:
# 5 "data/scripts/pkmn_center_tutor.pory"
	.string "Claim Triumphs$"

Common_EventScript_PkmnCenterTutor_Text_4:
# 5 "data/scripts/pkmn_center_tutor.pory"
	.string "Recommended Level$"

Common_EventScript_PkmnCenterTutor_Text_5:
# 5 "data/scripts/pkmn_center_tutor.pory"
	.string "Cancel$"

Common_EventScript_PkmnCenterTutor_Text_6:
# 15 "data/scripts/pkmn_center_tutor.pory"
	.string "I recommend training your Pokémon to\n"
	.string "level {STR_VAR_1}.$"

CenterMoveTutor_Text_0:
# 24 "data/scripts/pkmn_center_tutor.pory"
	.string "You don't have any tutor points. Only\n"
	.string "certain Pokemon that the League has\l"
	.string "made exceptions for can be tutored.$"

CenterMoveTutor_Text_1:
# 25 "data/scripts/pkmn_center_tutor.pory"
	.string "Are you interested in teaching a move?$"

CenterMoveTutor_Text_2:
# 29 "data/scripts/pkmn_center_tutor.pory"
	.string "Have a nice day.$"

CenterMoveTutor_Text_3:
# 33 "data/scripts/pkmn_center_tutor.pory"
	.string "You have {STR_VAR_1} tutor points.\n"
	.string "Are you interested in teaching a move?$"

ChooseMoveTutorMon_Text_0:
# 50 "data/scripts/pkmn_center_tutor.pory"
	.string "Select pokemon to teach.$"

ChooseMoveTutorMon_Text_1:
# 55 "data/scripts/pkmn_center_tutor.pory"
	.string "Teach Which Move?$"

TakeCenterNap_Text_0:
# 63 "data/scripts/pkmn_center_tutor.pory"
	.string "Would you like to take an 8-hour rest\n"
	.string "here?$"

TakeCenterNap_Text_1:
# 68 "data/scripts/pkmn_center_tutor.pory"
	.string "Hope you had a nice rest!$"

ClaimTriumphs_Text_0:
# 73 "data/scripts/pkmn_center_tutor.pory"
	.string "As per the Pokemon League, if a Pokémon\n"
	.string "earns 30 Triumph Points, it can receive\l"
	.string "a reward!$"

ClaimTriumphs_Text_1:
# 74 "data/scripts/pkmn_center_tutor.pory"
	.string "It will get some of its IVs maximized.\n"
	.string "The lower its Max Tier Points, the more\l"
	.string "IVs can be raised!$"

ClaimTriumphs_Text_2:
# 75 "data/scripts/pkmn_center_tutor.pory"
	.string "Would you like to show me a Pokémon to\n"
	.string "claim its reward?$"

ClaimTriumphs_Text_3:
# 88 "data/scripts/pkmn_center_tutor.pory"
	.string "All of {STR_VAR_1}'s IVs are already\n"
	.string "perfect!$"

ClaimTriumphs_Text_4:
# 90 "data/scripts/pkmn_center_tutor.pory"
	.string "I maximized one of {STR_VAR_1}'s\n"
	.string "IVs!$"

ClaimTriumphs_Text_5:
# 93 "data/scripts/pkmn_center_tutor.pory"
	.string "I maximized {STR_VAR_2} of\n"
	.string "{STR_VAR_1}'s IVs!$"

ClaimTriumphs_Text_6:
# 96 "data/scripts/pkmn_center_tutor.pory"
	.string "{STR_VAR_1} has {STR_VAR_2} of\n"
	.string "the 30 Triumph Points needed for a\l"
	.string "reward.$"

CenterRejected_Text_0:
# 102 "data/scripts/pkmn_center_tutor.pory"
	.string "Come back if you change your mind!$"
