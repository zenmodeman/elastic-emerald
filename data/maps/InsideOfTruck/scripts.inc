# 1 "data/maps/InsideOfTruck/scripts.pory"

# 2 "data/maps/InsideOfTruck/scripts.pory"
InsideOfTruck_MapScripts::
# 3 "data/maps/InsideOfTruck/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, InsideOfTruck_OnLoad
# 4 "data/maps/InsideOfTruck/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, InsideOfTruck_OnResume
# 5 "data/maps/InsideOfTruck/scripts.pory"
	.byte 0
# 6 "data/maps/InsideOfTruck/scripts.pory"

# 7 "data/maps/InsideOfTruck/scripts.pory"
InsideOfTruck_OnLoad:
# 8 "data/maps/InsideOfTruck/scripts.pory"
	setmetatile 4, 1, METATILE_InsideOfTruck_ExitLight_Top, FALSE
# 9 "data/maps/InsideOfTruck/scripts.pory"
	setmetatile 4, 2, METATILE_InsideOfTruck_ExitLight_Mid, FALSE
# 10 "data/maps/InsideOfTruck/scripts.pory"
	setmetatile 4, 3, METATILE_InsideOfTruck_ExitLight_Bottom, FALSE
# 11 "data/maps/InsideOfTruck/scripts.pory"
	end
# 12 "data/maps/InsideOfTruck/scripts.pory"

# 13 "data/maps/InsideOfTruck/scripts.pory"
InsideOfTruck_OnResume:
# 14 "data/maps/InsideOfTruck/scripts.pory"
	setstepcallback STEP_CB_TRUCK
# 15 "data/maps/InsideOfTruck/scripts.pory"
	end
# 16 "data/maps/InsideOfTruck/scripts.pory"

# 17 "data/maps/InsideOfTruck/scripts.pory"

# 18 "data/maps/InsideOfTruck/scripts.pory"
InsideOfTruck_EventScript_SetIntroFlagsMale::
# 19 "data/maps/InsideOfTruck/scripts.pory"
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F
# 20 "data/maps/InsideOfTruck/scripts.pory"
	setvar VAR_LITTLEROOT_INTRO_STATE, 1
# 21 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM
# 22 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
# 23 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM
# 24 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING
# 25 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F_POKE_BALL
# 26 "data/maps/InsideOfTruck/scripts.pory"
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 1
# 27 "data/maps/InsideOfTruck/scripts.pory"
	setdynamicwarp MAP_LITTLEROOT_TOWN, 3, 10
# 28 "data/maps/InsideOfTruck/scripts.pory"
	releaseall
# 29 "data/maps/InsideOfTruck/scripts.pory"
	end
# 30 "data/maps/InsideOfTruck/scripts.pory"

# 31 "data/maps/InsideOfTruck/scripts.pory"
InsideOfTruck_EventScript_SetIntroFlagsFemale::
# 32 "data/maps/InsideOfTruck/scripts.pory"
	setrespawn HEAL_LOCATION_LITTLEROOT_TOWN_MAYS_HOUSE_2F
# 33 "data/maps/InsideOfTruck/scripts.pory"
	setvar VAR_LITTLEROOT_INTRO_STATE, 2
# 34 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM
# 35 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
# 36 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM
# 37 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING
# 38 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_2F_POKE_BALL
# 39 "data/maps/InsideOfTruck/scripts.pory"
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 1
# 40 "data/maps/InsideOfTruck/scripts.pory"
	setdynamicwarp MAP_LITTLEROOT_TOWN, 12, 10
# 41 "data/maps/InsideOfTruck/scripts.pory"
	releaseall
# 42 "data/maps/InsideOfTruck/scripts.pory"
	end
# 43 "data/maps/InsideOfTruck/scripts.pory"

# 44 "data/maps/InsideOfTruck/scripts.pory"
InsideOfTruck_EventScript_MovingBox::
# 45 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_Text_BoxPrintedWithMonLogo, MSGBOX_SIGN
# 46 "data/maps/InsideOfTruck/scripts.pory"
	end
# 47 "data/maps/InsideOfTruck/scripts.pory"

# 48 "data/maps/InsideOfTruck/scripts.pory"
InsideOfTruck_Text_BoxPrintedWithMonLogo:
# 49 "data/maps/InsideOfTruck/scripts.pory"
	.string "The box is printed with a POKéMON logo.\p"
# 50 "data/maps/InsideOfTruck/scripts.pory"
	.string "It's a POKéMON brand moving and\n"
# 51 "data/maps/InsideOfTruck/scripts.pory"
	.string "delivery service.$"

InsideOfTruck_EventScript_SetIntroFlags::
# 57 "data/maps/InsideOfTruck/scripts.pory"
	lockall
# 58 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_HIDE_MAP_NAME_POPUP
# 59 "data/maps/InsideOfTruck/scripts.pory"
	special EnableNationalPokedex
# 61 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_0
InsideOfTruck_EventScript_SetIntroFlags_3:
# 63 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_1
# 64 "data/maps/InsideOfTruck/scripts.pory"
	dynmultichoice 7, 100, TRUE, 3, 2, DYN_MULTICHOICE_CB_NONE, InsideOfTruck_EventScript_SetIntroFlags_Text_2, InsideOfTruck_EventScript_SetIntroFlags_Text_3, InsideOfTruck_EventScript_SetIntroFlags_Text_4
# 65 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_9
# 68 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_10
InsideOfTruck_EventScript_SetIntroFlags_2:
# 74 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_3
InsideOfTruck_EventScript_SetIntroFlags_7:
# 78 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_9
# 79 "data/maps/InsideOfTruck/scripts.pory"
	dynmultichoice 7, 100, TRUE, 3, 2, DYN_MULTICHOICE_CB_NONE, InsideOfTruck_EventScript_SetIntroFlags_Text_2, InsideOfTruck_EventScript_SetIntroFlags_Text_3, InsideOfTruck_EventScript_SetIntroFlags_Text_4
# 80 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_17
# 83 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_18
InsideOfTruck_EventScript_SetIntroFlags_6:
# 90 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_7
InsideOfTruck_EventScript_SetIntroFlags_15:
# 93 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_15
# 94 "data/maps/InsideOfTruck/scripts.pory"
	dynmultichoice 7, 100, TRUE, 3, 2, DYN_MULTICHOICE_CB_NONE, InsideOfTruck_EventScript_SetIntroFlags_Text_2, InsideOfTruck_EventScript_SetIntroFlags_Text_3, InsideOfTruck_EventScript_SetIntroFlags_Text_4
# 95 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_25
# 98 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_26
InsideOfTruck_EventScript_SetIntroFlags_14:
# 104 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_15
InsideOfTruck_EventScript_SetIntroFlags_23:
# 107 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_20
# 108 "data/maps/InsideOfTruck/scripts.pory"
	dynmultichoice 7, 100, TRUE, 3, 2, DYN_MULTICHOICE_CB_NONE, InsideOfTruck_EventScript_SetIntroFlags_Text_2, InsideOfTruck_EventScript_SetIntroFlags_Text_3, InsideOfTruck_EventScript_SetIntroFlags_Text_4
# 109 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_33
# 112 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_34
InsideOfTruck_EventScript_SetIntroFlags_22:
# 119 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_23
InsideOfTruck_EventScript_SetIntroFlags_31:
# 122 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_26
# 123 "data/maps/InsideOfTruck/scripts.pory"
	dynmultichoice 7, 100, TRUE, 3, 2, DYN_MULTICHOICE_CB_NONE, InsideOfTruck_EventScript_SetIntroFlags_Text_2, InsideOfTruck_EventScript_SetIntroFlags_Text_3, InsideOfTruck_EventScript_SetIntroFlags_Text_4
# 124 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_41
# 127 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_42
InsideOfTruck_EventScript_SetIntroFlags_30:
# 133 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_31
InsideOfTruck_EventScript_SetIntroFlags_39:
# 137 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_31
# 138 "data/maps/InsideOfTruck/scripts.pory"
	dynmultichoice 7, 100, TRUE, 3, 2, DYN_MULTICHOICE_CB_NONE, InsideOfTruck_EventScript_SetIntroFlags_Text_2, InsideOfTruck_EventScript_SetIntroFlags_Text_3, InsideOfTruck_EventScript_SetIntroFlags_Text_4
# 139 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_48
# 147 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_49
InsideOfTruck_EventScript_SetIntroFlags_38:
# 155 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_39
# 157 "data/maps/InsideOfTruck/scripts.pory"
	special InitializeMoveServicePoints
# 159 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_MONOTYPE, 0
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_46
InsideOfTruck_EventScript_SetIntroFlags_45:
# 178 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_66
# 179 "data/maps/InsideOfTruck/scripts.pory"
	checkplayergender
# 180 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, MALE
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_53
# 182 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, FEMALE
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_54
InsideOfTruck_EventScript_SetIntroFlags_52:
# 185 "data/maps/InsideOfTruck/scripts.pory"
	releaseall
	return

InsideOfTruck_EventScript_SetIntroFlags_9:
# 66 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_RESTRICTED_MODE
	goto InsideOfTruck_EventScript_SetIntroFlags_2

InsideOfTruck_EventScript_SetIntroFlags_10:
# 69 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_5
# 70 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_6
# 71 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_7
# 72 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_8
	goto InsideOfTruck_EventScript_SetIntroFlags_2

InsideOfTruck_EventScript_SetIntroFlags_17:
# 81 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_RESOURCE_MODE
	goto InsideOfTruck_EventScript_SetIntroFlags_6

InsideOfTruck_EventScript_SetIntroFlags_18:
# 84 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_10
# 85 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_11
# 86 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_12
# 87 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_13
# 88 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_14
	goto InsideOfTruck_EventScript_SetIntroFlags_6

InsideOfTruck_EventScript_SetIntroFlags_25:
# 96 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_EV_MODE
	goto InsideOfTruck_EventScript_SetIntroFlags_14

InsideOfTruck_EventScript_SetIntroFlags_26:
# 99 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_16
# 100 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_17
# 101 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_18
# 102 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_19
	goto InsideOfTruck_EventScript_SetIntroFlags_14

InsideOfTruck_EventScript_SetIntroFlags_33:
# 110 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_LEVEL_CAP
	goto InsideOfTruck_EventScript_SetIntroFlags_22

InsideOfTruck_EventScript_SetIntroFlags_34:
# 113 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_21
# 114 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_22
# 115 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_23
# 116 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_24
# 117 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_25
	goto InsideOfTruck_EventScript_SetIntroFlags_22

InsideOfTruck_EventScript_SetIntroFlags_41:
# 125 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_CURATED_TERA
	goto InsideOfTruck_EventScript_SetIntroFlags_30

InsideOfTruck_EventScript_SetIntroFlags_42:
# 128 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_27
# 129 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_28
# 130 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_29
# 131 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_30
	goto InsideOfTruck_EventScript_SetIntroFlags_30

InsideOfTruck_EventScript_SetIntroFlags_46:
InsideOfTruck_EventScript_SetIntroFlags_58:
# 161 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_57
# 162 "data/maps/InsideOfTruck/scripts.pory"
	dynmultichoice 7, 100, TRUE, 3, 2, DYN_MULTICHOICE_CB_NONE, InsideOfTruck_EventScript_SetIntroFlags_Text_2, InsideOfTruck_EventScript_SetIntroFlags_Text_3, InsideOfTruck_EventScript_SetIntroFlags_Text_4
# 163 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_61
InsideOfTruck_EventScript_SetIntroFlags_60:
# 166 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_63
InsideOfTruck_EventScript_SetIntroFlags_57:
# 176 "data/maps/InsideOfTruck/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq InsideOfTruck_EventScript_SetIntroFlags_58
	goto InsideOfTruck_EventScript_SetIntroFlags_45

InsideOfTruck_EventScript_SetIntroFlags_48:
# 140 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_32
# 141 "data/maps/InsideOfTruck/scripts.pory"
	dynmultichoice 5, 100, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, InsideOfTruck_EventScript_SetIntroFlags_Text_33, InsideOfTruck_EventScript_SetIntroFlags_Text_34, InsideOfTruck_EventScript_SetIntroFlags_Text_35, InsideOfTruck_EventScript_SetIntroFlags_Text_36, InsideOfTruck_EventScript_SetIntroFlags_Text_37, InsideOfTruck_EventScript_SetIntroFlags_Text_38, InsideOfTruck_EventScript_SetIntroFlags_Text_39, InsideOfTruck_EventScript_SetIntroFlags_Text_40, InsideOfTruck_EventScript_SetIntroFlags_Text_41, InsideOfTruck_EventScript_SetIntroFlags_Text_42, InsideOfTruck_EventScript_SetIntroFlags_Text_43, InsideOfTruck_EventScript_SetIntroFlags_Text_44, InsideOfTruck_EventScript_SetIntroFlags_Text_45, InsideOfTruck_EventScript_SetIntroFlags_Text_46, InsideOfTruck_EventScript_SetIntroFlags_Text_47, InsideOfTruck_EventScript_SetIntroFlags_Text_48, InsideOfTruck_EventScript_SetIntroFlags_Text_49, InsideOfTruck_EventScript_SetIntroFlags_Text_50
# 142 "data/maps/InsideOfTruck/scripts.pory"
	copyvar VAR_MONOTYPE, VAR_RESULT
# 143 "data/maps/InsideOfTruck/scripts.pory"
	addvar VAR_MONOTYPE, 1
# 144 "data/maps/InsideOfTruck/scripts.pory"
	special PopulateMonotypeResistBerriesInPC
# 145 "data/maps/InsideOfTruck/scripts.pory"
	setvar VAR_RESULT, 0
	goto InsideOfTruck_EventScript_SetIntroFlags_38

InsideOfTruck_EventScript_SetIntroFlags_49:
# 148 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_51
# 149 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_52
# 150 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_53
# 151 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_54
# 152 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_55
# 153 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_56
	goto InsideOfTruck_EventScript_SetIntroFlags_38

InsideOfTruck_EventScript_SetIntroFlags_53:
# 181 "data/maps/InsideOfTruck/scripts.pory"
	goto InsideOfTruck_EventScript_SetIntroFlagsMale
	goto InsideOfTruck_EventScript_SetIntroFlags_52

InsideOfTruck_EventScript_SetIntroFlags_54:
# 183 "data/maps/InsideOfTruck/scripts.pory"
	goto InsideOfTruck_EventScript_SetIntroFlagsFemale
	goto InsideOfTruck_EventScript_SetIntroFlags_52

InsideOfTruck_EventScript_SetIntroFlags_61:
# 164 "data/maps/InsideOfTruck/scripts.pory"
	setflag FLAG_TIERED
	goto InsideOfTruck_EventScript_SetIntroFlags_60

InsideOfTruck_EventScript_SetIntroFlags_63:
# 167 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_58
# 168 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_59
# 169 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_60
# 170 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_61
# 171 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_62
# 172 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_63
# 173 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_64
# 174 "data/maps/InsideOfTruck/scripts.pory"
	msgbox InsideOfTruck_EventScript_SetIntroFlags_Text_65
	goto InsideOfTruck_EventScript_SetIntroFlags_57


InsideOfTruck_EventScript_SetIntroFlags_Text_0:
# 61 "data/maps/InsideOfTruck/scripts.pory"
	.string "Before begginning your game, let's\n"
	.string "configure some settings.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_1:
# 63 "data/maps/InsideOfTruck/scripts.pory"
	.string "Will you opt-in to Restricted Mode?$"

InsideOfTruck_EventScript_SetIntroFlags_Text_2:
# 64 "data/maps/InsideOfTruck/scripts.pory"
	.string "Yes$"

InsideOfTruck_EventScript_SetIntroFlags_Text_3:
# 64 "data/maps/InsideOfTruck/scripts.pory"
	.string "No$"

InsideOfTruck_EventScript_SetIntroFlags_Text_4:
# 64 "data/maps/InsideOfTruck/scripts.pory"
	.string "Info$"

InsideOfTruck_EventScript_SetIntroFlags_Text_5:
# 69 "data/maps/InsideOfTruck/scripts.pory"
	.string "Restricted mode adds constraints for\n"
	.string "balance reasons.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_6:
# 70 "data/maps/InsideOfTruck/scripts.pory"
	.string "Certain moves, items, and abilities are\n"
	.string "less available.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_7:
# 71 "data/maps/InsideOfTruck/scripts.pory"
	.string "Bag items can't be used during Trainer\n"
	.string "Battles.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_8:
# 72 "data/maps/InsideOfTruck/scripts.pory"
	.string "Item clause is forced during Gym Leader\n"
	.string "and Elite Four Battles.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_9:
# 78 "data/maps/InsideOfTruck/scripts.pory"
	.string "Will you opt-in to Resource Mode?$"

InsideOfTruck_EventScript_SetIntroFlags_Text_10:
# 84 "data/maps/InsideOfTruck/scripts.pory"
	.string "Resource Mode emphasizes finite supply\n"
	.string "to enforce more decision-making.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_11:
# 85 "data/maps/InsideOfTruck/scripts.pory"
	.string "TMs, tutors, and move relearners have\n"
	.string "limited use, apart from the always free\l"
	.string "Tech Tutor.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_12:
# 86 "data/maps/InsideOfTruck/scripts.pory"
	.string "Consumable items do not regenerate\n"
	.string "after battle, and berries cannot be\l"
	.string "planted.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_13:
# 87 "data/maps/InsideOfTruck/scripts.pory"
	.string "Items such as mints, ability capsules,\n"
	.string "and bottle caps are in limited supply$"

InsideOfTruck_EventScript_SetIntroFlags_Text_14:
# 88 "data/maps/InsideOfTruck/scripts.pory"
	.string "Choosing to not play with Resource\n"
	.string "Mode grants much more flexibility.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_15:
# 93 "data/maps/InsideOfTruck/scripts.pory"
	.string "Will you play in EV-Mode?$"

InsideOfTruck_EventScript_SetIntroFlags_Text_16:
# 99 "data/maps/InsideOfTruck/scripts.pory"
	.string "EV-Mode means effort values can be\n"
	.string "acquired, and trainers can also have\l"
	.string "them.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_17:
# 100 "data/maps/InsideOfTruck/scripts.pory"
	.string "To prevent requiring full EVs\n"
	.string "immediately, there are EV caps\l"
	.string "throughout.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_18:
# 101 "data/maps/InsideOfTruck/scripts.pory"
	.string "If not playing in EV-mode, the player\n"
	.string "cannot increase effort values, and\l"
	.string "trainers will not have them.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_19:
# 102 "data/maps/InsideOfTruck/scripts.pory"
	.string "When EVs are enabled, the user can\n"
	.string "shuffle EVs from the party menu so long\l"
	.string "as EV caps are adhered to.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_20:
# 107 "data/maps/InsideOfTruck/scripts.pory"
	.string "Will you play with level caps?$"

InsideOfTruck_EventScript_SetIntroFlags_Text_21:
# 113 "data/maps/InsideOfTruck/scripts.pory"
	.string "This mode prevents you from exceeding\n"
	.string "certain levels based on progression.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_22:
# 114 "data/maps/InsideOfTruck/scripts.pory"
	.string "Level caps are frequent based on\n"
	.string "defeating certain manadatory trainers,\l"
	.string "including oridinary trainers.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_23:
# 115 "data/maps/InsideOfTruck/scripts.pory"
	.string "Against the Elite Four and Champion,\n"
	.string "experience gain occurs even at the\l"
	.string "level cap, but otherwise,$"

InsideOfTruck_EventScript_SetIntroFlags_Text_24:
# 116 "data/maps/InsideOfTruck/scripts.pory"
	.string "it is a hard level cap system.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_25:
# 117 "data/maps/InsideOfTruck/scripts.pory"
	.string "The additional Pokemon Center staff\n"
	.string "member can inform level caps, labelled\l"
	.string "as recommended levels.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_26:
# 122 "data/maps/InsideOfTruck/scripts.pory"
	.string "Will you play with curated teras?$"

InsideOfTruck_EventScript_SetIntroFlags_Text_27:
# 128 "data/maps/InsideOfTruck/scripts.pory"
	.string "Curated teras means most pokemon with\n"
	.string "have a pre-determined tera type.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_28:
# 129 "data/maps/InsideOfTruck/scripts.pory"
	.string "This adds another layer to balancing\n"
	.string "and niches for different Pokemon.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_29:
# 130 "data/maps/InsideOfTruck/scripts.pory"
	.string "If you do not choose curated teras, a\n"
	.string "Pokemon's tera type will be random.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_30:
# 131 "data/maps/InsideOfTruck/scripts.pory"
	.string "If restricted mode in enabled, several\n"
	.string "stronger Pokemon will be unable to Tera.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_31:
# 137 "data/maps/InsideOfTruck/scripts.pory"
	.string "Will you do a monotype run?$"

InsideOfTruck_EventScript_SetIntroFlags_Text_32:
# 140 "data/maps/InsideOfTruck/scripts.pory"
	.string "Please choose the monotype.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_33:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Normal$"

InsideOfTruck_EventScript_SetIntroFlags_Text_34:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Fighting$"

InsideOfTruck_EventScript_SetIntroFlags_Text_35:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Flying$"

InsideOfTruck_EventScript_SetIntroFlags_Text_36:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Poison$"

InsideOfTruck_EventScript_SetIntroFlags_Text_37:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Ground$"

InsideOfTruck_EventScript_SetIntroFlags_Text_38:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Rock$"

InsideOfTruck_EventScript_SetIntroFlags_Text_39:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Bug$"

InsideOfTruck_EventScript_SetIntroFlags_Text_40:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Ghost$"

InsideOfTruck_EventScript_SetIntroFlags_Text_41:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Steel$"

InsideOfTruck_EventScript_SetIntroFlags_Text_42:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Fire$"

InsideOfTruck_EventScript_SetIntroFlags_Text_43:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Water$"

InsideOfTruck_EventScript_SetIntroFlags_Text_44:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Grass$"

InsideOfTruck_EventScript_SetIntroFlags_Text_45:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Electric$"

InsideOfTruck_EventScript_SetIntroFlags_Text_46:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Psychic$"

InsideOfTruck_EventScript_SetIntroFlags_Text_47:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Ice$"

InsideOfTruck_EventScript_SetIntroFlags_Text_48:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Dragon$"

InsideOfTruck_EventScript_SetIntroFlags_Text_49:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Dark$"

InsideOfTruck_EventScript_SetIntroFlags_Text_50:
# 141 "data/maps/InsideOfTruck/scripts.pory"
	.string "Fairy$"

InsideOfTruck_EventScript_SetIntroFlags_Text_51:
# 148 "data/maps/InsideOfTruck/scripts.pory"
	.string "For monotype runs, each monotype has\n"
	.string "custom wild encounters and gifts.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_52:
# 149 "data/maps/InsideOfTruck/scripts.pory"
	.string "Split Evolutions are constrained: a\n"
	.string "Wurmple in Mono Poison will always\l"
	.string "evolve into a Cascoon.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_53:
# 150 "data/maps/InsideOfTruck/scripts.pory"
	.string "Some battles also change depending on\n"
	.string "the monotype, for balancing.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_54:
# 151 "data/maps/InsideOfTruck/scripts.pory"
	.string "NPC gifts and dialogue can also differ\n"
	.string "between monotypes.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_55:
# 152 "data/maps/InsideOfTruck/scripts.pory"
	.string "Tera types that would remove the\n"
	.string "chosen monotype are not permitted,\l"
	.string "though type changes through moves are\l"
	.string "fine.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_56:
# 153 "data/maps/InsideOfTruck/scripts.pory"
	.string "The monotype setting is mutually\n"
	.string "exclusive with the Tier Points setting.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_57:
# 161 "data/maps/InsideOfTruck/scripts.pory"
	.string "Will you choose to play with Tier Points?$"

InsideOfTruck_EventScript_SetIntroFlags_Text_58:
# 167 "data/maps/InsideOfTruck/scripts.pory"
	.string "The Tier Points system assigns points\n"
	.string "values to every Pokemon, similar to in\l"
	.string "Draft Leagues.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_59:
# 168 "data/maps/InsideOfTruck/scripts.pory"
	.string "The standard points value for a\n"
	.string "Pokemon is 3, with a min of 1 and a max\l"
	.string "of 6.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_60:
# 169 "data/maps/InsideOfTruck/scripts.pory"
	.string "The game will enforce that a team does\n"
	.string "not exceed a points cap of 20 across\l"
	.string "various actions, often auto-boxing the\l"
	.string "Pokemon that leads to the points\l"
	.string "violation.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_61:
# 170 "data/maps/InsideOfTruck/scripts.pory"
	.string "An individual evolutionary stage can\n"
	.string "decrease points with progression.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_62:
# 171 "data/maps/InsideOfTruck/scripts.pory"
	.string "A Pokemon can increase points values\n"
	.string "when it evolves.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_63:
# 172 "data/maps/InsideOfTruck/scripts.pory"
	.string "Pokemon can have different points\n"
	.string "values for different abilities.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_64:
# 173 "data/maps/InsideOfTruck/scripts.pory"
	.string "Since megas are in-battle only, their\n"
	.string "points values do not affect\l"
	.string "teambuilding, but a mega is only valid if\l"
	.string "it wouldn't violate the Tier Points cap.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_65:
# 174 "data/maps/InsideOfTruck/scripts.pory"
	.string "A Pokemon's current and maximum tier\n"
	.string "points value is displayed in the\l"
	.string "Pokemon summary. Max values factor all\l"
	.string "abilities, evolutions, and mega\l"
	.string "evolutions.$"

InsideOfTruck_EventScript_SetIntroFlags_Text_66:
# 178 "data/maps/InsideOfTruck/scripts.pory"
	.string "All your settings have been set. Enjoy\n"
	.string "the game!$"
