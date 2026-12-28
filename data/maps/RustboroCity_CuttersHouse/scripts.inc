# 1 "data/maps/RustboroCity_CuttersHouse/scripts.pory"

# 2 "data/maps/RustboroCity_CuttersHouse/scripts.pory"

# 3 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
RustboroCity_CuttersHouse_MapScripts::
# 4 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.byte 0

RustboroCity_CuttersHouse_EventScript_Cutter::
# 9 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	lock
# 10 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	faceplayer
# 11 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_CUT, RustboroCity_CuttersHouse_EventScript_Cutter_2
RustboroCity_CuttersHouse_EventScript_Cutter_1:
# 14 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	msgbox RustboroCity_CuttersHouse_Text_YouCanPutThisTMToGoodUse, MSGBOX_DEFAULT
# 15 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	compare VAR_MONOTYPE, TYPE_NONE
	goto_if_ne RustboroCity_CuttersHouse_EventScript_Cutter_5
# 18 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	giveitem ITEM_TM_CUT, 8
RustboroCity_CuttersHouse_EventScript_Cutter_4:
# 20 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	setflag FLAG_RECEIVED_HM_CUT
# 21 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	msgbox RustboroCity_CuttersHouse_Text_ExplainCut, MSGBOX_DEFAULT
# 22 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	call ExtraCutInformation
# 23 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	release
	end

RustboroCity_CuttersHouse_EventScript_Cutter_2:
# 12 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	goto RustboroCity_CuttersHouse_EventScript_ExplainCut
	goto RustboroCity_CuttersHouse_EventScript_Cutter_1

RustboroCity_CuttersHouse_EventScript_Cutter_5:
# 16 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	giveitem ITEM_TM_CUT, 10
	goto RustboroCity_CuttersHouse_EventScript_Cutter_4


# 27 "data/maps/RustboroCity_CuttersHouse/scripts.pory"

# 28 "data/maps/RustboroCity_CuttersHouse/scripts.pory"

# 29 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
RustboroCity_CuttersHouse_EventScript_ExplainCut::
# 30 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	msgbox RustboroCity_CuttersHouse_Text_ExplainCut, MSGBOX_DEFAULT
# 31 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	release
# 32 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	end
# 33 "data/maps/RustboroCity_CuttersHouse/scripts.pory"

# 34 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
RustboroCity_CuttersHouse_EventScript_Lass::
# 35 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	msgbox RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees, MSGBOX_NPC
# 36 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	end
# 37 "data/maps/RustboroCity_CuttersHouse/scripts.pory"

# 38 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
RustboroCity_CuttersHouse_Text_YouCanPutThisTMToGoodUse:
# 39 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "That determined expression…\n"
# 40 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "That limber way you move…\l"
# 41 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "And your well-trained POKéMON…\p"
# 42 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "You're obviously a skilled TRAINER!\p"
# 43 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "No, wait, don't say a word.\n"
# 44 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "I can tell just by looking at you.\p"
# 45 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "I'm sure that you can put this\n"
# 46 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "TM to good use.\p"
# 47 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "No need to be modest or shy.\n"
# 48 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "Go on, take it!$"
# 49 "data/maps/RustboroCity_CuttersHouse/scripts.pory"

# 50 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
RustboroCity_CuttersHouse_Text_ExplainCut:
# 51 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "That TM teaches CUT.\p"
# 52 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "Any POKéMON that's learned CUT can\n"
# 53 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "chop down thin trees if the TRAINER\l"
# 54 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "has earned the STONE BADGE.$"
# 55 "data/maps/RustboroCity_CuttersHouse/scripts.pory"

# 56 "data/maps/RustboroCity_CuttersHouse/scripts.pory"

# 57 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
RustboroCity_CuttersHouse_Text_DadHelpedClearLandOfTrees:
# 58 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "When they were expanding the city of\n"
# 59 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "RUSTBORO, my dad helped out.\p"
# 60 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "He made his POKéMON use CUT to clear\n"
# 61 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "the land of trees.$"

ExtraCutInformation::
# 66 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	msgbox ExtraCutInformation_Text_0
# 67 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	msgbox ExtraCutInformation_Text_1
# 68 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 69 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	msgbox ExtraCutInformation_Text_2
# 70 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	msgbox ExtraCutInformation_Text_3
	return


ExtraCutInformation_Text_0:
# 66 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "Furthermore, in battle, this move can\n"
	.string "hit Grass types supereffectively,\l"
	.string "despite being a Normal move!$"

ExtraCutInformation_Text_1:
# 67 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "If you need help cutting trees, I can\n"
	.string "connect you up with one of my Scythers.$"

ExtraCutInformation_Text_2:
# 69 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "{PLAYER} received Scyther's Pager\n"
	.string "Information!$"

ExtraCutInformation_Text_3:
# 70 "data/maps/RustboroCity_CuttersHouse/scripts.pory"
	.string "Good luck on your journey, and always\n"
	.string "take control of the trees!$"
