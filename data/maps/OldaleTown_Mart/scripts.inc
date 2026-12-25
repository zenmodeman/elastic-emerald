OldaleTown_Mart_MapScripts::
	.byte 0


OldaleTown_Mart_EventScript_Woman::
# 4 "data/maps/OldaleTown_Mart/scripts.pory"
	lock
# 5 "data/maps/OldaleTown_Mart/scripts.pory"
	faceplayer
# 6 "data/maps/OldaleTown_Mart/scripts.pory"
	msgbox OldaleTown_Mart_EventScript_Woman_Text_0
# 7 "data/maps/OldaleTown_Mart/scripts.pory"
	msgbox OldaleTown_Mart_EventScript_Woman_Text_1
# 8 "data/maps/OldaleTown_Mart/scripts.pory"
	msgbox OldaleTown_Mart_EventScript_Woman_Text_2
# 9 "data/maps/OldaleTown_Mart/scripts.pory"
	release
	end


OldaleTown_Mart_EventScript_Boy::
# 14 "data/maps/OldaleTown_Mart/scripts.pory"
	lock
# 15 "data/maps/OldaleTown_Mart/scripts.pory"
	faceplayer
# 16 "data/maps/OldaleTown_Mart/scripts.pory"
	msgbox OldaleTown_Mart_EventScript_Boy_Text_0
# 17 "data/maps/OldaleTown_Mart/scripts.pory"
	compare VAR_MONOTYPE, TYPE_GHOST
	goto_if_eq OldaleTown_Mart_EventScript_Boy_2
# 17 "data/maps/OldaleTown_Mart/scripts.pory"
	compare VAR_MONOTYPE, TYPE_DRAGON - 1
	goto_if_eq OldaleTown_Mart_EventScript_Boy_2
# 19 "data/maps/OldaleTown_Mart/scripts.pory"
	compare VAR_MONOTYPE, TYPE_NONE
	goto_if_ne OldaleTown_Mart_EventScript_Boy_3
OldaleTown_Mart_EventScript_Boy_1:
# 22 "data/maps/OldaleTown_Mart/scripts.pory"
	msgbox OldaleTown_Mart_EventScript_Boy_Text_3
# 23 "data/maps/OldaleTown_Mart/scripts.pory"
	release
	end

OldaleTown_Mart_EventScript_Boy_2:
# 18 "data/maps/OldaleTown_Mart/scripts.pory"
	msgbox OldaleTown_Mart_EventScript_Boy_Text_1
	goto OldaleTown_Mart_EventScript_Boy_1

OldaleTown_Mart_EventScript_Boy_3:
# 20 "data/maps/OldaleTown_Mart/scripts.pory"
	msgbox OldaleTown_Mart_EventScript_Boy_Text_2
	goto OldaleTown_Mart_EventScript_Boy_1


OldaleTown_Mart_EventScript_Clerk::
# 28 "data/maps/OldaleTown_Mart/scripts.pory"
	lock
# 29 "data/maps/OldaleTown_Mart/scripts.pory"
	faceplayer
# 30 "data/maps/OldaleTown_Mart/scripts.pory"
	message OldaleTown_Mart_EventScript_Clerk_Text_0
# 31 "data/maps/OldaleTown_Mart/scripts.pory"
	waitmessage
# 32 "data/maps/OldaleTown_Mart/scripts.pory"
	goto_if_set FLAG_RESOURCE_MODE, OldaleTown_Mart_EventScript_Clerk_15
OldaleTown_Mart_EventScript_Clerk_13:
# 34 "data/maps/OldaleTown_Mart/scripts.pory"
	goto_if_set FLAG_RESOURCE_MODE, OldaleTown_Mart_EventScript_Clerk_12
OldaleTown_Mart_EventScript_Clerk_10:
# 36 "data/maps/OldaleTown_Mart/scripts.pory"
	goto_if_unset FLAG_RESOURCE_MODE, OldaleTown_Mart_EventScript_Clerk_9
OldaleTown_Mart_EventScript_Clerk_7:
# 38 "data/maps/OldaleTown_Mart/scripts.pory"
	goto_if_unset FLAG_RESOURCE_MODE, OldaleTown_Mart_EventScript_Clerk_6
OldaleTown_Mart_EventScript_Clerk_1:
# 41 "data/maps/OldaleTown_Mart/scripts.pory"
	msgbox OldaleTown_Mart_EventScript_Clerk_Text_1
# 42 "data/maps/OldaleTown_Mart/scripts.pory"
	release
	end

OldaleTown_Mart_EventScript_Clerk_2:
# 33 "data/maps/OldaleTown_Mart/scripts.pory"
	pokemart Oldale_StockedMartItemsResourceEVs
	goto OldaleTown_Mart_EventScript_Clerk_1

OldaleTown_Mart_EventScript_Clerk_3:
# 35 "data/maps/OldaleTown_Mart/scripts.pory"
	pokemart Oldale_StockedMartItemsResourceEVless
	goto OldaleTown_Mart_EventScript_Clerk_1

OldaleTown_Mart_EventScript_Clerk_4:
# 37 "data/maps/OldaleTown_Mart/scripts.pory"
	pokemart Oldale_StockedMartItemsResourcefulEVs
	goto OldaleTown_Mart_EventScript_Clerk_1

OldaleTown_Mart_EventScript_Clerk_5:
# 39 "data/maps/OldaleTown_Mart/scripts.pory"
	pokemart Oldale_StockedMartItemsResourcefulEVless
	goto OldaleTown_Mart_EventScript_Clerk_1

OldaleTown_Mart_EventScript_Clerk_6:
# 38 "data/maps/OldaleTown_Mart/scripts.pory"
	goto_if_unset FLAG_EV_MODE, OldaleTown_Mart_EventScript_Clerk_5
	goto OldaleTown_Mart_EventScript_Clerk_1

OldaleTown_Mart_EventScript_Clerk_9:
# 36 "data/maps/OldaleTown_Mart/scripts.pory"
	goto_if_set FLAG_EV_MODE, OldaleTown_Mart_EventScript_Clerk_4
	goto OldaleTown_Mart_EventScript_Clerk_7

OldaleTown_Mart_EventScript_Clerk_12:
# 34 "data/maps/OldaleTown_Mart/scripts.pory"
	goto_if_unset FLAG_EV_MODE, OldaleTown_Mart_EventScript_Clerk_3
	goto OldaleTown_Mart_EventScript_Clerk_10

OldaleTown_Mart_EventScript_Clerk_15:
# 32 "data/maps/OldaleTown_Mart/scripts.pory"
	goto_if_set FLAG_EV_MODE, OldaleTown_Mart_EventScript_Clerk_2
	goto OldaleTown_Mart_EventScript_Clerk_13


	.align 2
# 46 "data/maps/OldaleTown_Mart/scripts.pory"
Oldale_StockedMartItemsResourceEVless:
# 47 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 48 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POTION
# 49 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 50 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 51 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 52 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 53 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POMEG_BERRY
# 54 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_REPEL
	.2byte ITEM_NONE

	.align 2
# 57 "data/maps/OldaleTown_Mart/scripts.pory"
Oldale_StockedMartItemsResourceEVs:
# 58 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 59 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POTION
# 60 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 61 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 62 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 63 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 64 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POMEG_BERRY
# 65 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 66 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_HEALTH_FEATHER
# 67 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_CLEVER_FEATHER
# 68 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_GREPA_BERRY
	.2byte ITEM_NONE

	.align 2
# 71 "data/maps/OldaleTown_Mart/scripts.pory"
Oldale_StockedMartItemsResourcefulEVless:
# 72 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 73 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POTION
# 74 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 75 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 76 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 77 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 78 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POMEG_BERRY
# 79 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 80 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_SERIOUS_MINT
	.2byte ITEM_NONE

	.align 2
# 83 "data/maps/OldaleTown_Mart/scripts.pory"
Oldale_StockedMartItemsResourcefulEVs:
# 84 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 85 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POTION
# 86 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 87 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 88 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 89 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 90 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_POMEG_BERRY
# 91 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 92 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_SERIOUS_MINT
# 93 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_HEALTH_FEATHER
# 94 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_CLEVER_FEATHER
# 95 "data/maps/OldaleTown_Mart/scripts.pory"
	.2byte ITEM_GREPA_BERRY
	.2byte ITEM_NONE

OldaleTown_Mart_EventScript_Woman_Text_0:
# 6 "data/maps/OldaleTown_Mart/scripts.pory"
	.string "My daughter really wants to catch a\n"
	.string "Hoppip or Rowlet from one of the trees\l"
	.string "here in Oldale.$"

OldaleTown_Mart_EventScript_Woman_Text_1:
# 7 "data/maps/OldaleTown_Mart/scripts.pory"
	.string "But the last time she went, she forgot\n"
	.string "she had no Poké Balls, how silly.$"

OldaleTown_Mart_EventScript_Woman_Text_2:
# 8 "data/maps/OldaleTown_Mart/scripts.pory"
	.string "I'm also getting some Potions in case\n"
	.string "they get hard to catch for her.$"

OldaleTown_Mart_EventScript_Boy_Text_0:
# 16 "data/maps/OldaleTown_Mart/scripts.pory"
	.string "Wild Pokémon below level 13 are easier\n"
	.string "to catch! The lower their level, the\l"
	.string "better your chances.$"

OldaleTown_Mart_EventScript_Boy_Text_1:
# 18 "data/maps/OldaleTown_Mart/scripts.pory"
	.string "You specialize in one type? Even a\n"
	.string "tricky Pokémon like Dreepy is easier for\l"
	.string "specialists to catch!$"

OldaleTown_Mart_EventScript_Boy_Text_2:
# 20 "data/maps/OldaleTown_Mart/scripts.pory"
	.string "Trainers who specialize in one type\n"
	.string "even have an easier time catching some\l"
	.string "of the toughest Pokémon!$"

OldaleTown_Mart_EventScript_Boy_Text_3:
# 22 "data/maps/OldaleTown_Mart/scripts.pory"
	.string "I'm stocking up for Route 101. I saw a\n"
	.string "Scorbunny in the grass there! They\l"
	.string "used to only be in Galar!$"

OldaleTown_Mart_EventScript_Clerk_Text_0:
# 30 "data/maps/OldaleTown_Mart/scripts.pory"
	.string "How May I serve you?$"

OldaleTown_Mart_EventScript_Clerk_Text_1:
# 41 "data/maps/OldaleTown_Mart/scripts.pory"
	.string "Please Come Again$"
