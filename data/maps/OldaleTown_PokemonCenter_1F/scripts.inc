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
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_0
# 43 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_1
# 44 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_2
# 45 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SYS_POKEDEX_GET, OldaleTown_PokemonCenter_1F_EventScript_Girl_2
# 48 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_4
OldaleTown_PokemonCenter_1F_EventScript_Girl_1:
# 50 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_5
# 51 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	release
	end

OldaleTown_PokemonCenter_1F_EventScript_Girl_2:
# 46 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_3
	goto OldaleTown_PokemonCenter_1F_EventScript_Girl_1


OldaleTown_PokemonCenter_1F_EventScript_FatMan::
# 56 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	lock
# 57 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	faceplayer
# 58 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	specialvar VAR_RESULT, IsDebugModeEnabled
# 59 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq OldaleTown_PokemonCenter_1F_EventScript_FatMan_2
# 67 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_6
# 68 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_7
# 69 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_8
# 70 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_9
OldaleTown_PokemonCenter_1F_EventScript_FatMan_1:
# 72 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	release
	end

OldaleTown_PokemonCenter_1F_EventScript_FatMan_2:
# 60 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_0
# 61 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_1
# 62 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_2
# 63 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_3
# 64 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_4
# 65 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_5
	goto OldaleTown_PokemonCenter_1F_EventScript_FatMan_1


OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_0:
# 42 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Real Pokémon enthusiasts gather\n"
	.string "upstairs at Pokémon Centers!$"

OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_1:
# 43 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "There's a Trainer up there who's just\n"
	.string "crazy about Furret! I only went up to\l"
	.string "pet it, and we talked about Double\l"
	.string "Battles for an hour!$"

OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_2:
# 44 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "If you've battled tons with a Sentret\n"
	.string "or Furret, I'll bet you two would hit it\l"
	.string "off!$"

OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_3:
# 46 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Oh, have you been to the Union Room\n"
	.string "yet?$"

OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_4:
# 48 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Once you get a Pokédex, you can visit\n"
	.string "the Union Room, too!$"

OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_5:
# 50 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Trainers from other regions drop by.\n"
	.string "You might even trade for a Pokémon from\l"
	.string "halfway around the world!$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_0:
# 60 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Ah, you're a special debug game player!$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_1:
# 61 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "During a fight, you can press SELECT to\n"
	.string "open the battle debug menu.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_2:
# 62 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "You can get hidden information like\n"
	.string "even what the opponent will do.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_3:
# 63 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Careful, though! You can actually\n"
	.string "change a POKéMON's stats in there!$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_4:
# 64 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "If you want to play more honest, turn\n"
	.string "debug mode off, and you still get some\l"
	.string "more limited info from the battle menu,\l"
	.string "so long as you have a Pokedex.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_5:
# 65 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "You can also unlock the overworld debug\n"
	.string "menu by pressing R + START!$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_6:
# 67 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Calculating damage by yourself is too\n"
	.string "difficult.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_7:
# 68 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Luckily, if you have a Pokedex, you can\n"
	.string "press SELECT during a battle to check\l"
	.string "battle info.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_8:
# 69 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "It tells you opponent information and\n"
	.string "even possible damage they could do.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_9:
# 70 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Just remember the maximum range damage\n"
	.string "includes critical hits.$"

OldaleTown_PokemonCenter_1F_Text_TrainersCanUsePC:
# 76 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "That PC in the corner there is\n"
	.string "for any POKéMON TRAINER to use.\p"
	.string "Naturally, that means you're welcome\n"
	.string "to use it, too.$"

OldaleTown_PokemonCenter_1F_Text_PokemonCentersAreGreat:
# 83 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "POKéMON CENTERS are great!\p"
	.string "You can use their services as much\n"
	.string "as you like, and it's all for free.\l"
	.string "You never have to worry!$"
