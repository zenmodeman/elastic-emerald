# 1 "data/maps/GraniteCave_1F/scripts.pory"

# 2 "data/maps/GraniteCave_1F/scripts.pory"
.set LOCALID_RYUJI, 3
# 3 "data/maps/GraniteCave_1F/scripts.pory"
.set LOCALID_DAICHI, 4
# 4 "data/maps/GraniteCave_1F/scripts.pory"
.set LOCALID_KENJI, 5
# 5 "data/maps/GraniteCave_1F/scripts.pory"

# 6 "data/maps/GraniteCave_1F/scripts.pory"
GraniteCave_1F_MapScripts::
# 7 "data/maps/GraniteCave_1F/scripts.pory"
	.byte 0

GraniteCave_1F_EventScript_Hiker::
# 12 "data/maps/GraniteCave_1F/scripts.pory"
	lock
# 13 "data/maps/GraniteCave_1F/scripts.pory"
	faceplayer
# 14 "data/maps/GraniteCave_1F/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_Hiker_2
GraniteCave_1F_EventScript_Hiker_1:
# 17 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
# 18 "data/maps/GraniteCave_1F/scripts.pory"
	compare VAR_MONOTYPE, TYPE_NONE
	goto_if_ne GraniteCave_1F_EventScript_Hiker_5
# 21 "data/maps/GraniteCave_1F/scripts.pory"
	giveitem ITEM_TM_FLASH, 10
GraniteCave_1F_EventScript_Hiker_4:
# 23 "data/maps/GraniteCave_1F/scripts.pory"
	setflag FLAG_RECEIVED_HM_FLASH
# 24 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
# 25 "data/maps/GraniteCave_1F/scripts.pory"
	release
	end

GraniteCave_1F_EventScript_Hiker_2:
# 15 "data/maps/GraniteCave_1F/scripts.pory"
	goto GraniteCave_1F_EventScript_ReceivedFlash
	goto GraniteCave_1F_EventScript_Hiker_1

GraniteCave_1F_EventScript_Hiker_5:
# 19 "data/maps/GraniteCave_1F/scripts.pory"
	giveitem ITEM_TM_FLASH, 12
	goto GraniteCave_1F_EventScript_Hiker_4


# 29 "data/maps/GraniteCave_1F/scripts.pory"

# 30 "data/maps/GraniteCave_1F/scripts.pory"

# 31 "data/maps/GraniteCave_1F/scripts.pory"
GraniteCave_1F_EventScript_ReceivedFlash::
# 32 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
# 33 "data/maps/GraniteCave_1F/scripts.pory"
	release
# 34 "data/maps/GraniteCave_1F/scripts.pory"
	end
# 35 "data/maps/GraniteCave_1F/scripts.pory"

# 36 "data/maps/GraniteCave_1F/scripts.pory"
GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
# 37 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Hey, you.\n"
# 38 "data/maps/GraniteCave_1F/scripts.pory"
	.string "It gets awfully dark ahead.\l"
# 39 "data/maps/GraniteCave_1F/scripts.pory"
	.string "It'll be tough trying to explore.\p"
# 40 "data/maps/GraniteCave_1F/scripts.pory"
	.string "That guy who came by earlier…\n"
# 41 "data/maps/GraniteCave_1F/scripts.pory"
	.string "STEVEN, I think it was.\p"
# 42 "data/maps/GraniteCave_1F/scripts.pory"
	.string "He knew how to use FLASH, so he ought\n"
# 43 "data/maps/GraniteCave_1F/scripts.pory"
	.string "to be all right, but…\p"
# 44 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Well, for us HIKERS, helping out those\n"
# 45 "data/maps/GraniteCave_1F/scripts.pory"
	.string "that we meet is our motto.\p"
# 46 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Here you go, I'll pass this on to you.$"
# 47 "data/maps/GraniteCave_1F/scripts.pory"

# 48 "data/maps/GraniteCave_1F/scripts.pory"
GraniteCave_1F_Text_ExplainFlash:
# 49 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Teach FLASH to\n"
# 50 "data/maps/GraniteCave_1F/scripts.pory"
	.string "a POKéMON and use it.\p"
# 51 "data/maps/GraniteCave_1F/scripts.pory"
	.string "It lights up even the inky darkness\n"
# 52 "data/maps/GraniteCave_1F/scripts.pory"
	.string "of caves.\p"
# 53 "data/maps/GraniteCave_1F/scripts.pory"
	.string "But, to use it, you need the GYM BADGE\n"
# 54 "data/maps/GraniteCave_1F/scripts.pory"
	.string "from DEWFORD's POKéMON GYM.$"

GraniteCave_1F_ProtectivePad_Kenji::
# 58 "data/maps/GraniteCave_1F/scripts.pory"
	lock
# 59 "data/maps/GraniteCave_1F/scripts.pory"
	faceplayer
# 60 "data/maps/GraniteCave_1F/scripts.pory"
	goto_if_set TRAINER_FLAGS_START + TRAINER_KENJI, GraniteCave_1F_ProtectivePad_Kenji_2
GraniteCave_1F_ProtectivePad_Kenji_1:
# 63 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_ProtectivePad_Kenji_Text_0
# 64 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_ProtectivePad_Kenji_Text_1, MSGBOX_YESNO
# 65 "data/maps/GraniteCave_1F/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq GraniteCave_1F_ProtectivePad_Kenji_5
# 75 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_ProtectivePad_Kenji_Text_7
# 76 "data/maps/GraniteCave_1F/scripts.pory"
	applymovement LOCALID_KENJI, Common_Movement_FaceOriginalDirection
# 77 "data/maps/GraniteCave_1F/scripts.pory"
	waitmovement LOCALID_KENJI
GraniteCave_1F_ProtectivePad_Kenji_4:
# 79 "data/maps/GraniteCave_1F/scripts.pory"
	release
	end

GraniteCave_1F_ProtectivePad_Kenji_2:
# 61 "data/maps/GraniteCave_1F/scripts.pory"
	goto Kenji_Beaten
	goto GraniteCave_1F_ProtectivePad_Kenji_1

GraniteCave_1F_ProtectivePad_Kenji_5:
# 66 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_ProtectivePad_Kenji_Text_2
# 67 "data/maps/GraniteCave_1F/scripts.pory"
	trainerbattle_no_intro TRAINER_KENJI, GraniteCave_1F_ProtectivePad_Kenji_Text_3
# 68 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_ProtectivePad_Kenji_Text_4
# 69 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_ProtectivePad_Kenji_Text_5
# 70 "data/maps/GraniteCave_1F/scripts.pory"
	giveitem ITEM_PROTECTIVE_PADS
# 71 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_ProtectivePad_Kenji_Text_6
# 72 "data/maps/GraniteCave_1F/scripts.pory"
	applymovement LOCALID_KENJI, Common_Movement_FaceOriginalDirection
# 73 "data/maps/GraniteCave_1F/scripts.pory"
	waitmovement LOCALID_KENJI
	goto GraniteCave_1F_ProtectivePad_Kenji_4


Kenji_Beaten::
# 83 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox Kenji_Beaten_Text_0
# 84 "data/maps/GraniteCave_1F/scripts.pory"
	applymovement LOCALID_KENJI, Common_Movement_FaceOriginalDirection
# 85 "data/maps/GraniteCave_1F/scripts.pory"
	waitmovement LOCALID_KENJI
# 86 "data/maps/GraniteCave_1F/scripts.pory"
	release
	end


GraniteCave_1F_MuscleBand_Daichi::
# 91 "data/maps/GraniteCave_1F/scripts.pory"
	lock
# 92 "data/maps/GraniteCave_1F/scripts.pory"
	faceplayer
# 93 "data/maps/GraniteCave_1F/scripts.pory"
	goto_if_set TRAINER_FLAGS_START + TRAINER_DAICHI, GraniteCave_1F_MuscleBand_Daichi_2
GraniteCave_1F_MuscleBand_Daichi_1:
# 96 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_MuscleBand_Daichi_Text_0
# 97 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_MuscleBand_Daichi_Text_1, MSGBOX_YESNO
# 99 "data/maps/GraniteCave_1F/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq GraniteCave_1F_MuscleBand_Daichi_5
# 109 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_MuscleBand_Daichi_Text_7
# 110 "data/maps/GraniteCave_1F/scripts.pory"
	applymovement LOCALID_DAICHI, Common_Movement_FaceOriginalDirection
# 111 "data/maps/GraniteCave_1F/scripts.pory"
	waitmovement LOCALID_DAICHI
GraniteCave_1F_MuscleBand_Daichi_4:
# 113 "data/maps/GraniteCave_1F/scripts.pory"
	release
	end

GraniteCave_1F_MuscleBand_Daichi_2:
# 94 "data/maps/GraniteCave_1F/scripts.pory"
	goto Daichi_Beaten
	goto GraniteCave_1F_MuscleBand_Daichi_1

GraniteCave_1F_MuscleBand_Daichi_5:
# 100 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_MuscleBand_Daichi_Text_2
# 101 "data/maps/GraniteCave_1F/scripts.pory"
	trainerbattle_no_intro TRAINER_DAICHI, GraniteCave_1F_MuscleBand_Daichi_Text_3
# 102 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_MuscleBand_Daichi_Text_4
# 103 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_MuscleBand_Daichi_Text_5
# 104 "data/maps/GraniteCave_1F/scripts.pory"
	giveitem ITEM_MUSCLE_BAND
# 105 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_MuscleBand_Daichi_Text_6
# 106 "data/maps/GraniteCave_1F/scripts.pory"
	applymovement LOCALID_DAICHI, Common_Movement_FaceOriginalDirection
# 107 "data/maps/GraniteCave_1F/scripts.pory"
	waitmovement LOCALID_DAICHI
	goto GraniteCave_1F_MuscleBand_Daichi_4


Daichi_Beaten::
# 118 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox Daichi_Beaten_Text_0
# 119 "data/maps/GraniteCave_1F/scripts.pory"
	applymovement LOCALID_DAICHI, Common_Movement_FaceOriginalDirection
# 120 "data/maps/GraniteCave_1F/scripts.pory"
	waitmovement LOCALID_DAICHI
# 121 "data/maps/GraniteCave_1F/scripts.pory"
	release
	end


GraniteCave_1F_BlackBelt_Leader_Ryuji::
# 126 "data/maps/GraniteCave_1F/scripts.pory"
	lock
# 127 "data/maps/GraniteCave_1F/scripts.pory"
	faceplayer
# 128 "data/maps/GraniteCave_1F/scripts.pory"
	goto_if_unset FLAG_BADGE02_GET, GraniteCave_1F_BlackBelt_Leader_Ryuji_2
# 134 "data/maps/GraniteCave_1F/scripts.pory"
	goto_if_set TRAINER_FLAGS_START + TRAINER_DAICHI, GraniteCave_1F_BlackBelt_Leader_Ryuji_7
GraniteCave_1F_BlackBelt_Leader_Ryuji_6:
# 159 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_12
# 160 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_13
# 161 "data/maps/GraniteCave_1F/scripts.pory"
	applymovement LOCALID_RYUJI, Common_Movement_FaceOriginalDirection
# 162 "data/maps/GraniteCave_1F/scripts.pory"
	waitmovement LOCALID_RYUJI
GraniteCave_1F_BlackBelt_Leader_Ryuji_1:
# 165 "data/maps/GraniteCave_1F/scripts.pory"
	release
	end

GraniteCave_1F_BlackBelt_Leader_Ryuji_2:
# 129 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_0
# 130 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_1
# 131 "data/maps/GraniteCave_1F/scripts.pory"
	applymovement LOCALID_RYUJI, Common_Movement_FaceOriginalDirection
# 132 "data/maps/GraniteCave_1F/scripts.pory"
	waitmovement LOCALID_RYUJI
	goto GraniteCave_1F_BlackBelt_Leader_Ryuji_1

GraniteCave_1F_BlackBelt_Leader_Ryuji_5:
# 135 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_2
# 136 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_3, MSGBOX_YESNO
# 137 "data/maps/GraniteCave_1F/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq GraniteCave_1F_BlackBelt_Leader_Ryuji_10
# 153 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_11
# 154 "data/maps/GraniteCave_1F/scripts.pory"
	applymovement LOCALID_RYUJI, Common_Movement_FaceOriginalDirection
# 155 "data/maps/GraniteCave_1F/scripts.pory"
	waitmovement LOCALID_RYUJI
	goto GraniteCave_1F_BlackBelt_Leader_Ryuji_1

GraniteCave_1F_BlackBelt_Leader_Ryuji_7:
# 134 "data/maps/GraniteCave_1F/scripts.pory"
	goto_if_set TRAINER_FLAGS_START + TRAINER_KENJI, GraniteCave_1F_BlackBelt_Leader_Ryuji_5
	goto GraniteCave_1F_BlackBelt_Leader_Ryuji_6

GraniteCave_1F_BlackBelt_Leader_Ryuji_10:
# 138 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_4
# 139 "data/maps/GraniteCave_1F/scripts.pory"
	trainerbattle_no_intro TRAINER_RYUJI, GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_5
# 140 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_6
# 141 "data/maps/GraniteCave_1F/scripts.pory"
	giveitem ITEM_BLACK_BELT
# 142 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_7
# 143 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_8
# 144 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_9
# 145 "data/maps/GraniteCave_1F/scripts.pory"
	msgbox GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_10
# 146 "data/maps/GraniteCave_1F/scripts.pory"
	fadescreen FADE_TO_BLACK
# 147 "data/maps/GraniteCave_1F/scripts.pory"
	setflag FLAG_HIDE_GRANITE_BLACK_BELTS
# 148 "data/maps/GraniteCave_1F/scripts.pory"
	removeobject LOCALID_RYUJI
# 149 "data/maps/GraniteCave_1F/scripts.pory"
	removeobject LOCALID_KENJI
# 150 "data/maps/GraniteCave_1F/scripts.pory"
	removeobject LOCALID_DAICHI
# 151 "data/maps/GraniteCave_1F/scripts.pory"
	fadescreen FADE_FROM_BLACK
	goto GraniteCave_1F_BlackBelt_Leader_Ryuji_1


GraniteCave_1F_ProtectivePad_Kenji_Text_0:
# 63 "data/maps/GraniteCave_1F/scripts.pory"
	.string "With my Protective Pads, hitting these\n"
	.string "rocks don't phase me, for me or my\l"
	.string "Pokemon!$"

GraniteCave_1F_ProtectivePad_Kenji_Text_1:
# 64 "data/maps/GraniteCave_1F/scripts.pory"
	.string "I'll show you my pads first hand. How\n"
	.string "about it?$"

GraniteCave_1F_ProtectivePad_Kenji_Text_2:
# 66 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Prepare yourself!$"

GraniteCave_1F_ProtectivePad_Kenji_Text_3:
# 67 "data/maps/GraniteCave_1F/scripts.pory"
	.string "We got crushed!$"

GraniteCave_1F_ProtectivePad_Kenji_Text_4:
# 68 "data/maps/GraniteCave_1F/scripts.pory"
	.string "My Protective Pads weren't enough. I'll\n"
	.string "have to improve on my other techniques.$"

GraniteCave_1F_ProtectivePad_Kenji_Text_5:
# 69 "data/maps/GraniteCave_1F/scripts.pory"
	.string "But I'm impressed with your skill. Here,\n"
	.string "have some Protective Pads yourself.$"

GraniteCave_1F_ProtectivePad_Kenji_Text_6:
# 71 "data/maps/GraniteCave_1F/scripts.pory"
	.string "I'll go back to improving my skills.$"

GraniteCave_1F_ProtectivePad_Kenji_Text_7:
# 75 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Back to training, then.$"

Kenji_Beaten_Text_0:
# 83 "data/maps/GraniteCave_1F/scripts.pory"
	.string "I still have more techniques to hone.$"

GraniteCave_1F_MuscleBand_Daichi_Text_0:
# 96 "data/maps/GraniteCave_1F/scripts.pory"
	.string "My Pokemon and I wear a Muscle Band to\n"
	.string "show our might. These rocks are\l"
	.string "nothing!$"

GraniteCave_1F_MuscleBand_Daichi_Text_1:
# 97 "data/maps/GraniteCave_1F/scripts.pory"
	.string "We'll win Pokemon battles too. Wanna see\n"
	.string "how strong we are?$"

GraniteCave_1F_MuscleBand_Daichi_Text_2:
# 100 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Let's go!$"

GraniteCave_1F_MuscleBand_Daichi_Text_3:
# 101 "data/maps/GraniteCave_1F/scripts.pory"
	.string "We need more power!$"

GraniteCave_1F_MuscleBand_Daichi_Text_4:
# 102 "data/maps/GraniteCave_1F/scripts.pory"
	.string "We weren't enough. I'll have to keep\n"
	.string "getting stronger!$"

GraniteCave_1F_MuscleBand_Daichi_Text_5:
# 103 "data/maps/GraniteCave_1F/scripts.pory"
	.string "But I can see your power. Your Pokemon\n"
	.string "should wear a Muscle Band too!$"

GraniteCave_1F_MuscleBand_Daichi_Text_6:
# 105 "data/maps/GraniteCave_1F/scripts.pory"
	.string "I'll go back to getting stronger.$"

GraniteCave_1F_MuscleBand_Daichi_Text_7:
# 109 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Okay, I'll get stronger!$"

Daichi_Beaten_Text_0:
# 118 "data/maps/GraniteCave_1F/scripts.pory"
	.string "I'm going to toughen up!$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_0:
# 129 "data/maps/GraniteCave_1F/scripts.pory"
	.string "These rocks are wonderful training. No\n"
	.string "wonder Brawly became skilled enough to\l"
	.string "train with Bruno. I strive to beat\l"
	.string "Brawly one day.$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_1:
# 130 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Now if you'll excuse me, I need to get\n"
	.string "back to training.$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_2:
# 135 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Wow, you've beaten my students and\n"
	.string "Brawly too?$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_3:
# 136 "data/maps/GraniteCave_1F/scripts.pory"
	.string "I'd love to train my duo Pokemon with\n"
	.string "you. What do you say?$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_4:
# 138 "data/maps/GraniteCave_1F/scripts.pory"
	.string "I'll show you my experience!$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_5:
# 139 "data/maps/GraniteCave_1F/scripts.pory"
	.string "As expected of a Knuckle Badge holder!$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_6:
# 140 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Truly wonderful fighting! You're worthy\n"
	.string "of a Black Belt$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_7:
# 142 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Wear that and stay proud of your\n"
	.string "strength!$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_8:
# 143 "data/maps/GraniteCave_1F/scripts.pory"
	.string "My students and I have been training\n"
	.string "here long enough. We should head\l"
	.string "somewhere else.$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_9:
# 144 "data/maps/GraniteCave_1F/scripts.pory"
	.string "One day I hope you meet my master. He's\n"
	.string "a true expert!$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_10:
# 145 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Farewell!$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_11:
# 153 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Too bad, then I'll keep training!$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_12:
# 159 "data/maps/GraniteCave_1F/scripts.pory"
	.string "Oh, you beat Brawly? You're mighty\n"
	.string "tough.$"

GraniteCave_1F_BlackBelt_Leader_Ryuji_Text_13:
# 160 "data/maps/GraniteCave_1F/scripts.pory"
	.string "I'm still not done my training, but you\n"
	.string "might want to fight my students.$"
