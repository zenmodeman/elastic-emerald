# 1 "data/maps/OldaleTown_TechHouse/scripts.pory"

# 2 "data/maps/OldaleTown_TechHouse/scripts.pory"
OldaleTown_TechHouse_MapScripts::
# 3 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.byte 0

OldaleTown_TechHouse_Master::
# 7 "data/maps/OldaleTown_TechHouse/scripts.pory"
	lock
# 8 "data/maps/OldaleTown_TechHouse/scripts.pory"
	faceplayer
# 9 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto_if_unset FLAG_TEMP_8, OldaleTown_TechHouse_Master_2
OldaleTown_TechHouse_Master_1:
# 15 "data/maps/OldaleTown_TechHouse/scripts.pory"
	setflag FLAG_TEMP_8
# 16 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Master_Text_4, MSGBOX_YESNO
# 17 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq OldaleTown_TechHouse_Master_5
# 22 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto TechTutorRejected
OldaleTown_TechHouse_Master_4:
# 24 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end

OldaleTown_TechHouse_Master_2:
# 10 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Master_Text_0
# 11 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Master_Text_1
# 12 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Master_Text_2
# 13 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Master_Text_3
	goto OldaleTown_TechHouse_Master_1

OldaleTown_TechHouse_Master_5:
# 18 "data/maps/OldaleTown_TechHouse/scripts.pory"
	call ChooseTechMoveTutorMon
# 19 "data/maps/OldaleTown_TechHouse/scripts.pory"
	waitstate
# 20 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Master_Text_5
	goto OldaleTown_TechHouse_Master_4


ChooseTechMoveTutorMon::
# 29 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox ChooseTechMoveTutorMon_Text_0
# 30 "data/maps/OldaleTown_TechHouse/scripts.pory"
	setvar VAR_TEMP_9, MOVE_TUTOR_TECH
# 31 "data/maps/OldaleTown_TechHouse/scripts.pory"
	special ChooseMonForCenterMoveTutor
# 32 "data/maps/OldaleTown_TechHouse/scripts.pory"
	waitstate
# 33 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_0x8004, PARTY_NOTHING_CHOSEN
	goto_if_ne ChooseTechMoveTutorMon_3
ChooseTechMoveTutorMon_2:
# 37 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto TechTutorRejected
	return

ChooseTechMoveTutorMon_1:
# 34 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox ChooseTechMoveTutorMon_Text_1
# 35 "data/maps/OldaleTown_TechHouse/scripts.pory"
	special TeachNPCMoveTutorMove
	return

ChooseTechMoveTutorMon_3:
# 33 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_ne ChooseTechMoveTutorMon_1
	goto ChooseTechMoveTutorMon_2


TechTutorRejected::
# 42 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechTutorRejected_Text_0
# 43 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end


OldaleTown_TechHouse_Sport_BugCatcher::
# 48 "data/maps/OldaleTown_TechHouse/scripts.pory"
	lock
# 49 "data/maps/OldaleTown_TechHouse/scripts.pory"
	faceplayer
# 50 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Sport_BugCatcher_Text_0
# 51 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Sport_BugCatcher_Text_1
# 52 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Sport_BugCatcher_Text_2
# 53 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Sport_BugCatcher_Text_3
# 54 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Sport_BugCatcher_Text_4
# 55 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Sport_BugCatcher_Text_5
# 56 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Sport_BugCatcher_Text_6
# 57 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Sport_BugCatcher_Text_7
# 58 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Sport_BugCatcher_Text_8
# 59 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end


OldaleTown_TechHouse_Mist_OldMan::
# 64 "data/maps/OldaleTown_TechHouse/scripts.pory"
	lock
# 65 "data/maps/OldaleTown_TechHouse/scripts.pory"
	faceplayer
# 66 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Mist_OldMan_Text_0
# 67 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Mist_OldMan_Text_1
# 68 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Mist_OldMan_Text_2
# 69 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Mist_OldMan_Text_3
# 70 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Mist_OldMan_Text_4
# 71 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end


OldaleTown_TechHouse_Embargo_Maniac::
# 76 "data/maps/OldaleTown_TechHouse/scripts.pory"
	lock
# 77 "data/maps/OldaleTown_TechHouse/scripts.pory"
	faceplayer
# 78 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Embargo_Maniac_Text_0
# 79 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Embargo_Maniac_Text_1
# 80 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Embargo_Maniac_Text_2
# 81 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Embargo_Maniac_Text_3
# 82 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Embargo_Maniac_Text_4
# 83 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Embargo_Maniac_Text_5
# 84 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end


OldaleTown_TechHouse_WonderRoom_Hiker::
# 89 "data/maps/OldaleTown_TechHouse/scripts.pory"
	lock
# 90 "data/maps/OldaleTown_TechHouse/scripts.pory"
	faceplayer
# 91 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_WonderRoom_Hiker_Text_0
# 92 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_WonderRoom_Hiker_Text_1
# 93 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_WonderRoom_Hiker_Text_2
# 94 "data/maps/OldaleTown_TechHouse/scripts.pory"
	faceplayer
# 95 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end


OldaleTown_TechHouse_Walker::
# 100 "data/maps/OldaleTown_TechHouse/scripts.pory"
	lock
# 101 "data/maps/OldaleTown_TechHouse/scripts.pory"
	faceplayer
# 102 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Walker_Text_0
# 103 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Walker_Text_1
# 104 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Walker_Text_2
# 105 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto_if_unset FLAG_BADGE04_GET, OldaleTown_TechHouse_Walker_2
OldaleTown_TechHouse_Walker_1:
# 109 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Walker_Text_4
# 110 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end

OldaleTown_TechHouse_Walker_2:
# 106 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox OldaleTown_TechHouse_Walker_Text_3
	goto OldaleTown_TechHouse_Walker_1


TechHouse_Psychic_NicheAbilities::
# 115 "data/maps/OldaleTown_TechHouse/scripts.pory"
	lock
# 116 "data/maps/OldaleTown_TechHouse/scripts.pory"
	faceplayer
# 117 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto_if_unset FLAG_TEMP_7, TechHouse_Psychic_NicheAbilities_2
TechHouse_Psychic_NicheAbilities_1:
# 123 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_Psychic_NicheAbilities_Text_3, MSGBOX_YESNO
# 124 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq TechHouse_Psychic_NicheAbilities_5
# 147 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto AbilityTutor_NotInterested
TechHouse_Psychic_NicheAbilities_4:
# 149 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end

TechHouse_Psychic_NicheAbilities_2:
# 118 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_Psychic_NicheAbilities_Text_0
# 119 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_Psychic_NicheAbilities_Text_1
# 120 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_Psychic_NicheAbilities_Text_2
# 121 "data/maps/OldaleTown_TechHouse/scripts.pory"
	setflag FLAG_TEMP_7
	goto TechHouse_Psychic_NicheAbilities_1

TechHouse_Psychic_NicheAbilities_5:
# 125 "data/maps/OldaleTown_TechHouse/scripts.pory"
	call AbilityTutor_ChooseMon
# 127 "data/maps/OldaleTown_TechHouse/scripts.pory"
	specialvar VAR_RESULT, GetTutorAbility
# 128 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq TechHouse_Psychic_NicheAbilities_9
# 130 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq TechHouse_Psychic_NicheAbilities_10
# 136 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_Psychic_NicheAbilities_Text_5
# 137 "data/maps/OldaleTown_TechHouse/scripts.pory"
	dynmultichoice 0, 100, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, TechHouse_Psychic_NicheAbilities_Text_6, TechHouse_Psychic_NicheAbilities_Text_7
# 138 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq TechHouse_Psychic_NicheAbilities_16
TechHouse_Psychic_NicheAbilities_8:
# 142 "data/maps/OldaleTown_TechHouse/scripts.pory"
	special SetTutorAbility
# 143 "data/maps/OldaleTown_TechHouse/scripts.pory"
	playfanfare MUS_LEVEL_UP
# 144 "data/maps/OldaleTown_TechHouse/scripts.pory"
	waitfanfare
# 145 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_Psychic_NicheAbilities_Text_8
	goto TechHouse_Psychic_NicheAbilities_4

TechHouse_Psychic_NicheAbilities_9:
# 129 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto AbilityTutor_NotValid
	goto TechHouse_Psychic_NicheAbilities_8

TechHouse_Psychic_NicheAbilities_10:
# 131 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_Psychic_NicheAbilities_Text_4, MSGBOX_YESNO
# 132 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq TechHouse_Psychic_NicheAbilities_14
	goto TechHouse_Psychic_NicheAbilities_8

TechHouse_Psychic_NicheAbilities_14:
# 133 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto AbilityTutor_NotInterested
	goto TechHouse_Psychic_NicheAbilities_8

TechHouse_Psychic_NicheAbilities_16:
# 139 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto AbilityTutor_NotInterested
	goto TechHouse_Psychic_NicheAbilities_8


TechHouse_SuctionCupsFisher::
# 154 "data/maps/OldaleTown_TechHouse/scripts.pory"
	lock
# 155 "data/maps/OldaleTown_TechHouse/scripts.pory"
	faceplayer
# 156 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_SuctionCupsFisher_Text_0
# 157 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_SuctionCupsFisher_Text_1
# 158 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end


TechHouse_WeakSplitMax_Expert::
# 163 "data/maps/OldaleTown_TechHouse/scripts.pory"
	lock
# 164 "data/maps/OldaleTown_TechHouse/scripts.pory"
	faceplayer
# 165 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Expert_Text_0
# 166 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Expert_Text_1
# 167 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Expert_Text_2
# 168 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Expert_Text_3
# 169 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Expert_Text_4
# 170 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Expert_Text_5, MSGBOX_YESNO
# 171 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TechHouse_WeakSplitMax_Expert_2
TechHouse_WeakSplitMax_Expert_1:
# 174 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Expert_Text_6
# 175 "data/maps/OldaleTown_TechHouse/scripts.pory"
	special ChoosePartyMonForWeakSplitMax
# 176 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_0x8004, PARTY_NOTHING_CHOSEN
	goto_if_eq TechHouse_WeakSplitMax_Expert_5
TechHouse_WeakSplitMax_Expert_4:
# 179 "data/maps/OldaleTown_TechHouse/scripts.pory"
	specialvar VAR_RESULT, GetWeakSplitMaxStat
# 180 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TechHouse_WeakSplitMax_Expert_8
# 183 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Expert_Text_8, MSGBOX_YESNO
# 184 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TechHouse_WeakSplitMax_Expert_12
TechHouse_WeakSplitMax_Expert_11:
# 187 "data/maps/OldaleTown_TechHouse/scripts.pory"
	specialvar VAR_RESULT, TrainMaxIV
# 188 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TechHouse_WeakSplitMax_Expert_14
# 191 "data/maps/OldaleTown_TechHouse/scripts.pory"
	playfanfare MUS_LEVEL_UP
# 192 "data/maps/OldaleTown_TechHouse/scripts.pory"
	waitfanfare
# 193 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Expert_Text_10
TechHouse_WeakSplitMax_Expert_7:
# 196 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end

TechHouse_WeakSplitMax_Expert_2:
# 172 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto TechHouse_WeakSplitMax_Farewell
	goto TechHouse_WeakSplitMax_Expert_1

TechHouse_WeakSplitMax_Expert_5:
# 177 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto TechHouse_WeakSplitMax_Farewell
	goto TechHouse_WeakSplitMax_Expert_4

TechHouse_WeakSplitMax_Expert_8:
# 181 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Expert_Text_7
	goto TechHouse_WeakSplitMax_Expert_7

TechHouse_WeakSplitMax_Expert_12:
# 185 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto TechHouse_WeakSplitMax_Farewell
	goto TechHouse_WeakSplitMax_Expert_11

TechHouse_WeakSplitMax_Expert_14:
# 189 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Expert_Text_9
	goto TechHouse_WeakSplitMax_Expert_7


TechHouse_WeakSplitMax_Farewell::
# 201 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox TechHouse_WeakSplitMax_Farewell_Text_0
# 202 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end


AbilityTutor_ChooseMon::
# 207 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox AbilityTutor_ChooseMon_Text_0
# 208 "data/maps/OldaleTown_TechHouse/scripts.pory"
	special ChoosePartyMon
# 210 "data/maps/OldaleTown_TechHouse/scripts.pory"
	compare VAR_0x8004, PARTY_NOTHING_CHOSEN
	goto_if_eq AbilityTutor_ChooseMon_1
	return

AbilityTutor_ChooseMon_1:
# 211 "data/maps/OldaleTown_TechHouse/scripts.pory"
	goto AbilityTutor_NotInterested
	return


AbilityTutor_NotInterested::
# 216 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox AbilityTutor_NotInterested_Text_0
# 217 "data/maps/OldaleTown_TechHouse/scripts.pory"
	waitmessage
# 218 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end


AbilityTutor_NotValid::
# 223 "data/maps/OldaleTown_TechHouse/scripts.pory"
	msgbox AbilityTutor_NotValid_Text_0
# 224 "data/maps/OldaleTown_TechHouse/scripts.pory"
	release
	end


OldaleTown_TechHouse_Master_Text_0:
# 10 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Welcome! I'm known around here as the\n"
	.string "Tech Sage!$"

OldaleTown_TechHouse_Master_Text_1:
# 11 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "You see, while most folks focus on the\n"
	.string "obvious strengths and weaknesses of\l"
	.string "Pokémon battles, I find beauty in the\l"
	.string "overlooked.$"

OldaleTown_TechHouse_Master_Text_2:
# 12 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Moves like Embargo, Gastro Acid, and\n"
	.string "Heal Block - people never think about\l"
	.string "these gems, but I do!$"

OldaleTown_TechHouse_Master_Text_3:
# 13 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "If you want to learn them, I'll teach\n"
	.string "you for no charge!$"

OldaleTown_TechHouse_Master_Text_4:
# 16 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Would you like to learn some niche\n"
	.string "moves?$"

OldaleTown_TechHouse_Master_Text_5:
# 20 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Come back anytime you want to learn a\n"
	.string "move!$"

ChooseTechMoveTutorMon_Text_0:
# 29 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Select pokemon to teach.$"

ChooseTechMoveTutorMon_Text_1:
# 34 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Teach Which Move?$"

TechTutorRejected_Text_0:
# 42 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Too bad, but come back if you change\n"
	.string "your mind!$"

OldaleTown_TechHouse_Sport_BugCatcher_Text_0:
# 50 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "As a bug catcher, my Beautifly,\n"
	.string "Masquerain, and Ninjask get dismissed\l"
	.string "for their Fire and Electric weaknesses\l"
	.string "a lot.$"

OldaleTown_TechHouse_Sport_BugCatcher_Text_1:
# 51 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "But I've got a strategy for that. You\n"
	.string "see, my Masquerain knows Water Sport\l"
	.string "and Mud Sport!$"

OldaleTown_TechHouse_Sport_BugCatcher_Text_2:
# 52 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Masquerain isn't a fan of Rain, but\n"
	.string "Water Sport deters Fire moves even\l"
	.string "better than Rain Dance does!$"

OldaleTown_TechHouse_Sport_BugCatcher_Text_3:
# 53 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "And unlike Rain Dance, Water Sport\n"
	.string "keeps my bugs safe from burn, even when\l"
	.string "facing the hottest Fire moves.$"

OldaleTown_TechHouse_Sport_BugCatcher_Text_4:
# 54 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "There's no feeling better than making\n"
	.string "Flamethrowers weaker than Embers!$"

OldaleTown_TechHouse_Sport_BugCatcher_Text_5:
# 55 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "And with Mud Sport, Electric attacks\n"
	.string "don't just lose power - they also can't\l"
	.string "paralyze.$"

OldaleTown_TechHouse_Sport_BugCatcher_Text_6:
# 56 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "That means my Bug-types can take a\n"
	.string "Thunderbolt without worrying about\l"
	.string "getting slowed down!$"

OldaleTown_TechHouse_Sport_BugCatcher_Text_7:
# 57 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "If you're interested in this strategy\n"
	.string "yourself, grab a Damp Rock and Smooth\l"
	.string "Rock. They'll help these moves last\l"
	.string "longer.$"

OldaleTown_TechHouse_Sport_BugCatcher_Text_8:
# 58 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "When you've got a team of bugs, you\n"
	.string "need all the time you can get!$"

OldaleTown_TechHouse_Mist_OldMan_Text_0:
# 66 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Ah, Mist... I miss the good old days.$"

OldaleTown_TechHouse_Mist_OldMan_Text_1:
# 67 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Back in the day, my Milotic's Mist\n"
	.string "shielded me from so many Intimidates,\l"
	.string "Snarls, and Parting Shots in tournament\l"
	.string "battles!$"

OldaleTown_TechHouse_Mist_OldMan_Text_2:
# 68 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "And with an Icy Rock, I could could it 3\n"
	.string "turns to keep it up for most of a Double\l"
	.string "Battle!$"

OldaleTown_TechHouse_Mist_OldMan_Text_3:
# 69 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "But now with all this new technology,\n"
	.string "like the Clear Amulet, I suppose not\l"
	.string "many trainers see the need for Mist\l"
	.string "anymore.$"

OldaleTown_TechHouse_Mist_OldMan_Text_4:
# 70 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Sure, Clear Amulet is easier to use, but\n"
	.string "there's something so satisfying\l"
	.string "amazing about protecting your Pokemon\l"
	.string "with your own moves, don't you think?$"

OldaleTown_TechHouse_Embargo_Maniac_Text_0:
# 78 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "I've got a fellow collector friend who's\n"
	.string "a big chance freak. You might even bump\l"
	.string "into him on your journey.$"

OldaleTown_TechHouse_Embargo_Maniac_Text_1:
# 79 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "He's obsessed with held items that rely\n"
	.string "on lucky chances, like Focus Band and\l"
	.string "Starf Berry.$"

OldaleTown_TechHouse_Embargo_Maniac_Text_2:
# 80 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "And he only collects Pokemon with the\n"
	.string "ability Sticky Hold, to avoid\l"
	.string "counterplay like Knock Off, Trick, and\l"
	.string "Corrosive Gas.$"

OldaleTown_TechHouse_Embargo_Maniac_Text_3:
# 81 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "But... I've found plenty of ways to mess\n"
	.string "up his plan, hehe.$"

OldaleTown_TechHouse_Embargo_Maniac_Text_4:
# 82 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Sure, he had Gastro Acid for obvious\n"
	.string "stuff like Neutralizing Gas or Mold\l"
	.string "Breaker.$"

OldaleTown_TechHouse_Embargo_Maniac_Text_5:
# 83 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "But he never saw Embargo or Magic Room\n"
	.string "coming! Sticky Hold can't protect him\l"
	.string "from those, what a rookie!$"

OldaleTown_TechHouse_WonderRoom_Hiker_Text_0:
# 91 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "My Rock-types are tough as boulders\n"
	.string "when it comes to physical hits, but\l"
	.string "Special Attacks? That's where they\l"
	.string "crumble.$"

OldaleTown_TechHouse_WonderRoom_Hiker_Text_1:
# 92 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "But with my Stonjourner using Wonder\n"
	.string "Room, I can flip the script and swap\l"
	.string "their defenses!$"

OldaleTown_TechHouse_WonderRoom_Hiker_Text_2:
# 93 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "That way, even my Rocks can take on\n"
	.string "those tricky Special Attackers without\l"
	.string "breaking a sweat!$"

OldaleTown_TechHouse_Walker_Text_0:
# 102 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Hey there! If you're into niche\n"
	.string "strategies, you've come to the right\l"
	.string "place!$"

OldaleTown_TechHouse_Walker_Text_1:
# 103 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "I'm not as dedicated as the rest of the\n"
	.string "folks here, but I love listening to their\l"
	.string "ideas.$"

OldaleTown_TechHouse_Walker_Text_2:
# 104 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Our leader's known as the Tech Sage.\n"
	.string "He's spent decades perfecting moves\l"
	.string "most people wouldn't even consider.$"

OldaleTown_TechHouse_Walker_Text_3:
# 106 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "And he continues to expand his\n"
	.string "repertoire regularly. He might be able\l"
	.string "to teach even more moves in the future.$"

OldaleTown_TechHouse_Walker_Text_4:
# 109 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "You gotta respect that kind of\n"
	.string "dedication.$"

TechHouse_Psychic_NicheAbilities_Text_0:
# 118 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "The Tech Sage has his way with moves,\n"
	.string "but I'm more fascinated by niche\l"
	.string "abilities.$"

TechHouse_Psychic_NicheAbilities_Text_1:
# 119 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Using my Psychic powers, I can peer into\n"
	.string "the potentials of a Pokemon and their\l"
	.string "special abilities, and unlock them.$"

TechHouse_Psychic_NicheAbilities_Text_2:
# 120 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "I can't find what isn't there, though.$"

TechHouse_Psychic_NicheAbilities_Text_3:
# 123 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Would you like you give it a try with one\n"
	.string "of your Pokemon?$"

TechHouse_Psychic_NicheAbilities_Text_4:
# 131 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "{STR_VAR_1} can unlock the ability\n"
	.string "{STR_VAR_2}. Would you like to?$"

TechHouse_Psychic_NicheAbilities_Text_5:
# 136 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "{STR_VAR_1} can unlock more than\n"
	.string "one ability. Which potential should I\l"
	.string "draw out?$"

TechHouse_Psychic_NicheAbilities_Text_6:
# 137 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "{STR_VAR_2}$"

TechHouse_Psychic_NicheAbilities_Text_7:
# 137 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "{STR_VAR_3}$"

TechHouse_Psychic_NicheAbilities_Text_8:
# 145 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Your Pokemon's Potential has been\n"
	.string "unlocked!$"

TechHouse_SuctionCupsFisher_Text_0:
# 156 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "When I'm fishing, I love the ability\n"
	.string "Suction Cups. It's helped me find far\l"
	.string "more fish.$"

TechHouse_SuctionCupsFisher_Text_1:
# 157 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Sometimes it helps find rare items too!$"

TechHouse_WeakSplitMax_Expert_Text_0:
# 165 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Have you ever wanted to use Hurricane\n"
	.string "with Gyarados? Or Fire Punch with\l"
	.string "Alakazam?$"

TechHouse_WeakSplitMax_Expert_Text_1:
# 166 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "It's difficult when that Pokemon's\n"
	.string "attacking stat is low.$"

TechHouse_WeakSplitMax_Expert_Text_2:
# 167 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "And it's unthinkable if that stat hasn't\n"
	.string "reached it's full potential!$"

TechHouse_WeakSplitMax_Expert_Text_3:
# 168 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "That's why I've mastered a technique to\n"
	.string "bring out the potential of weaker\l"
	.string "attacking stats.$"

TechHouse_WeakSplitMax_Expert_Text_4:
# 169 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "My Gyarados' Special Attack is as high\n"
	.string "as it can be!$"

TechHouse_WeakSplitMax_Expert_Text_5:
# 170 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Would you like me to apply my technique\n"
	.string "to your Pokemon?$"

TechHouse_WeakSplitMax_Expert_Text_6:
# 174 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Choose a Pokemon whose potential I\n"
	.string "should check.$"

TechHouse_WeakSplitMax_Expert_Text_7:
# 181 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "I'm afraid I can't train this Pokemon. My\n"
	.string "technique only works on certain\l"
	.string "species.$"

TechHouse_WeakSplitMax_Expert_Text_8:
# 183 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "I can maximize this Pokemon's\n"
	.string "{STR_VAR_2} IV. Shall I?$"

TechHouse_WeakSplitMax_Expert_Text_9:
# 189 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "This Pokemon's {STR_VAR_2} IV is\n"
	.string "already at its maximum. It can't get any\l"
	.string "higher!$"

TechHouse_WeakSplitMax_Expert_Text_10:
# 193 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "It's done! This Pokemon's\n"
	.string "{STR_VAR_2} IV is now at its\l"
	.string "maximum!$"

TechHouse_WeakSplitMax_Farewell_Text_0:
# 201 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Come back whenever you'd like to unlock\n"
	.string "that potential!$"

AbilityTutor_ChooseMon_Text_0:
# 207 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Alright, Please choose a Pokemon to\n"
	.string "check.$"

AbilityTutor_NotInterested_Text_0:
# 216 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "Not interested? Come back if you\n"
	.string "change your mind.$"

AbilityTutor_NotValid_Text_0:
# 223 "data/maps/OldaleTown_TechHouse/scripts.pory"
	.string "I'm afraid I couldn't find anything for\n"
	.string "your Pokemon.$"
