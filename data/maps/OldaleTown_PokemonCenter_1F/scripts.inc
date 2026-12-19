OldaleTown_PokemonCenter_1F_MapScripts::
# 2 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, OldaleTown_PokemonCenter_1F_OnTransition
# 3 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0


OldaleTown_PokemonCenter_1F_OnTransition:
# 7 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	setrespawn HEAL_LOCATION_OLDALE_TOWN
# 8 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	call Common_EventScript_UpdateBrineyLocation
	end


OldaleTown_PokemonCenter_1F_EventScript_Nurse::
# 13 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x800B, LOCALID_OLDALE_NURSE
# 14 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	call Common_EventScript_PkmnCenterNurse
# 15 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	waitmessage
# 16 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 17 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	release
	end


OldaleTown_PokemonCenter_1F_EventScript_Tutor::
# 22 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	call Common_EventScript_PkmnCenterTutor
# 23 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	waitmessage
# 24 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 25 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	release
	end


OldaleTown_PokemonCenter_1F_EventScript_Gentleman::
# 30 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_Text_TrainersCanUsePC, MSGBOX_NPC
	end


OldaleTown_PokemonCenter_1F_EventScript_Boy::
# 35 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_Text_PokemonCentersAreGreat, MSGBOX_NPC
	end


OldaleTown_PokemonCenter_1F_EventScript_Girl::
# 40 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	lock
# 41 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	faceplayer
# 42 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SYS_POKEDEX_GET, OldaleTown_PokemonCenter_1F_EventScript_WirelessClubAvailable
# 43 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_Text_WirelessClubNotAvailable, MSGBOX_DEFAULT
# 44 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	release
	end


OldaleTown_PokemonCenter_1F_EventScript_WirelessClubAvailable::
# 49 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_Text_TradedInWirelessClub, MSGBOX_DEFAULT
# 50 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	release
	end


OldaleTown_PokemonCenter_1F_EventScript_FatMan::
# 55 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	lock
# 56 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	faceplayer
# 57 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	specialvar VAR_RESULT, IsDebugModeEnabled
# 58 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq OldaleTown_PokemonCenter_1F_EventScript_FatMan_2
# 65 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_5
# 66 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_6
# 67 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_7
# 68 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_8
OldaleTown_PokemonCenter_1F_EventScript_FatMan_1:
# 70 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	release
	end

OldaleTown_PokemonCenter_1F_EventScript_FatMan_2:
# 59 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_0
# 60 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_1
# 61 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_2
# 62 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_3
# 63 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_4
	goto OldaleTown_PokemonCenter_1F_EventScript_FatMan_1


OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_0:
# 59 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Ah, you're a special debug game player!$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_1:
# 60 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "During a fight, you can press SELECT to\n"
	.string "open the battle debug menu.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_2:
# 61 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "You can get hidden information like\n"
	.string "even what the opponent will do.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_3:
# 62 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Careful, though! You can actually\n"
	.string "change a POKéMON's stats in there!$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_4:
# 63 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "If you want to play more honest, turn\n"
	.string "debug mode off, and you still get some\l"
	.string "more limited info from the battle menu,\l"
	.string "so long as you have a Pokedex.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_5:
# 65 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Calculating damage by yourself is too\n"
	.string "difficult.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_6:
# 66 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Luckily, if you have a Pokedex, you can\n"
	.string "press SELECT during a battle to check\l"
	.string "battle info.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_7:
# 67 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "It tells you opponent information and\n"
	.string "even possible damage they could do.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_8:
# 68 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Just remember the maximum range damage\n"
	.string "includes critical hits.$"

OldaleTown_PokemonCenter_1F_Text_TrainersCanUsePC:
# 74 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "That PC in the corner there is\n"
	.string "for any POKéMON TRAINER to use.\p"
	.string "Naturally, that means you're welcome\n"
	.string "to use it, too.$"

OldaleTown_PokemonCenter_1F_Text_PokemonCentersAreGreat:
# 81 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "POKéMON CENTERS are great!\p"
	.string "You can use their services as much\n"
	.string "as you like, and it's all for free.\l"
	.string "You never have to worry!$"

OldaleTown_PokemonCenter_1F_Text_WirelessClubNotAvailable:
# 88 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "The POKéMON WIRELESS CLUB on\n"
	.string "the second floor was built recently.\p"
	.string "But they say they're still making\n"
	.string "adjustments.$"

OldaleTown_PokemonCenter_1F_Text_TradedInWirelessClub:
# 95 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "The POKéMON WIRELESS CLUB on\n"
	.string "the second floor was built recently.\p"
	.string "I traded POKéMON right away.$"
