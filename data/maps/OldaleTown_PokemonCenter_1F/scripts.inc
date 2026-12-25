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
	lock
# 31 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	faceplayer
# 32 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_0
# 33 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_RESOURCE_MODE, OldaleTown_PokemonCenter_1F_EventScript_Gentleman_2
# 38 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_4
# 39 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_5
OldaleTown_PokemonCenter_1F_EventScript_Gentleman_1:
# 41 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	release
	end

OldaleTown_PokemonCenter_1F_EventScript_Gentleman_2:
# 34 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_1
# 35 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_2
# 36 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_3
	goto OldaleTown_PokemonCenter_1F_EventScript_Gentleman_1


OldaleTown_PokemonCenter_1F_EventScript_Boy::
# 46 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	lock
# 47 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	faceplayer
# 48 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_0
# 50 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_RESOURCE_MODE, OldaleTown_PokemonCenter_1F_EventScript_Boy_2
# 55 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_4
# 56 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_5
OldaleTown_PokemonCenter_1F_EventScript_Boy_1:
# 58 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	release
	end

OldaleTown_PokemonCenter_1F_EventScript_Boy_2:
# 51 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_1
# 52 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_2
# 53 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_3
	goto OldaleTown_PokemonCenter_1F_EventScript_Boy_1


OldaleTown_PokemonCenter_1F_EventScript_Girl::
# 63 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	lock
# 64 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	faceplayer
# 65 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_0
# 66 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_1
# 67 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_2
# 68 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SYS_POKEDEX_GET, OldaleTown_PokemonCenter_1F_EventScript_Girl_2
# 71 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_4
OldaleTown_PokemonCenter_1F_EventScript_Girl_1:
# 73 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_5
# 74 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	release
	end

OldaleTown_PokemonCenter_1F_EventScript_Girl_2:
# 69 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_3
	goto OldaleTown_PokemonCenter_1F_EventScript_Girl_1


OldaleTown_PokemonCenter_1F_EventScript_FatMan::
# 79 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	lock
# 80 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	faceplayer
# 81 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	specialvar VAR_RESULT, IsDebugModeEnabled
# 82 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq OldaleTown_PokemonCenter_1F_EventScript_FatMan_2
# 90 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_6
# 91 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_7
# 92 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_8
# 93 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_9
OldaleTown_PokemonCenter_1F_EventScript_FatMan_1:
# 95 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	release
	end

OldaleTown_PokemonCenter_1F_EventScript_FatMan_2:
# 83 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_0
# 84 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_1
# 85 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_2
# 86 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_3
# 87 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_4
# 88 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_5
	goto OldaleTown_PokemonCenter_1F_EventScript_FatMan_1


OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_0:
# 32 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Have you heard of the Underdog\n"
	.string "Meister? He's a wealthy fellow who\l"
	.string "thinks some Pokémon never get a fair\l"
	.string "chance.$"

OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_1:
# 34 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "If your Pokémon's Max Tier Points are 2\n"
	.string "or less, he pays for lessons here and at\l"
	.string "the Move Relearner's. Even if you've run\l"
	.string "out of points!$"

OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_2:
# 35 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "He'll even reimburse you for any TMs you\n"
	.string "use on them!$"

OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_3:
# 36 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Thinking of showing him a powerful\n"
	.string "Pokémon that hasn't evolved yet? You\l"
	.string "can't fool the Meister! He considers\l"
	.string "what it could become, too!$"

OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_4:
# 38 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Take a Pokémon with 30 Triumph Points\n"
	.string "to the service station here to claim its\l"
	.string "reward.$"

OldaleTown_PokemonCenter_1F_EventScript_Gentleman_Text_5:
# 39 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "The lower its Max Tier Points, the more\n"
	.string "IVs you can have maximized! Quite the\l"
	.string "philanthropist, isn't he?$"

OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_0:
# 48 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "This center's helper lady can teach\n"
	.string "tutor moves! The more badges you have,\l"
	.string "the better moves you can get.$"

OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_1:
# 51 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "I wanted to teach every Pokémon I\n"
	.string "caught a new move! Then I realized how\l"
	.string "quickly I'd run out of Tutor Points…$"

OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_2:
# 52 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Now I check what everyone can learn\n"
	.string "before I decide who gets a lesson.$"

OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_3:
# 53 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "You get more points for gaining gym\n"
	.string "badges, but I need those moves to make\l"
	.string "my team strong enough to begin with...$"

OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_4:
# 55 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "I have her teach more tutor moves\n"
	.string "whenever I catch a new Pokémon, since\l"
	.string "the lessons are free!$"

OldaleTown_PokemonCenter_1F_EventScript_Boy_Text_5:
# 56 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Some Pokémon can learn moves I'd never\n"
	.string "have expected. Sometimes one move is\l"
	.string "enough to earn a spot on my team!$"

OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_0:
# 65 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Real Pokémon enthusiasts gather\n"
	.string "upstairs at Pokémon Centers!$"

OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_1:
# 66 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "There's a Trainer up there who's just\n"
	.string "crazy about Furret! I only went up to\l"
	.string "pet it, and we talked about Double\l"
	.string "Battles for an hour!$"

OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_2:
# 67 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "If you've battled tons with a Sentret\n"
	.string "or Furret, I'll bet you two would hit it\l"
	.string "off!$"

OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_3:
# 69 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Oh, have you been to the Union Room\n"
	.string "upstairs yet?$"

OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_4:
# 71 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Once you get a Pokédex, you can visit\n"
	.string "the Union Room upstairs, too!$"

OldaleTown_PokemonCenter_1F_EventScript_Girl_Text_5:
# 73 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Trainers from other regions drop by.\n"
	.string "You might even trade for a Pokémon from\l"
	.string "halfway around the world!$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_0:
# 83 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Ah, you're a special debug game player!$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_1:
# 84 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "During a fight, you can press SELECT to\n"
	.string "open the battle debug menu.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_2:
# 85 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "You can get hidden information like\n"
	.string "even what the opponent will do.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_3:
# 86 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Careful, though! You can actually\n"
	.string "change a POKéMON's stats in there!$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_4:
# 87 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "If you want to play more honest, turn\n"
	.string "debug mode off, and you still get some\l"
	.string "more limited info from the battle menu,\l"
	.string "so long as you have a Pokedex.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_5:
# 88 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "You can also unlock the overworld debug\n"
	.string "menu by pressing R + START!$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_6:
# 90 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Calculating damage by yourself is too\n"
	.string "difficult.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_7:
# 91 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Luckily, if you have a Pokedex, you can\n"
	.string "press SELECT during a battle to check\l"
	.string "battle info.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_8:
# 92 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "It tells you opponent information and\n"
	.string "even possible damage they could do.$"

OldaleTown_PokemonCenter_1F_EventScript_FatMan_Text_9:
# 93 "data/maps/OldaleTown_PokemonCenter_1F/scripts.pory"
	.string "Just remember the maximum range damage\n"
	.string "includes critical hits.$"
