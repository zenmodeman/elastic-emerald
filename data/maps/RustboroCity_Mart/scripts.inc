# 1 "data/maps/RustboroCity_Mart/scripts.pory"

# 2 "data/maps/RustboroCity_Mart/scripts.pory"

# 3 "data/maps/RustboroCity_Mart/scripts.pory"
RustboroCity_Mart_MapScripts::
# 4 "data/maps/RustboroCity_Mart/scripts.pory"
	.byte 0
# 5 "data/maps/RustboroCity_Mart/scripts.pory"

# 6 "data/maps/RustboroCity_Mart/scripts.pory"

# 7 "data/maps/RustboroCity_Mart/scripts.pory"

# 8 "data/maps/RustboroCity_Mart/scripts.pory"
RustboroCity_Mart_EventScript_PokemartBasic::
# 9 "data/maps/RustboroCity_Mart/scripts.pory"
	pokemart RustboroCity_Mart_Pokemart_Basic
# 10 "data/maps/RustboroCity_Mart/scripts.pory"
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
# 11 "data/maps/RustboroCity_Mart/scripts.pory"
	release
# 12 "data/maps/RustboroCity_Mart/scripts.pory"
	end
# 13 "data/maps/RustboroCity_Mart/scripts.pory"

# 14 "data/maps/RustboroCity_Mart/scripts.pory"
	.align 2
# 15 "data/maps/RustboroCity_Mart/scripts.pory"
RustboroCity_Mart_Pokemart_Basic:
# 16 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 17 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 18 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_SUPER_POTION
# 19 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 20 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 21 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 22 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_X_SPEED
# 23 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_X_ATTACK
# 24 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_X_DEFENSE
# 25 "data/maps/RustboroCity_Mart/scripts.pory"
	pokemartlistend
# 26 "data/maps/RustboroCity_Mart/scripts.pory"

# 27 "data/maps/RustboroCity_Mart/scripts.pory"
RustboroCity_Mart_EventScript_PokemartExpanded::
# 28 "data/maps/RustboroCity_Mart/scripts.pory"
	pokemart RustboroCity_Mart_Pokemart_Expanded
# 29 "data/maps/RustboroCity_Mart/scripts.pory"
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
# 30 "data/maps/RustboroCity_Mart/scripts.pory"
	release
# 31 "data/maps/RustboroCity_Mart/scripts.pory"
	end
# 32 "data/maps/RustboroCity_Mart/scripts.pory"

# 33 "data/maps/RustboroCity_Mart/scripts.pory"
	.align 2
# 34 "data/maps/RustboroCity_Mart/scripts.pory"
RustboroCity_Mart_Pokemart_Expanded:
# 35 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 36 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_TIMER_BALL
# 37 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_REPEAT_BALL
# 38 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 39 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_SUPER_POTION
# 40 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 41 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 42 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 43 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_X_SPEED
# 44 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_X_ATTACK
# 45 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_X_DEFENSE
# 46 "data/maps/RustboroCity_Mart/scripts.pory"
	pokemartlistend
# 47 "data/maps/RustboroCity_Mart/scripts.pory"

# 48 "data/maps/RustboroCity_Mart/scripts.pory"
RustboroCity_Mart_EventScript_PokefanF::
# 49 "data/maps/RustboroCity_Mart/scripts.pory"
	msgbox RustboroCity_Mart_Text_BuyingHealsInCaseOfShroomish, MSGBOX_NPC
# 50 "data/maps/RustboroCity_Mart/scripts.pory"
	end
# 51 "data/maps/RustboroCity_Mart/scripts.pory"

# 52 "data/maps/RustboroCity_Mart/scripts.pory"
RustboroCity_Mart_EventScript_Boy::
# 53 "data/maps/RustboroCity_Mart/scripts.pory"
	msgbox RustboroCity_Mart_Text_ShouldBuySuperPotionsInstead, MSGBOX_NPC
# 54 "data/maps/RustboroCity_Mart/scripts.pory"
	end
# 55 "data/maps/RustboroCity_Mart/scripts.pory"

# 56 "data/maps/RustboroCity_Mart/scripts.pory"
RustboroCity_Mart_EventScript_BugCatcher::
# 57 "data/maps/RustboroCity_Mart/scripts.pory"
	msgbox RustboroCity_Mart_Text_GettingEscapeRopeJustInCase, MSGBOX_NPC
# 58 "data/maps/RustboroCity_Mart/scripts.pory"
	end
# 59 "data/maps/RustboroCity_Mart/scripts.pory"

# 60 "data/maps/RustboroCity_Mart/scripts.pory"
RustboroCity_Mart_Text_BuyingHealsInCaseOfShroomish:
# 61 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "I'm buying some PARLYZ HEALS and\n"
# 62 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "ANTIDOTES.\p"
# 63 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "Just in case I run into SHROOMISH\n"
# 64 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "in PETALBURG WOODS.$"
# 65 "data/maps/RustboroCity_Mart/scripts.pory"

# 66 "data/maps/RustboroCity_Mart/scripts.pory"
RustboroCity_Mart_Text_ShouldBuySuperPotionsInstead:
# 67 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "My POKéMON evolved.\n"
# 68 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "It has a lot of HP now.\p"
# 69 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "I should buy SUPER POTIONS for it\n"
# 70 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "instead of ordinary POTIONS.$"
# 71 "data/maps/RustboroCity_Mart/scripts.pory"

# 72 "data/maps/RustboroCity_Mart/scripts.pory"
RustboroCity_Mart_Text_GettingEscapeRopeJustInCase:
# 73 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "I keep an ESCAPE ROPE handy in\n"
# 74 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "case I get lost in a cave.\p"
# 75 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "I just need to use it to get back to\n"
# 76 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "the entrance.$"

RustboroCity_Mart_EventScript_Clerk::
# 81 "data/maps/RustboroCity_Mart/scripts.pory"
	lock
# 82 "data/maps/RustboroCity_Mart/scripts.pory"
	faceplayer
# 83 "data/maps/RustboroCity_Mart/scripts.pory"
	message gText_HowMayIServeYou
# 84 "data/maps/RustboroCity_Mart/scripts.pory"
	waitmessage
# 86 "data/maps/RustboroCity_Mart/scripts.pory"
	goto_if_set FLAG_RESOURCE_MODE, RustboroCity_Mart_EventScript_Clerk_15
RustboroCity_Mart_EventScript_Clerk_13:
# 88 "data/maps/RustboroCity_Mart/scripts.pory"
	goto_if_set FLAG_RESOURCE_MODE, RustboroCity_Mart_EventScript_Clerk_12
RustboroCity_Mart_EventScript_Clerk_10:
# 90 "data/maps/RustboroCity_Mart/scripts.pory"
	goto_if_unset FLAG_RESOURCE_MODE, RustboroCity_Mart_EventScript_Clerk_9
RustboroCity_Mart_EventScript_Clerk_7:
# 92 "data/maps/RustboroCity_Mart/scripts.pory"
	goto_if_unset FLAG_RESOURCE_MODE, RustboroCity_Mart_EventScript_Clerk_6
RustboroCity_Mart_EventScript_Clerk_1:
# 98 "data/maps/RustboroCity_Mart/scripts.pory"
	msgbox RustboroCity_Mart_EventScript_Clerk_Text_0
# 99 "data/maps/RustboroCity_Mart/scripts.pory"
	release
	end

RustboroCity_Mart_EventScript_Clerk_2:
# 87 "data/maps/RustboroCity_Mart/scripts.pory"
	pokemart Rustburo_MartItemsResourceEVs
	goto RustboroCity_Mart_EventScript_Clerk_1

RustboroCity_Mart_EventScript_Clerk_3:
# 89 "data/maps/RustboroCity_Mart/scripts.pory"
	pokemart Rustburo_MartItemsResourceEVless
	goto RustboroCity_Mart_EventScript_Clerk_1

RustboroCity_Mart_EventScript_Clerk_4:
# 91 "data/maps/RustboroCity_Mart/scripts.pory"
	pokemart Rustburo_MartItemsResourcefulEVless
	goto RustboroCity_Mart_EventScript_Clerk_1

RustboroCity_Mart_EventScript_Clerk_5:
# 93 "data/maps/RustboroCity_Mart/scripts.pory"
	pokemart Rustburo_MartItemsResourcefulEVless
	goto RustboroCity_Mart_EventScript_Clerk_1

RustboroCity_Mart_EventScript_Clerk_6:
# 92 "data/maps/RustboroCity_Mart/scripts.pory"
	goto_if_unset FLAG_EV_MODE, RustboroCity_Mart_EventScript_Clerk_5
	goto RustboroCity_Mart_EventScript_Clerk_1

RustboroCity_Mart_EventScript_Clerk_9:
# 90 "data/maps/RustboroCity_Mart/scripts.pory"
	goto_if_set FLAG_EV_MODE, RustboroCity_Mart_EventScript_Clerk_4
	goto RustboroCity_Mart_EventScript_Clerk_7

RustboroCity_Mart_EventScript_Clerk_12:
# 88 "data/maps/RustboroCity_Mart/scripts.pory"
	goto_if_unset FLAG_EV_MODE, RustboroCity_Mart_EventScript_Clerk_3
	goto RustboroCity_Mart_EventScript_Clerk_10

RustboroCity_Mart_EventScript_Clerk_15:
# 86 "data/maps/RustboroCity_Mart/scripts.pory"
	goto_if_set FLAG_EV_MODE, RustboroCity_Mart_EventScript_Clerk_2
	goto RustboroCity_Mart_EventScript_Clerk_13


	.align 2
# 103 "data/maps/RustboroCity_Mart/scripts.pory"
Rustburo_MartItemsResourceEVless:
# 104 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 105 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_GREAT_BALL
# 106 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 107 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_SUPER_POTION
# 108 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 109 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 110 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 111 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 112 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_S
# 113 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_HONDEW_BERRY
# 114 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_X_ACCURACY
# 115 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
	.2byte ITEM_NONE

	.align 2
# 118 "data/maps/RustboroCity_Mart/scripts.pory"
Rustburo_MartItemsResourceEVs:
# 119 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 120 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_GREAT_BALL
# 121 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 122 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_SUPER_POTION
# 123 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 124 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 125 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 126 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 127 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_S
# 128 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_HONDEW_BERRY
# 129 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_X_ACCURACY
# 130 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 131 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_MUSCLE_FEATHER
# 132 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_GENIUS_FEATHER
# 133 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_KELPSY_BERRY
	.2byte ITEM_NONE

	.align 2
# 136 "data/maps/RustboroCity_Mart/scripts.pory"
Rustburo_MartItemsResourcefulEVless:
# 137 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 138 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_GREAT_BALL
# 139 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 140 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_SUPER_POTION
# 141 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 142 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 143 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 144 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 145 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_S
# 146 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_HONDEW_BERRY
# 147 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_X_ACCURACY
# 148 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 149 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_GENTLE_MINT
	.2byte ITEM_NONE

	.align 2
# 152 "data/maps/RustboroCity_Mart/scripts.pory"
Rustburo_MartItemsResourcefulEVs:
# 153 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 154 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_GREAT_BALL
# 155 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 156 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_SUPER_POTION
# 157 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 158 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 159 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 160 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 161 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_S
# 162 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_HONDEW_BERRY
# 163 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_X_ACCURACY
# 164 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 165 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_GENTLE_MINT
# 166 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_MUSCLE_FEATHER
# 167 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_GENIUS_FEATHER
# 168 "data/maps/RustboroCity_Mart/scripts.pory"
	.2byte ITEM_KELPSY_BERRY
	.2byte ITEM_NONE

RustboroCity_Mart_EventScript_Clerk_Text_0:
# 98 "data/maps/RustboroCity_Mart/scripts.pory"
	.string "Please Come Again$"
