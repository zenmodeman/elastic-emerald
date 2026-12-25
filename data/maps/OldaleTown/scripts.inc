# 1 "data/maps/OldaleTown/scripts.pory"

# 2 "data/maps/OldaleTown/scripts.pory"
OldaleTown_MapScripts::
# 3 "data/maps/OldaleTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, OldaleTown_OnTransition
# 4 "data/maps/OldaleTown/scripts.pory"
	.byte 0
# 5 "data/maps/OldaleTown/scripts.pory"

# 6 "data/maps/OldaleTown/scripts.pory"
OldaleTown_OnTransition:
# 7 "data/maps/OldaleTown/scripts.pory"
	call Common_EventScript_SetupRivalGfxId
# 8 "data/maps/OldaleTown/scripts.pory"
	setflag FLAG_VISITED_OLDALE_TOWN
# 9 "data/maps/OldaleTown/scripts.pory"
	call_if_unset FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_BlockWestEntrance
# 10 "data/maps/OldaleTown/scripts.pory"
	call_if_unset FLAG_RECEIVED_POTION_OLDALE, OldaleTown_EventScript_MoveMartEmployee
# 11 "data/maps/OldaleTown/scripts.pory"
	call_if_set FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_SetOldaleState
# 12 "data/maps/OldaleTown/scripts.pory"
	end
# 13 "data/maps/OldaleTown/scripts.pory"

# 14 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_SetOldaleState::
# 15 "data/maps/OldaleTown/scripts.pory"
	setvar VAR_OLDALE_TOWN_STATE, 1
# 16 "data/maps/OldaleTown/scripts.pory"
	return
# 17 "data/maps/OldaleTown/scripts.pory"

# 18 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_BlockWestEntrance::
# 19 "data/maps/OldaleTown/scripts.pory"
	setobjectxyperm LOCALID_FOOTPRINTS_MAN, 1, 11
# 20 "data/maps/OldaleTown/scripts.pory"
	setobjectmovementtype LOCALID_FOOTPRINTS_MAN, MOVEMENT_TYPE_FACE_LEFT
# 21 "data/maps/OldaleTown/scripts.pory"
	return
# 22 "data/maps/OldaleTown/scripts.pory"

# 23 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_MoveMartEmployee::
# 24 "data/maps/OldaleTown/scripts.pory"
	setobjectxyperm LOCALID_OLDALE_MART_EMPLOYEE, 13, 14
# 25 "data/maps/OldaleTown/scripts.pory"
	setobjectmovementtype LOCALID_OLDALE_MART_EMPLOYEE, MOVEMENT_TYPE_FACE_DOWN
# 26 "data/maps/OldaleTown/scripts.pory"
	return
# 27 "data/maps/OldaleTown/scripts.pory"

# 28 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_TownSign::
# 29 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_TownSign, MSGBOX_SIGN
# 30 "data/maps/OldaleTown/scripts.pory"
	end
# 31 "data/maps/OldaleTown/scripts.pory"

# 32 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_Girl::
# 33 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_CenterRest, MSGBOX_NPC
# 34 "data/maps/OldaleTown/scripts.pory"
	end
# 35 "data/maps/OldaleTown/scripts.pory"

# 36 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_MartEmployee::
# 37 "data/maps/OldaleTown/scripts.pory"
	lock
# 38 "data/maps/OldaleTown/scripts.pory"
	faceplayer
# 39 "data/maps/OldaleTown/scripts.pory"
	goto_if_set FLAG_RECEIVED_POTION_OLDALE, OldaleTown_EventScript_ExplainPotion
# 40 "data/maps/OldaleTown/scripts.pory"
	goto_if_set FLAG_TEMP_1, OldaleTown_EventScript_ExplainPotion
# 41 "data/maps/OldaleTown/scripts.pory"
	setflag FLAG_TEMP_1
# 42 "data/maps/OldaleTown/scripts.pory"
	playbgm MUS_FOLLOW_ME, FALSE
# 43 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_IWorkAtPokemonMart, MSGBOX_DEFAULT
# 44 "data/maps/OldaleTown/scripts.pory"
	closemessage
# 45 "data/maps/OldaleTown/scripts.pory"
	switch VAR_FACING
# 46 "data/maps/OldaleTown/scripts.pory"
	case DIR_SOUTH, OldaleTown_EventScript_GoToMartSouth
# 47 "data/maps/OldaleTown/scripts.pory"
	case DIR_NORTH, OldaleTown_EventScript_GoToMartNorth
# 48 "data/maps/OldaleTown/scripts.pory"
	case DIR_EAST, OldaleTown_EventScript_GoToMartEast
# 49 "data/maps/OldaleTown/scripts.pory"
	end
# 50 "data/maps/OldaleTown/scripts.pory"

# 51 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_GoToMartSouth::
# 52 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeSouth
# 53 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerSouth
# 54 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 55 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_ExplainPokemonMart
# 56 "data/maps/OldaleTown/scripts.pory"
	end
# 57 "data/maps/OldaleTown/scripts.pory"

# 58 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_GoToMartNorth::
# 59 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeNorth
# 60 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerNorth
# 61 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 62 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_ExplainPokemonMart
# 63 "data/maps/OldaleTown/scripts.pory"
	end
# 64 "data/maps/OldaleTown/scripts.pory"

# 65 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_GoToMartEast::
# 66 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerEast
# 67 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeEast
# 68 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 69 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_ExplainPokemonMart
# 70 "data/maps/OldaleTown/scripts.pory"
	end
# 71 "data/maps/OldaleTown/scripts.pory"

# 72 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_ExplainPokemonMart::
# 73 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_ThisIsAPokemonMart, MSGBOX_DEFAULT
# 74 "data/maps/OldaleTown/scripts.pory"
	giveitem ITEM_POTION
# 75 "data/maps/OldaleTown/scripts.pory"
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_BagIsFull
# 76 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_PotionExplanation, MSGBOX_DEFAULT
# 77 "data/maps/OldaleTown/scripts.pory"
	setflag FLAG_RECEIVED_POTION_OLDALE
# 78 "data/maps/OldaleTown/scripts.pory"
	fadedefaultbgm
# 79 "data/maps/OldaleTown/scripts.pory"
	release
# 80 "data/maps/OldaleTown/scripts.pory"
	end
# 81 "data/maps/OldaleTown/scripts.pory"

# 82 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_ExplainPotion::
# 83 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_PotionExplanation, MSGBOX_DEFAULT
# 84 "data/maps/OldaleTown/scripts.pory"
	release
# 85 "data/maps/OldaleTown/scripts.pory"
	end
# 86 "data/maps/OldaleTown/scripts.pory"

# 87 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_BagIsFull::
# 88 "data/maps/OldaleTown/scripts.pory"
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
# 89 "data/maps/OldaleTown/scripts.pory"
	fadedefaultbgm
# 90 "data/maps/OldaleTown/scripts.pory"
	release
# 91 "data/maps/OldaleTown/scripts.pory"
	end
# 92 "data/maps/OldaleTown/scripts.pory"

# 93 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_EmployeeEast:
# 94 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 95 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 96 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 97 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 98 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 99 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 100 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 101 "data/maps/OldaleTown/scripts.pory"
	walk_in_place_faster_down
# 102 "data/maps/OldaleTown/scripts.pory"
	step_end
# 103 "data/maps/OldaleTown/scripts.pory"

# 104 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_EmployeeSouth:
# 105 "data/maps/OldaleTown/scripts.pory"
	walk_left
# 106 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 107 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 108 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 109 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 110 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 111 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 112 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 113 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 114 "data/maps/OldaleTown/scripts.pory"
	walk_in_place_faster_down
# 115 "data/maps/OldaleTown/scripts.pory"
	step_end
# 116 "data/maps/OldaleTown/scripts.pory"

# 117 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_EmployeeNorth:
# 118 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 119 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 120 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 121 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 122 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 123 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 124 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 125 "data/maps/OldaleTown/scripts.pory"
	walk_in_place_faster_down
# 126 "data/maps/OldaleTown/scripts.pory"
	step_end
# 127 "data/maps/OldaleTown/scripts.pory"

# 128 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_Unknown1:
# 129 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 130 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 131 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 132 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 133 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 134 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 135 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 136 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 137 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 138 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 139 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 140 "data/maps/OldaleTown/scripts.pory"
	delay_8
# 141 "data/maps/OldaleTown/scripts.pory"
	walk_in_place_faster_down
# 142 "data/maps/OldaleTown/scripts.pory"
	step_end
# 143 "data/maps/OldaleTown/scripts.pory"

# 144 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_PlayerEast:
# 145 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 146 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 147 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 148 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 149 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 150 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 151 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 152 "data/maps/OldaleTown/scripts.pory"
	step_end
# 153 "data/maps/OldaleTown/scripts.pory"

# 154 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_PlayerSouth:
# 155 "data/maps/OldaleTown/scripts.pory"
	delay_16
# 156 "data/maps/OldaleTown/scripts.pory"
	delay_16
# 157 "data/maps/OldaleTown/scripts.pory"
	delay_16
# 158 "data/maps/OldaleTown/scripts.pory"
	delay_16
# 159 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 160 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 161 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 162 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 163 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 164 "data/maps/OldaleTown/scripts.pory"
	step_end
# 165 "data/maps/OldaleTown/scripts.pory"

# 166 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_PlayerNorth:
# 167 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 168 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 169 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 170 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 171 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 172 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 173 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 174 "data/maps/OldaleTown/scripts.pory"
	step_end
# 175 "data/maps/OldaleTown/scripts.pory"

# 176 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_Unknown2:
# 177 "data/maps/OldaleTown/scripts.pory"
	walk_left
# 178 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 179 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 180 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 181 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 182 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 183 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 184 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 185 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 186 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 187 "data/maps/OldaleTown/scripts.pory"
	walk_up
# 188 "data/maps/OldaleTown/scripts.pory"
	step_end
# 189 "data/maps/OldaleTown/scripts.pory"

# 190 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_FootprintsMan::
# 191 "data/maps/OldaleTown/scripts.pory"
	lock
# 192 "data/maps/OldaleTown/scripts.pory"
	faceplayer
# 193 "data/maps/OldaleTown/scripts.pory"
	goto_if_set FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_NotBlockingPath
# 194 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_DiscoveredFootprints, MSGBOX_DEFAULT
# 195 "data/maps/OldaleTown/scripts.pory"
	closemessage
# 196 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_FOOTPRINTS_MAN, Common_Movement_FaceOriginalDirection
# 197 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 198 "data/maps/OldaleTown/scripts.pory"
	release
# 199 "data/maps/OldaleTown/scripts.pory"
	end
# 200 "data/maps/OldaleTown/scripts.pory"

# 201 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_BlockedPath::
# 202 "data/maps/OldaleTown/scripts.pory"
	lockall
# 203 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerStepBack
# 204 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_FOOTPRINTS_MAN, OldaleTown_Movement_BackUp
# 205 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 206 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_WaitDontComeInHere, MSGBOX_DEFAULT
# 207 "data/maps/OldaleTown/scripts.pory"
	closemessage
# 208 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_FOOTPRINTS_MAN, OldaleTown_Movement_ReturnToOriginalPosition
# 209 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 210 "data/maps/OldaleTown/scripts.pory"
	releaseall
# 211 "data/maps/OldaleTown/scripts.pory"
	end
# 212 "data/maps/OldaleTown/scripts.pory"

# 213 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_NotBlockingPath::
# 214 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_FinishedSketchingFootprints, MSGBOX_DEFAULT
# 215 "data/maps/OldaleTown/scripts.pory"
	release
# 216 "data/maps/OldaleTown/scripts.pory"
	end
# 217 "data/maps/OldaleTown/scripts.pory"

# 218 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_Rival::
# 219 "data/maps/OldaleTown/scripts.pory"
	lockall
# 220 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_RIVAL, Common_Movement_FacePlayer
# 221 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 222 "data/maps/OldaleTown/scripts.pory"
	setvar VAR_0x8009, 0
# 223 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_ShowRivalMessage
# 224 "data/maps/OldaleTown/scripts.pory"
	end
# 225 "data/maps/OldaleTown/scripts.pory"

# 226 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_RivalTrigger1::
# 227 "data/maps/OldaleTown/scripts.pory"
	lockall
# 228 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer1
# 229 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 230 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 231 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 232 "data/maps/OldaleTown/scripts.pory"
	setvar VAR_0x8009, 1
# 233 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_ShowRivalMessage
# 234 "data/maps/OldaleTown/scripts.pory"
	end
# 235 "data/maps/OldaleTown/scripts.pory"

# 236 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_RivalTrigger2::
# 237 "data/maps/OldaleTown/scripts.pory"
	lockall
# 238 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer2
# 239 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 240 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 241 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 242 "data/maps/OldaleTown/scripts.pory"
	setvar VAR_0x8009, 1
# 243 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_ShowRivalMessage
# 244 "data/maps/OldaleTown/scripts.pory"
	end
# 245 "data/maps/OldaleTown/scripts.pory"

# 246 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_RivalTrigger3::
# 247 "data/maps/OldaleTown/scripts.pory"
	lockall
# 248 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer3
# 249 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 250 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 251 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 252 "data/maps/OldaleTown/scripts.pory"
	setvar VAR_0x8009, 1
# 253 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_ShowRivalMessage
# 254 "data/maps/OldaleTown/scripts.pory"
	end
# 255 "data/maps/OldaleTown/scripts.pory"

# 256 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_ShowRivalMessage::
# 257 "data/maps/OldaleTown/scripts.pory"
	checkplayergender
# 258 "data/maps/OldaleTown/scripts.pory"
	goto_if_eq VAR_RESULT, MALE, OldaleTown_EventScript_ShowMayMessage
# 259 "data/maps/OldaleTown/scripts.pory"
	goto_if_eq VAR_RESULT, FEMALE, OldaleTown_EventScript_ShowBrendanMessage
# 260 "data/maps/OldaleTown/scripts.pory"
	end
# 261 "data/maps/OldaleTown/scripts.pory"

# 262 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_ShowMayMessage::
# 263 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_MayLetsGoBack, MSGBOX_DEFAULT
# 264 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_RivalFinish
# 265 "data/maps/OldaleTown/scripts.pory"
	end
# 266 "data/maps/OldaleTown/scripts.pory"

# 267 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_ShowBrendanMessage::
# 268 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_BrendanLetsGoBack, MSGBOX_DEFAULT
# 269 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_RivalFinish
# 270 "data/maps/OldaleTown/scripts.pory"
	end
# 271 "data/maps/OldaleTown/scripts.pory"

# 272 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_RivalFinish::
# 273 "data/maps/OldaleTown/scripts.pory"
	closemessage
# 274 "data/maps/OldaleTown/scripts.pory"
	call_if_eq VAR_0x8009, 0, OldaleTown_EventScript_DoExitMovement1
# 275 "data/maps/OldaleTown/scripts.pory"
	call_if_eq VAR_0x8009, 1, OldaleTown_EventScript_DoExitMovement2
# 276 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
# 277 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 278 "data/maps/OldaleTown/scripts.pory"
	removeobject LOCALID_OLDALE_RIVAL
# 279 "data/maps/OldaleTown/scripts.pory"
	setvar VAR_OLDALE_RIVAL_STATE, 2
# 280 "data/maps/OldaleTown/scripts.pory"
	setflag FLAG_HIDE_OLDALE_TOWN_RIVAL
# 281 "data/maps/OldaleTown/scripts.pory"
	releaseall
# 282 "data/maps/OldaleTown/scripts.pory"
	end
# 283 "data/maps/OldaleTown/scripts.pory"

# 284 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_DoExitMovement1::
# 285 "data/maps/OldaleTown/scripts.pory"
	goto_if_ne VAR_FACING, DIR_SOUTH, OldaleTown_EventScript_DoExitMovement2
# 286 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
# 287 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 288 "data/maps/OldaleTown/scripts.pory"
	return
# 289 "data/maps/OldaleTown/scripts.pory"

# 290 "data/maps/OldaleTown/scripts.pory"
OldaleTown_EventScript_DoExitMovement2::
# 291 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, OldaleTown_Movement_WatchRivalExit
# 292 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
# 293 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 294 "data/maps/OldaleTown/scripts.pory"
	return
# 295 "data/maps/OldaleTown/scripts.pory"

# 296 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_RivalApproachPlayer1:
# 297 "data/maps/OldaleTown/scripts.pory"
	walk_left
# 298 "data/maps/OldaleTown/scripts.pory"
	walk_left
# 299 "data/maps/OldaleTown/scripts.pory"
	step_end
# 300 "data/maps/OldaleTown/scripts.pory"

# 301 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_RivalApproachPlayer2:
# 302 "data/maps/OldaleTown/scripts.pory"
	walk_left
# 303 "data/maps/OldaleTown/scripts.pory"
	step_end
# 304 "data/maps/OldaleTown/scripts.pory"

# 305 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_RivalApproachPlayer3:
# 306 "data/maps/OldaleTown/scripts.pory"
	face_left
# 307 "data/maps/OldaleTown/scripts.pory"
	step_end
# 308 "data/maps/OldaleTown/scripts.pory"

# 309 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_RivalExit:
# 310 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 311 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 312 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 313 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 314 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 315 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 316 "data/maps/OldaleTown/scripts.pory"
	step_end
# 317 "data/maps/OldaleTown/scripts.pory"

# 318 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_WatchRivalExit:
# 319 "data/maps/OldaleTown/scripts.pory"
	delay_8
# 320 "data/maps/OldaleTown/scripts.pory"
	delay_4
# 321 "data/maps/OldaleTown/scripts.pory"
	walk_in_place_faster_down
# 322 "data/maps/OldaleTown/scripts.pory"
	step_end
# 323 "data/maps/OldaleTown/scripts.pory"

# 324 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_PlayerStepBack:
# 325 "data/maps/OldaleTown/scripts.pory"
	delay_8
# 326 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 327 "data/maps/OldaleTown/scripts.pory"
	step_end
# 328 "data/maps/OldaleTown/scripts.pory"

# 329 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_BackUp:
# 330 "data/maps/OldaleTown/scripts.pory"
	walk_fast_up
# 331 "data/maps/OldaleTown/scripts.pory"
	walk_in_place_faster_left
# 332 "data/maps/OldaleTown/scripts.pory"
	lock_facing_direction
# 333 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 334 "data/maps/OldaleTown/scripts.pory"
	unlock_facing_direction
# 335 "data/maps/OldaleTown/scripts.pory"
	step_end
# 336 "data/maps/OldaleTown/scripts.pory"

# 337 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_ReturnToOriginalPosition:
# 338 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 339 "data/maps/OldaleTown/scripts.pory"
	walk_left
# 340 "data/maps/OldaleTown/scripts.pory"
	step_end
# 341 "data/maps/OldaleTown/scripts.pory"

# 342 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Text_CenterRest:
# 343 "data/maps/OldaleTown/scripts.pory"
	.string "I asked to take a little rest at the\n"
# 344 "data/maps/OldaleTown/scripts.pory"
	.string "Pokémon Center.\p"
# 345 "data/maps/OldaleTown/scripts.pory"
	.string "When I woke up, eight whole hours\n"
# 346 "data/maps/OldaleTown/scripts.pory"
	.string "had gone by! Some nap…$"
# 347 "data/maps/OldaleTown/scripts.pory"

# 348 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Text_IWorkAtPokemonMart:
# 349 "data/maps/OldaleTown/scripts.pory"
	.string "Hi!\n"
# 350 "data/maps/OldaleTown/scripts.pory"
	.string "I work at a POKéMON MART.\p"
# 351 "data/maps/OldaleTown/scripts.pory"
	.string "Can I get you to come with me?$"
# 352 "data/maps/OldaleTown/scripts.pory"

# 353 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Text_ThisIsAPokemonMart:
# 354 "data/maps/OldaleTown/scripts.pory"
	.string "This is a POKéMON MART.\n"
# 355 "data/maps/OldaleTown/scripts.pory"
	.string "Just look for our blue roof.\p"
# 356 "data/maps/OldaleTown/scripts.pory"
	.string "We sell a variety of goods including\n"
# 357 "data/maps/OldaleTown/scripts.pory"
	.string "POKé BALLS for catching POKéMON.\p"
# 358 "data/maps/OldaleTown/scripts.pory"
	.string "Here, I'd like you to have this as\n"
# 359 "data/maps/OldaleTown/scripts.pory"
	.string "a promotional item.$"
# 360 "data/maps/OldaleTown/scripts.pory"

# 361 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Text_PotionExplanation:
# 362 "data/maps/OldaleTown/scripts.pory"
	.string "A POTION can be used anytime, so it's\n"
# 363 "data/maps/OldaleTown/scripts.pory"
	.string "even more useful than a POKéMON CENTER\l"
# 364 "data/maps/OldaleTown/scripts.pory"
	.string "in certain situations.$"
# 365 "data/maps/OldaleTown/scripts.pory"

# 366 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Text_WaitDontComeInHere:
# 367 "data/maps/OldaleTown/scripts.pory"
	.string "Aaaaah! Wait!\n"
# 368 "data/maps/OldaleTown/scripts.pory"
	.string "Please don't come in here.\p"
# 369 "data/maps/OldaleTown/scripts.pory"
	.string "I just discovered the footprints of\n"
# 370 "data/maps/OldaleTown/scripts.pory"
	.string "a rare POKéMON!\p"
# 371 "data/maps/OldaleTown/scripts.pory"
	.string "Wait until I finish sketching\n"
# 372 "data/maps/OldaleTown/scripts.pory"
	.string "them, okay?$"
# 373 "data/maps/OldaleTown/scripts.pory"

# 374 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Text_DiscoveredFootprints:
# 375 "data/maps/OldaleTown/scripts.pory"
	.string "I just discovered the footprints of\n"
# 376 "data/maps/OldaleTown/scripts.pory"
	.string "a rare POKéMON!\p"
# 377 "data/maps/OldaleTown/scripts.pory"
	.string "Wait until I finish sketching\n"
# 378 "data/maps/OldaleTown/scripts.pory"
	.string "them, okay?$"
# 379 "data/maps/OldaleTown/scripts.pory"

# 380 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Text_FinishedSketchingFootprints:
# 381 "data/maps/OldaleTown/scripts.pory"
	.string "I finished sketching the footprints of\n"
# 382 "data/maps/OldaleTown/scripts.pory"
	.string "a rare POKéMON.\p"
# 383 "data/maps/OldaleTown/scripts.pory"
	.string "But it turns out they were only my\n"
# 384 "data/maps/OldaleTown/scripts.pory"
	.string "own footprints…\p"
# 385 "data/maps/OldaleTown/scripts.pory"
	.string "But west of here on Route 102, I saw\n"
# 386 "data/maps/OldaleTown/scripts.pory"
	.string "tiny paw prints rimmed with frost!\p"
# 387 "data/maps/OldaleTown/scripts.pory"
	.string "Have you ever heard of a white Vulpix\n"
# 388 "data/maps/OldaleTown/scripts.pory"
	.string "living in Hoenn?$"
# 389 "data/maps/OldaleTown/scripts.pory"

# 390 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Text_MayLetsGoBack:
# 391 "data/maps/OldaleTown/scripts.pory"
	.string "MAY: {PLAYER}{KUN}!\n"
# 392 "data/maps/OldaleTown/scripts.pory"
	.string "Over here!\l"
# 393 "data/maps/OldaleTown/scripts.pory"
	.string "Let's hurry home!$"
# 394 "data/maps/OldaleTown/scripts.pory"

# 395 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Text_BrendanLetsGoBack:
# 396 "data/maps/OldaleTown/scripts.pory"
	.string "BRENDAN: I'm heading back to my dad's\n"
# 397 "data/maps/OldaleTown/scripts.pory"
	.string "LAB now.\l"
# 398 "data/maps/OldaleTown/scripts.pory"
	.string "{PLAYER}, you should hustle back, too.$"
# 399 "data/maps/OldaleTown/scripts.pory"

# 400 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Text_TownSign:
# 401 "data/maps/OldaleTown/scripts.pory"
	.string "OLDALE TOWN\n"
# 402 "data/maps/OldaleTown/scripts.pory"
	.string "“Where things start off scarce.”$"

OldaleTown_EventScript_Fisherman::
# 418 "data/maps/OldaleTown/scripts.pory"
	lock
# 419 "data/maps/OldaleTown/scripts.pory"
	faceplayer
# 420 "data/maps/OldaleTown/scripts.pory"
	goto_if_unset FLAG_RECEIVED_OLD_ROD, OldaleTown_EventScript_Fisherman_2
# 437 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_Fisherman_Text_3
OldaleTown_EventScript_Fisherman_1:
# 439 "data/maps/OldaleTown/scripts.pory"
	release
	end

OldaleTown_EventScript_Fisherman_2:
# 421 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_Fisherman_Text_0, MSGBOX_YESNO
# 422 "data/maps/OldaleTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq OldaleTown_EventScript_Fisherman_5
# 434 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_Fisherman_Text_2
	goto OldaleTown_EventScript_Fisherman_1

OldaleTown_EventScript_Fisherman_5:
# 423 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_Fisherman_Text_1
# 424 "data/maps/OldaleTown/scripts.pory"
	giveitem ITEM_OLD_ROD
# 425 "data/maps/OldaleTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq OldaleTown_EventScript_Fisherman_9
# 430 "data/maps/OldaleTown/scripts.pory"
	setflag FLAG_RECEIVED_OLD_ROD
# 431 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_Text_ThrowInFishingAdvice
	goto OldaleTown_EventScript_Fisherman_1

OldaleTown_EventScript_Fisherman_9:
# 426 "data/maps/OldaleTown/scripts.pory"
	call Common_EventScript_ShowBagIsFull
# 427 "data/maps/OldaleTown/scripts.pory"
	release
	end


OldaleTown_EventScript_Taxi::
# 444 "data/maps/OldaleTown/scripts.pory"
	lock
# 445 "data/maps/OldaleTown/scripts.pory"
	faceplayer
# 446 "data/maps/OldaleTown/scripts.pory"
	call OldaleTown_EventScript_TaxiConversation
# 447 "data/maps/OldaleTown/scripts.pory"
	release
	end


OldaleTown_EventScript_TaxiConversation::
# 452 "data/maps/OldaleTown/scripts.pory"
	goto_if_unset FLAG_SYS_FLY_GET, OldaleTown_EventScript_TaxiConversation_2
# 460 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_TaxiConversation_Text_3
OldaleTown_EventScript_TaxiConversation_1:
	return

OldaleTown_EventScript_TaxiConversation_2:
# 453 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_TaxiConversation_Text_0
# 454 "data/maps/OldaleTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 455 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_TaxiConversation_Text_1
# 456 "data/maps/OldaleTown/scripts.pory"
	waitfanfare
# 457 "data/maps/OldaleTown/scripts.pory"
	setflag FLAG_SYS_FLY_GET
# 458 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_TaxiConversation_Text_2
	goto OldaleTown_EventScript_TaxiConversation_1


OldaleTown_EventScript_TaxiTriggerU2::
# 466 "data/maps/OldaleTown/scripts.pory"
	call OldaleTown_EventScript_TaxiNoticePlayer
# 467 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerApproachTaxiU2
# 468 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_TaxiFinishApproach
	return


OldaleTown_EventScript_TaxiTriggerU2L::
# 472 "data/maps/OldaleTown/scripts.pory"
	call OldaleTown_EventScript_TaxiNoticePlayer
# 473 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerApproachTaxiU2L
# 474 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_TaxiFinishApproach
	return


OldaleTown_EventScript_TaxiTriggerFromNorthLeft::
# 478 "data/maps/OldaleTown/scripts.pory"
	call OldaleTown_EventScript_TaxiNoticePlayer
# 479 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerApproachTaxiFromNorthLeft
# 480 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_TaxiFinishApproach
	return


OldaleTown_EventScript_TaxiTriggerU2R::
# 484 "data/maps/OldaleTown/scripts.pory"
	call OldaleTown_EventScript_TaxiNoticePlayer
# 485 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerApproachTaxiU2R
# 486 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_TaxiFinishApproach
	return


OldaleTown_EventScript_TaxiTriggerFromNorthRight::
# 490 "data/maps/OldaleTown/scripts.pory"
	call OldaleTown_EventScript_TaxiNoticePlayer
# 491 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerApproachTaxiFromNorthRight
# 492 "data/maps/OldaleTown/scripts.pory"
	goto OldaleTown_EventScript_TaxiFinishApproach
	return


OldaleTown_EventScript_TaxiNoticePlayer::
# 496 "data/maps/OldaleTown/scripts.pory"
	goto_if_set FLAG_SYS_FLY_GET, OldaleTown_EventScript_TaxiNoticePlayer_2
# 499 "data/maps/OldaleTown/scripts.pory"
	lockall
# 500 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_RIDE_CALLER_MAN, OldaleTown_Movement_TaxiFaceUp
# 501 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 502 "data/maps/OldaleTown/scripts.pory"
	playse SE_PIN
# 503 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_RIDE_CALLER_MAN, Common_Movement_ExclamationMark
# 504 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 505 "data/maps/OldaleTown/scripts.pory"
	applymovement LOCALID_OLDALE_RIDE_CALLER_MAN, Common_Movement_Delay48
# 506 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 507 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_TaxiNoticePlayer_Text_0
# 508 "data/maps/OldaleTown/scripts.pory"
	closemessage
	return

OldaleTown_EventScript_TaxiNoticePlayer_2:
	end


OldaleTown_EventScript_TaxiFinishApproach::
# 513 "data/maps/OldaleTown/scripts.pory"
	waitmovement 0
# 514 "data/maps/OldaleTown/scripts.pory"
	call OldaleTown_EventScript_TaxiConversation
# 515 "data/maps/OldaleTown/scripts.pory"
	releaseall
	end


# 519 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_TaxiFaceUp:
# 520 "data/maps/OldaleTown/scripts.pory"
	face_up
# 521 "data/maps/OldaleTown/scripts.pory"
	step_end

# 524 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_PlayerApproachTaxiU2:
# 525 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 526 "data/maps/OldaleTown/scripts.pory"
	step_end

# 529 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_PlayerApproachTaxiU2L:
# 530 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 531 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 532 "data/maps/OldaleTown/scripts.pory"
	step_end

# 535 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_PlayerApproachTaxiFromNorthLeft:
# 536 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 537 "data/maps/OldaleTown/scripts.pory"
	walk_right
# 538 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 539 "data/maps/OldaleTown/scripts.pory"
	step_end

# 542 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_PlayerApproachTaxiU2R:
# 543 "data/maps/OldaleTown/scripts.pory"
	walk_left
# 544 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 545 "data/maps/OldaleTown/scripts.pory"
	step_end

# 548 "data/maps/OldaleTown/scripts.pory"
OldaleTown_Movement_PlayerApproachTaxiFromNorthRight:
# 549 "data/maps/OldaleTown/scripts.pory"
	walk_left
# 550 "data/maps/OldaleTown/scripts.pory"
	walk_left
# 551 "data/maps/OldaleTown/scripts.pory"
	walk_down
# 552 "data/maps/OldaleTown/scripts.pory"
	step_end

OldaleTown_EventScript_RuinsSign::
# 556 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_RuinsSign_Text_0, MSGBOX_SIGN
	return


OldaleTown_EventScript_MintCollector::
# 562 "data/maps/OldaleTown/scripts.pory"
	lock
# 563 "data/maps/OldaleTown/scripts.pory"
	faceplayer
# 564 "data/maps/OldaleTown/scripts.pory"
	goto_if_unset FLAG_RESOURCE_MODE, OldaleTown_EventScript_MintCollector_2
# 568 "data/maps/OldaleTown/scripts.pory"
	goto_if_set FLAG_BOUGHT_SERIOUS_MINTS, OldaleTown_EventScript_MintCollector_3
# 571 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_MintCollector_Text_4
# 572 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_MintCollector_Text_5
# 573 "data/maps/OldaleTown/scripts.pory"
	showmoneybox 0, 0
# 574 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_MintCollector_Text_6, MSGBOX_YESNO
# 575 "data/maps/OldaleTown/scripts.pory"
	hidemoneybox
# 576 "data/maps/OldaleTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq OldaleTown_EventScript_MintCollector_7
OldaleTown_EventScript_MintCollector_1:
# 593 "data/maps/OldaleTown/scripts.pory"
	release
	end

OldaleTown_EventScript_MintCollector_2:
# 565 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_MintCollector_Text_0
# 566 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_MintCollector_Text_1
# 567 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_MintCollector_Text_2
	goto OldaleTown_EventScript_MintCollector_1

OldaleTown_EventScript_MintCollector_3:
# 569 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_MintCollector_Text_3
	goto OldaleTown_EventScript_MintCollector_1

OldaleTown_EventScript_MintCollector_7:
# 577 "data/maps/OldaleTown/scripts.pory"
	checkmoney 12000
# 578 "data/maps/OldaleTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq OldaleTown_EventScript_MintCollector_9
# 581 "data/maps/OldaleTown/scripts.pory"
	giveitem ITEM_SERIOUS_MINT, 12
# 582 "data/maps/OldaleTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq OldaleTown_EventScript_MintCollector_12
# 588 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_MintCollector_Text_9
	goto OldaleTown_EventScript_MintCollector_1

OldaleTown_EventScript_MintCollector_9:
# 579 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_MintCollector_Text_7
	goto OldaleTown_EventScript_MintCollector_1

OldaleTown_EventScript_MintCollector_12:
# 583 "data/maps/OldaleTown/scripts.pory"
	removemoney 12000
# 584 "data/maps/OldaleTown/scripts.pory"
	setflag FLAG_BOUGHT_SERIOUS_MINTS
# 585 "data/maps/OldaleTown/scripts.pory"
	playse SE_SHOP
# 586 "data/maps/OldaleTown/scripts.pory"
	msgbox OldaleTown_EventScript_MintCollector_Text_8
	goto OldaleTown_EventScript_MintCollector_1


OldaleTown_EventScript_Fisherman_Text_0:
# 421 "data/maps/OldaleTown/scripts.pory"
	.string "This is one of my favorite fishing\n"
	.string "spots. Are you getting the itch to\l"
	.string "fish?$"

OldaleTown_EventScript_Fisherman_Text_1:
# 423 "data/maps/OldaleTown/scripts.pory"
	.string "I hear you, and I like what you're\n"
	.string "saying! I'll give you one of my fishing\l"
	.string "rods.$"

OldaleTown_EventScript_Fisherman_Text_2:
# 434 "data/maps/OldaleTown/scripts.pory"
	.string "Oh, is that so?\n That's too bad, then.$"

OldaleTown_EventScript_Fisherman_Text_3:
# 437 "data/maps/OldaleTown/scripts.pory"
	.string "Hope you're having a good time fishing!$"

OldaleTown_EventScript_TaxiConversation_Text_0:
# 453 "data/maps/OldaleTown/scripts.pory"
	.string "Hello, I manage the Corviknight ride\n"
	.string "system. I see you're missing out, so I'll\l"
	.string "give you a ride caller free of charge.$"

OldaleTown_EventScript_TaxiConversation_Text_1:
# 455 "data/maps/OldaleTown/scripts.pory"
	.string "{PLAYER} received the Corviknight\n"
	.string "Ride Caller!$"

OldaleTown_EventScript_TaxiConversation_Text_2:
# 458 "data/maps/OldaleTown/scripts.pory"
	.string "You should be able to Fly from your menu\n"
	.string "when you're outdoors. Hope you enjoy!$"

OldaleTown_EventScript_TaxiConversation_Text_3:
# 460 "data/maps/OldaleTown/scripts.pory"
	.string "Being able to fly is great isn't it? I'm\n"
	.string "glad to offer my services in Hoenn.$"

OldaleTown_EventScript_TaxiNoticePlayer_Text_0:
# 507 "data/maps/OldaleTown/scripts.pory"
	.string "Oh! You there! I haven't told you about\n"
	.string "our Corviknight ride service yet. Come\l"
	.string "here a moment, would you?$"

OldaleTown_EventScript_RuinsSign_Text_0:
# 556 "data/maps/OldaleTown/scripts.pory"
	.string "Oldale Ruins\n"
	.string "An Enigmatic Link to the Past.$"

OldaleTown_EventScript_MintCollector_Text_0:
# 565 "data/maps/OldaleTown/scripts.pory"
	.string "I'm purchasing a bunch of Serious Mints\n"
	.string "from this Mart!$"

OldaleTown_EventScript_MintCollector_Text_1:
# 566 "data/maps/OldaleTown/scripts.pory"
	.string "Mints are very valuable for serious\n"
	.string "trainers, and most Marts only sell\l"
	.string "certain types of mints.$"

OldaleTown_EventScript_MintCollector_Text_2:
# 567 "data/maps/OldaleTown/scripts.pory"
	.string "Once I got all the ones my team needs, I\n"
	.string "might sell them in other towns for\l"
	.string "profit.$"

OldaleTown_EventScript_MintCollector_Text_3:
# 569 "data/maps/OldaleTown/scripts.pory"
	.string "I made a killing on those mints!$"

OldaleTown_EventScript_MintCollector_Text_4:
# 571 "data/maps/OldaleTown/scripts.pory"
	.string "This mart ran out of Serious Mints and I\n"
	.string "bought the last ones!$"

OldaleTown_EventScript_MintCollector_Text_5:
# 572 "data/maps/OldaleTown/scripts.pory"
	.string "I can sell your a dozen if you'd like, but\n"
	.string "at twice the usual price.$"

OldaleTown_EventScript_MintCollector_Text_6:
# 574 "data/maps/OldaleTown/scripts.pory"
	.string "Buy 12 Serious Mints for ¥12,000?$"

OldaleTown_EventScript_MintCollector_Text_7:
# 579 "data/maps/OldaleTown/scripts.pory"
	.string "You're a little short. Come back when\n"
	.string "you've got enough!$"

OldaleTown_EventScript_MintCollector_Text_8:
# 586 "data/maps/OldaleTown/scripts.pory"
	.string "Pleasure doing business with you!$"

OldaleTown_EventScript_MintCollector_Text_9:
# 588 "data/maps/OldaleTown/scripts.pory"
	.string "Make room in your Bag or PC and come\n"
	.string "back. I'll hold them for you!$"

OldaleTown_Text_ThrowInFishingAdvice::
# 404 "data/maps/OldaleTown/scripts.pory"
	.string "And, as an added bonus, I'll even throw\n"
	.string "in a little fishing advice!\p"
	.string "First, you want to face the water,\n"
	.string "then use the ROD.\p"
	.string "Focus your mind…\n"
	.string "If you get a bite, pull on the ROD.\p"
	.string "Sometimes you can snag something\n"
	.string "immediately, but with bigger catches,\l"
	.string "you need to time the pulls on your ROD\l"
	.string "to haul them in.$"
