OldaleTown_House1_MapScripts::
	.byte 0


OldaleTown_House1_EventScript_Woman::
# 4 "data/maps/OldaleTown_House1/scripts.pory"
	lock
# 5 "data/maps/OldaleTown_House1/scripts.pory"
	faceplayer
# 6 "data/maps/OldaleTown_House1/scripts.pory"
	goto_if_set FLAG_EV_MODE, OldaleTown_House1_EventScript_Woman_2
# 12 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Woman_Text_4
# 13 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Woman_Text_5
# 14 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Woman_Text_6
# 15 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Woman_Text_7
OldaleTown_House1_EventScript_Woman_1:
# 17 "data/maps/OldaleTown_House1/scripts.pory"
	release
	end

OldaleTown_House1_EventScript_Woman_2:
# 7 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Woman_Text_0
# 8 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Woman_Text_1
# 9 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Woman_Text_2
# 10 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Woman_Text_3
	goto OldaleTown_House1_EventScript_Woman_1


OldaleTown_House1_EventScript_Cooltrainer::
# 22 "data/maps/OldaleTown_House1/scripts.pory"
	lock
# 23 "data/maps/OldaleTown_House1/scripts.pory"
	faceplayer
# 24 "data/maps/OldaleTown_House1/scripts.pory"
	goto_if_set FLAG_TIERED, OldaleTown_House1_EventScript_Cooltrainer_2
# 35 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_9
# 36 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_2
# 37 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_3
# 38 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_4
# 39 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_10
# 40 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_11
OldaleTown_House1_EventScript_Cooltrainer_1:
# 42 "data/maps/OldaleTown_House1/scripts.pory"
	release
	end

OldaleTown_House1_EventScript_Cooltrainer_2:
# 25 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_0
# 26 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_1
# 27 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_2
# 28 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_3
# 29 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_4
# 30 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_5
# 31 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_6
# 32 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_7
# 33 "data/maps/OldaleTown_House1/scripts.pory"
	msgbox OldaleTown_House1_EventScript_Cooltrainer_Text_8
	goto OldaleTown_House1_EventScript_Cooltrainer_1


OldaleTown_House1_EventScript_Woman_Text_0:
# 7 "data/maps/OldaleTown_House1/scripts.pory"
	.string "Pokémon can improve their stats based\n"
	.string "on what they beat, by getting Effort\l"
	.string "Values.$"

OldaleTown_House1_EventScript_Woman_Text_1:
# 8 "data/maps/OldaleTown_House1/scripts.pory"
	.string "But did you know you can redistribute\n"
	.string "these values? It's super convenient!$"

OldaleTown_House1_EventScript_Woman_Text_2:
# 9 "data/maps/OldaleTown_House1/scripts.pory"
	.string "Open a party Pokémon's Summary. On the\n"
	.string "stats page, press A until you see its\l"
	.string "EVs, then press START.$"

OldaleTown_House1_EventScript_Woman_Text_3:
# 10 "data/maps/OldaleTown_House1/scripts.pory"
	.string "Take a few EVs out of one stat and put\n"
	.string "them into another. Once you've spent\l"
	.string "them all, press A to save!$"

OldaleTown_House1_EventScript_Woman_Text_4:
# 12 "data/maps/OldaleTown_House1/scripts.pory"
	.string "No matter how much a Pokémon battles,\n"
	.string "its stats only increase by levelling up.$"

OldaleTown_House1_EventScript_Woman_Text_5:
# 13 "data/maps/OldaleTown_House1/scripts.pory"
	.string "Some Pokémon are born with more\n"
	.string "effective traits for battles than\l"
	.string "others in the same species, which hurts.$"

OldaleTown_House1_EventScript_Woman_Text_6:
# 14 "data/maps/OldaleTown_House1/scripts.pory"
	.string "Fortunately, Nature Mints and Hyper\n"
	.string "Training can get around this problem!$"

OldaleTown_House1_EventScript_Woman_Text_7:
# 15 "data/maps/OldaleTown_House1/scripts.pory"
	.string "Devon Corp has a hyper trainer who\n"
	.string "takes bottle caps.$"

OldaleTown_House1_EventScript_Cooltrainer_Text_0:
# 25 "data/maps/OldaleTown_House1/scripts.pory"
	.string "Oh, you're taking part in the Tiered\n"
	.string "challenge too!$"

OldaleTown_House1_EventScript_Cooltrainer_Text_1:
# 26 "data/maps/OldaleTown_House1/scripts.pory"
	.string "The challenge was setup by the\n"
	.string "Underdog Meister, someone I really\l"
	.string "admire.$"

OldaleTown_House1_EventScript_Cooltrainer_Text_2:
# 27 "data/maps/OldaleTown_House1/scripts.pory"
	.string "He honed his skills with any Pokémon\n"
	.string "strong or weak, and eventually became\l"
	.string "the Pokémon League chairman.$"

OldaleTown_House1_EventScript_Cooltrainer_Text_3:
# 28 "data/maps/OldaleTown_House1/scripts.pory"
	.string "The Tier Points numbers you see on a\n"
	.string "Pokémon's summary screen,$"

OldaleTown_House1_EventScript_Cooltrainer_Text_4:
# 29 "data/maps/OldaleTown_House1/scripts.pory"
	.string "They came from his direct research to\n"
	.string "give equity to Pokémon of all kinds!$"

OldaleTown_House1_EventScript_Cooltrainer_Text_5:
# 30 "data/maps/OldaleTown_House1/scripts.pory"
	.string "The 20-point Tier Point limit for a team\n"
	.string "is fascinating.$"

OldaleTown_House1_EventScript_Cooltrainer_Text_6:
# 31 "data/maps/OldaleTown_House1/scripts.pory"
	.string "If you want to use a 6-point Pokémon,\n"
	.string "the highest tier, and still want to run a\l"
	.string "full team,$"

OldaleTown_House1_EventScript_Cooltrainer_Text_7:
# 32 "data/maps/OldaleTown_House1/scripts.pory"
	.string "You'll need a Pokémon below the average\n"
	.string "of 3 points.$"

OldaleTown_House1_EventScript_Cooltrainer_Text_8:
# 33 "data/maps/OldaleTown_House1/scripts.pory"
	.string "It's made me look for many synergies\n"
	.string "between stronger and weaker Pokémon!$"

OldaleTown_House1_EventScript_Cooltrainer_Text_9:
# 35 "data/maps/OldaleTown_House1/scripts.pory"
	.string "I really look up to the Underdog\n"
	.string "Meister.$"

OldaleTown_House1_EventScript_Cooltrainer_Text_10:
# 39 "data/maps/OldaleTown_House1/scripts.pory"
	.string "The Underground Meister also made\n"
	.string "recommended challenge to limit total\l"
	.string "Tier Points on a team, which I'm\l"
	.string "participating in.$"

OldaleTown_House1_EventScript_Cooltrainer_Text_11:
# 40 "data/maps/OldaleTown_House1/scripts.pory"
	.string "It's been a blast to mind synergies\n"
	.string "between stronger and weaker Pokémon!$"
