# 1 "data/maps/PetalburgCity_Mart/scripts.pory"

# 2 "data/maps/PetalburgCity_Mart/scripts.pory"

# 3 "data/maps/PetalburgCity_Mart/scripts.pory"
PetalburgCity_Mart_MapScripts::
# 4 "data/maps/PetalburgCity_Mart/scripts.pory"
	.byte 0
# 5 "data/maps/PetalburgCity_Mart/scripts.pory"

# 6 "data/maps/PetalburgCity_Mart/scripts.pory"
	.align 2
# 7 "data/maps/PetalburgCity_Mart/scripts.pory"
PetalburgCity_Mart_Pokemart_Basic:
# 8 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 9 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 10 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 11 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 12 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 13 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 14 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_X_SPEED
# 15 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_X_ATTACK
# 16 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_X_DEFENSE
# 17 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ORANGE_MAIL
# 18 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_NONE
# 19 "data/maps/PetalburgCity_Mart/scripts.pory"
	release
# 20 "data/maps/PetalburgCity_Mart/scripts.pory"
	end
# 21 "data/maps/PetalburgCity_Mart/scripts.pory"

# 22 "data/maps/PetalburgCity_Mart/scripts.pory"
PetalburgCity_Mart_EventScript_ExpandedItems::
# 23 "data/maps/PetalburgCity_Mart/scripts.pory"
	pokemart PetalburgCity_Mart_Pokemart_Expanded
# 24 "data/maps/PetalburgCity_Mart/scripts.pory"
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
# 25 "data/maps/PetalburgCity_Mart/scripts.pory"
	release
# 26 "data/maps/PetalburgCity_Mart/scripts.pory"
	end
# 27 "data/maps/PetalburgCity_Mart/scripts.pory"

# 28 "data/maps/PetalburgCity_Mart/scripts.pory"
	.align 2
# 29 "data/maps/PetalburgCity_Mart/scripts.pory"
PetalburgCity_Mart_Pokemart_Expanded:
# 30 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 31 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_GREAT_BALL
# 32 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 33 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_SUPER_POTION
# 34 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 35 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 36 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 37 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 38 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_X_SPEED
# 39 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_X_ATTACK
# 40 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_X_DEFENSE
# 41 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ORANGE_MAIL
# 42 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_NONE
# 43 "data/maps/PetalburgCity_Mart/scripts.pory"
	release
# 44 "data/maps/PetalburgCity_Mart/scripts.pory"
	end
# 45 "data/maps/PetalburgCity_Mart/scripts.pory"

# 46 "data/maps/PetalburgCity_Mart/scripts.pory"
PetalburgCity_Mart_EventScript_Woman::
# 47 "data/maps/PetalburgCity_Mart/scripts.pory"
	msgbox PetalburgCity_Mart_Text_WeakWillGrowStronger, MSGBOX_NPC
# 48 "data/maps/PetalburgCity_Mart/scripts.pory"
	end
# 49 "data/maps/PetalburgCity_Mart/scripts.pory"

# 50 "data/maps/PetalburgCity_Mart/scripts.pory"
PetalburgCity_Mart_EventScript_Boy::
# 51 "data/maps/PetalburgCity_Mart/scripts.pory"
	msgbox PetalburgCity_Mart_Text_RepelIsUseful, MSGBOX_NPC
# 52 "data/maps/PetalburgCity_Mart/scripts.pory"
	end
# 53 "data/maps/PetalburgCity_Mart/scripts.pory"

# 54 "data/maps/PetalburgCity_Mart/scripts.pory"
PetalburgCity_Mart_EventScript_Man::
# 55 "data/maps/PetalburgCity_Mart/scripts.pory"
	msgbox PetalburgCity_Mart_Text_TakeSomeAntidotesWithYou, MSGBOX_NPC
# 56 "data/maps/PetalburgCity_Mart/scripts.pory"
	end
# 57 "data/maps/PetalburgCity_Mart/scripts.pory"

# 58 "data/maps/PetalburgCity_Mart/scripts.pory"
PetalburgCity_Mart_Text_WeakWillGrowStronger:
# 59 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "Even if a POKéMON is weak now,\n"
# 60 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "it will grow stronger.\p"
# 61 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "The most important thing is love!\n"
# 62 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "Love for your POKéMON!$"
# 63 "data/maps/PetalburgCity_Mart/scripts.pory"

# 64 "data/maps/PetalburgCity_Mart/scripts.pory"
PetalburgCity_Mart_Text_RepelIsUseful:
# 65 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "Do you use REPEL?\n"
# 66 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "It keeps POKéMON away, so it's\l"
# 67 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "useful when you're in a hurry.$"
# 68 "data/maps/PetalburgCity_Mart/scripts.pory"

# 69 "data/maps/PetalburgCity_Mart/scripts.pory"
PetalburgCity_Mart_Text_TakeSomeAntidotesWithYou:
# 70 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "Do you have any ANTIDOTES with\n"
# 71 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "you?\p"
# 72 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "If you walk around with a poisoned\n"
# 73 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "POKéMON, it will lose HP until it faints.\l"
# 74 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "Take some ANTIDOTES with you.$"

PetalburgCity_Mart_EventScript_Clerk::
# 80 "data/maps/PetalburgCity_Mart/scripts.pory"
	lock
# 81 "data/maps/PetalburgCity_Mart/scripts.pory"
	faceplayer
# 82 "data/maps/PetalburgCity_Mart/scripts.pory"
	message PetalburgCity_Mart_EventScript_Clerk_Text_0
# 83 "data/maps/PetalburgCity_Mart/scripts.pory"
	waitmessage
# 84 "data/maps/PetalburgCity_Mart/scripts.pory"
	goto_if_set FLAG_RESOURCE_MODE, PetalburgCity_Mart_EventScript_Clerk_15
PetalburgCity_Mart_EventScript_Clerk_13:
# 86 "data/maps/PetalburgCity_Mart/scripts.pory"
	goto_if_set FLAG_RESOURCE_MODE, PetalburgCity_Mart_EventScript_Clerk_12
PetalburgCity_Mart_EventScript_Clerk_10:
# 88 "data/maps/PetalburgCity_Mart/scripts.pory"
	goto_if_unset FLAG_RESOURCE_MODE, PetalburgCity_Mart_EventScript_Clerk_9
PetalburgCity_Mart_EventScript_Clerk_7:
# 90 "data/maps/PetalburgCity_Mart/scripts.pory"
	goto_if_unset FLAG_RESOURCE_MODE, PetalburgCity_Mart_EventScript_Clerk_6
PetalburgCity_Mart_EventScript_Clerk_1:
# 93 "data/maps/PetalburgCity_Mart/scripts.pory"
	msgbox PetalburgCity_Mart_EventScript_Clerk_Text_1
# 94 "data/maps/PetalburgCity_Mart/scripts.pory"
	release
	end

PetalburgCity_Mart_EventScript_Clerk_2:
# 85 "data/maps/PetalburgCity_Mart/scripts.pory"
	pokemart Petalburg_MartItemsResourceEVs
	goto PetalburgCity_Mart_EventScript_Clerk_1

PetalburgCity_Mart_EventScript_Clerk_3:
# 87 "data/maps/PetalburgCity_Mart/scripts.pory"
	pokemart Petalburg_MartItemsResourceEVless
	goto PetalburgCity_Mart_EventScript_Clerk_1

PetalburgCity_Mart_EventScript_Clerk_4:
# 89 "data/maps/PetalburgCity_Mart/scripts.pory"
	pokemart Petalburg_MartItemsResourcefulEVs
	goto PetalburgCity_Mart_EventScript_Clerk_1

PetalburgCity_Mart_EventScript_Clerk_5:
# 91 "data/maps/PetalburgCity_Mart/scripts.pory"
	pokemart Petalburg_MartItemsResourcefulEVless
	goto PetalburgCity_Mart_EventScript_Clerk_1

PetalburgCity_Mart_EventScript_Clerk_6:
# 90 "data/maps/PetalburgCity_Mart/scripts.pory"
	goto_if_unset FLAG_EV_MODE, PetalburgCity_Mart_EventScript_Clerk_5
	goto PetalburgCity_Mart_EventScript_Clerk_1

PetalburgCity_Mart_EventScript_Clerk_9:
# 88 "data/maps/PetalburgCity_Mart/scripts.pory"
	goto_if_set FLAG_EV_MODE, PetalburgCity_Mart_EventScript_Clerk_4
	goto PetalburgCity_Mart_EventScript_Clerk_7

PetalburgCity_Mart_EventScript_Clerk_12:
# 86 "data/maps/PetalburgCity_Mart/scripts.pory"
	goto_if_unset FLAG_EV_MODE, PetalburgCity_Mart_EventScript_Clerk_3
	goto PetalburgCity_Mart_EventScript_Clerk_10

PetalburgCity_Mart_EventScript_Clerk_15:
# 84 "data/maps/PetalburgCity_Mart/scripts.pory"
	goto_if_set FLAG_EV_MODE, PetalburgCity_Mart_EventScript_Clerk_2
	goto PetalburgCity_Mart_EventScript_Clerk_13


	.align 2
# 98 "data/maps/PetalburgCity_Mart/scripts.pory"
Petalburg_MartItemsResourceEVless:
# 99 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 100 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 101 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 102 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 103 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 104 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 105 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 106 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_X_DEFENSE
# 107 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ORANGE_MAIL
# 108 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_QUALOT_BERRY
	.2byte ITEM_NONE

	.align 2
# 111 "data/maps/PetalburgCity_Mart/scripts.pory"
Petalburg_MartItemsResourceEVs:
# 112 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 113 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 114 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 115 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 116 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 117 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 118 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 119 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_X_DEFENSE
# 120 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ORANGE_MAIL
# 121 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_RESIST_FEATHER
# 122 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_QUALOT_BERRY
# 123 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_SWIFT_FEATHER
# 124 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_TAMATO_BERRY
	.2byte ITEM_NONE

	.align 2
# 127 "data/maps/PetalburgCity_Mart/scripts.pory"
Petalburg_MartItemsResourcefulEVless:
# 128 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 129 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 130 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 131 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 132 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 133 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 134 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 135 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_X_DEFENSE
# 136 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ORANGE_MAIL
# 137 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_LAX_MINT
# 138 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_QUALOT_BERRY
	.2byte ITEM_NONE

	.align 2
# 141 "data/maps/PetalburgCity_Mart/scripts.pory"
Petalburg_MartItemsResourcefulEVs:
# 142 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POKE_BALL
# 143 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_POTION
# 144 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_EXP_CANDY_XS
# 145 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 146 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 147 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_AWAKENING
# 148 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_REPEL
# 149 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_X_DEFENSE
# 150 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_ORANGE_MAIL
# 151 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_LAX_MINT
# 152 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_RESIST_FEATHER
# 153 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_QUALOT_BERRY
# 154 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_SWIFT_FEATHER
# 155 "data/maps/PetalburgCity_Mart/scripts.pory"
	.2byte ITEM_TAMATO_BERRY
	.2byte ITEM_NONE

PetalburgCity_Mart_EventScript_Clerk_Text_0:
# 82 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "How May I serve you?$"

PetalburgCity_Mart_EventScript_Clerk_Text_1:
# 93 "data/maps/PetalburgCity_Mart/scripts.pory"
	.string "Please Come Again$"
