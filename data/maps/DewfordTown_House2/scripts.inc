# 1 "data/maps/DewfordTown_House2/scripts.pory"

# 2 "data/maps/DewfordTown_House2/scripts.pory"
DewfordTown_House2_MapScripts::
# 3 "data/maps/DewfordTown_House2/scripts.pory"
	.byte 0
# 4 "data/maps/DewfordTown_House2/scripts.pory"

# 5 "data/maps/DewfordTown_House2/scripts.pory"
DewfordTown_House2_EventScript_Man::
# 6 "data/maps/DewfordTown_House2/scripts.pory"
	lock
# 7 "data/maps/DewfordTown_House2/scripts.pory"
	faceplayer
# 8 "data/maps/DewfordTown_House2/scripts.pory"
	goto_if_set FLAG_RECEIVED_SILK_SCARF, DewfordTown_House2_EventScript_ExplainSilkScarf
# 9 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_House2_Text_WantYouToHaveSilkScarf, MSGBOX_DEFAULT
# 10 "data/maps/DewfordTown_House2/scripts.pory"
	giveitem ITEM_SILK_SCARF
# 11 "data/maps/DewfordTown_House2/scripts.pory"
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_House2_EventScript_NoRoomForScarf
# 12 "data/maps/DewfordTown_House2/scripts.pory"
	setflag FLAG_RECEIVED_SILK_SCARF
# 13 "data/maps/DewfordTown_House2/scripts.pory"
	release
# 14 "data/maps/DewfordTown_House2/scripts.pory"
	end
# 15 "data/maps/DewfordTown_House2/scripts.pory"

# 16 "data/maps/DewfordTown_House2/scripts.pory"
DewfordTown_House2_EventScript_NoRoomForScarf::
# 17 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_House2_Text_NoRoom, MSGBOX_DEFAULT
# 18 "data/maps/DewfordTown_House2/scripts.pory"
	release
# 19 "data/maps/DewfordTown_House2/scripts.pory"
	end
# 20 "data/maps/DewfordTown_House2/scripts.pory"

# 21 "data/maps/DewfordTown_House2/scripts.pory"
DewfordTown_House2_EventScript_ExplainSilkScarf::
# 22 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_House2_Text_ExplainSilkScarf, MSGBOX_DEFAULT
# 23 "data/maps/DewfordTown_House2/scripts.pory"
	release
# 24 "data/maps/DewfordTown_House2/scripts.pory"
	end
# 25 "data/maps/DewfordTown_House2/scripts.pory"

# 26 "data/maps/DewfordTown_House2/scripts.pory"
DewfordTown_House2_EventScript_Boy::
# 27 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_House2_Text_BrawlySoCool, MSGBOX_NPC
# 28 "data/maps/DewfordTown_House2/scripts.pory"
	end
# 29 "data/maps/DewfordTown_House2/scripts.pory"

# 30 "data/maps/DewfordTown_House2/scripts.pory"
DewfordTown_House2_Text_WantYouToHaveSilkScarf:
# 31 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Gorge your eyes on this!\p"
# 32 "data/maps/DewfordTown_House2/scripts.pory"
	.string "It's a SILK SCARF. It's right at the\n"
# 33 "data/maps/DewfordTown_House2/scripts.pory"
	.string "cutting edge of fashion, yeah!\p"
# 34 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Oh, I can see your eyes twinkling!\n"
# 35 "data/maps/DewfordTown_House2/scripts.pory"
	.string "You appreciate my dazzling style!\p"
# 36 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Oh, you're a delight!\n"
# 37 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Here you go. I want you to have it!$"
# 38 "data/maps/DewfordTown_House2/scripts.pory"

# 39 "data/maps/DewfordTown_House2/scripts.pory"
DewfordTown_House2_Text_NoRoom:
# 40 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Oh, you don't have room?\p"
# 41 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Now, listen tight, this SCARF is a must-\n"
# 42 "data/maps/DewfordTown_House2/scripts.pory"
	.string "have! Why, I would sell all my items\l"
# 43 "data/maps/DewfordTown_House2/scripts.pory"
	.string "in order to get it!$"
# 44 "data/maps/DewfordTown_House2/scripts.pory"

# 45 "data/maps/DewfordTown_House2/scripts.pory"
DewfordTown_House2_Text_ExplainSilkScarf:
# 46 "data/maps/DewfordTown_House2/scripts.pory"
	.string "The SILK SCARF raises the power of\n"
# 47 "data/maps/DewfordTown_House2/scripts.pory"
	.string "NORMAL-type moves.\p"
# 48 "data/maps/DewfordTown_House2/scripts.pory"
	.string "It's a marvelous SCARF that will go\n"
# 49 "data/maps/DewfordTown_House2/scripts.pory"
	.string "with almost all POKéMON!$"
# 50 "data/maps/DewfordTown_House2/scripts.pory"

# 51 "data/maps/DewfordTown_House2/scripts.pory"
DewfordTown_House2_Text_BrawlySoCool:
# 52 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Wow, you bothered to cross the sea\n"
# 53 "data/maps/DewfordTown_House2/scripts.pory"
	.string "to visit DEWFORD?\p"
# 54 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Did you maybe come here because you\n"
# 55 "data/maps/DewfordTown_House2/scripts.pory"
	.string "heard about BRAWLY?\p"
# 56 "data/maps/DewfordTown_House2/scripts.pory"
	.string "He's so cool…\n"
# 57 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Everyone idolizes him.$"

DewfordTown_OldManGifter::
# 68 "data/maps/DewfordTown_House2/scripts.pory"
	lock
# 69 "data/maps/DewfordTown_House2/scripts.pory"
	faceplayer
# 70 "data/maps/DewfordTown_House2/scripts.pory"
	goto_if_set FLAG_DEWFORD_GIFT_MAN, DewfordTown_OldManGifter_2
# 76 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_1
# 77 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_2
# 79 "data/maps/DewfordTown_House2/scripts.pory"
	compare VAR_MONOTYPE, TYPE_NONE
	goto_if_eq DewfordTown_OldManGifter_5
# 82 "data/maps/DewfordTown_House2/scripts.pory"
	compare VAR_MONOTYPE, TYPE_FLYING
	goto_if_eq DewfordTown_OldManGifter_6
# 82 "data/maps/DewfordTown_House2/scripts.pory"
	compare VAR_MONOTYPE, TYPE_ICE - 1
	goto_if_eq DewfordTown_OldManGifter_6
# 84 "data/maps/DewfordTown_House2/scripts.pory"
	compare VAR_MONOTYPE, TYPE_GRASS - 1
	goto_if_eq DewfordTown_OldManGifter_7
# 86 "data/maps/DewfordTown_House2/scripts.pory"
	compare VAR_MONOTYPE, TYPE_ELECTRIC - 1
	goto_if_eq DewfordTown_OldManGifter_8
# 88 "data/maps/DewfordTown_House2/scripts.pory"
	compare VAR_MONOTYPE, TYPE_NORMAL
	goto_if_eq DewfordTown_OldManGifter_9
# 91 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_3
# 92 "data/maps/DewfordTown_House2/scripts.pory"
	giveitem ITEM_CHERISH_BALL
# 93 "data/maps/DewfordTown_House2/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq DewfordTown_OldManGifter_22
# 96 "data/maps/DewfordTown_House2/scripts.pory"
	setflag FLAG_DEWFORD_GIFT_MAN
# 97 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_4
DewfordTown_OldManGifter_21:
# 99 "data/maps/DewfordTown_House2/scripts.pory"
	release
	end

DewfordTown_OldManGifter_2:
# 71 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_0
# 72 "data/maps/DewfordTown_House2/scripts.pory"
	release
	end

DewfordTown_OldManGifter_4:
# 103 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_5
# 104 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_6, MSGBOX_YESNO
# 105 "data/maps/DewfordTown_House2/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_ne DewfordTown_OldManGifter_19
# 111 "data/maps/DewfordTown_House2/scripts.pory"
	switch VAR_0x8004
# 112 "data/maps/DewfordTown_House2/scripts.pory"
	case 0, DewfordTown_OldManGifter_27
# 116 "data/maps/DewfordTown_House2/scripts.pory"
	case 1, DewfordTown_OldManGifter_28
# 120 "data/maps/DewfordTown_House2/scripts.pory"
	case 2, DewfordTown_OldManGifter_29
# 124 "data/maps/DewfordTown_House2/scripts.pory"
	case 3, DewfordTown_OldManGifter_30
DewfordTown_OldManGifter_25:
# 130 "data/maps/DewfordTown_House2/scripts.pory"
	compare VAR_RESULT, MON_GIVEN_TO_PC
	goto_if_eq DewfordTown_OldManGifter_32
# 133 "data/maps/DewfordTown_House2/scripts.pory"
	compare VAR_RESULT, MON_GIVEN_TO_PARTY
	goto_if_eq DewfordTown_OldManGifter_33
# 137 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_10
# 138 "data/maps/DewfordTown_House2/scripts.pory"
	release
	end

DewfordTown_OldManGifter_5:
# 80 "data/maps/DewfordTown_House2/scripts.pory"
	random 4
# 81 "data/maps/DewfordTown_House2/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
	goto DewfordTown_OldManGifter_4

DewfordTown_OldManGifter_6:
# 83 "data/maps/DewfordTown_House2/scripts.pory"
	setvar VAR_0x8004, 0
	goto DewfordTown_OldManGifter_4

DewfordTown_OldManGifter_7:
# 85 "data/maps/DewfordTown_House2/scripts.pory"
	setvar VAR_0x8004, 1
	goto DewfordTown_OldManGifter_4

DewfordTown_OldManGifter_8:
# 87 "data/maps/DewfordTown_House2/scripts.pory"
	setvar VAR_0x8004, 2
	goto DewfordTown_OldManGifter_4

DewfordTown_OldManGifter_9:
# 89 "data/maps/DewfordTown_House2/scripts.pory"
	setvar VAR_0x8004, 3
	goto DewfordTown_OldManGifter_4

DewfordTown_OldManGifter_19:
# 106 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_7
# 107 "data/maps/DewfordTown_House2/scripts.pory"
	release
	end

DewfordTown_OldManGifter_22:
# 94 "data/maps/DewfordTown_House2/scripts.pory"
	call Common_EventScript_ShowBagIsFull
	goto DewfordTown_OldManGifter_21

DewfordTown_OldManGifter_27:
# 113 "data/maps/DewfordTown_House2/scripts.pory"
	givemon SPECIES_DELIBIRD, 15, ITEM_CHERISH_BALL, ITEM_CHERISH_BALL, NATURE_HASTY, 0, 1, move1 = MOVE_PRESENT, move2 = MOVE_ICE_SHARD, move3 = MOVE_REVERSAL, move4 = MOVE_AIR_CUTTER
# 115 "data/maps/DewfordTown_House2/scripts.pory"
	bufferspeciesname STR_VAR_1, SPECIES_DELIBIRD
	goto DewfordTown_OldManGifter_25

DewfordTown_OldManGifter_28:
# 117 "data/maps/DewfordTown_House2/scripts.pory"
	givemon SPECIES_CHERUBI, 15, ITEM_NONE, ITEM_CHERISH_BALL, NATURE_RANDOM, 0, MON_GENDER_RANDOM, move1 = MOVE_LEAFAGE, move2 = MOVE_GROWTH, move3 = MOVE_HELPING_HAND, move4 = MOVE_HEAL_PULSE
# 119 "data/maps/DewfordTown_House2/scripts.pory"
	bufferspeciesname STR_VAR_1, SPECIES_CHERUBI
	goto DewfordTown_OldManGifter_25

DewfordTown_OldManGifter_29:
# 121 "data/maps/DewfordTown_House2/scripts.pory"
	givemon SPECIES_PACHIRISU, 15, ITEM_ORAN_BERRY, ITEM_CHERISH_BALL, NATURE_RANDOM, 1, MON_GENDER_RANDOM, move1 = MOVE_SPARK, move2 = MOVE_QUICK_ATTACK, move3 = MOVE_CHARM, move4 = MOVE_BESTOW
# 123 "data/maps/DewfordTown_House2/scripts.pory"
	bufferspeciesname STR_VAR_1, SPECIES_PACHIRISU
	goto DewfordTown_OldManGifter_25

DewfordTown_OldManGifter_30:
# 125 "data/maps/DewfordTown_House2/scripts.pory"
	givemon SPECIES_AUDINO, 15, ITEM_NONE, ITEM_CHERISH_BALL, NATURE_RANDOM, 0, MON_GENDER_RANDOM, move1 = MOVE_POUND, move2 = MOVE_BABY_DOLL_EYES, move3 = MOVE_HELPING_HAND, move4 = MOVE_HEAL_PULSE
# 127 "data/maps/DewfordTown_House2/scripts.pory"
	bufferspeciesname STR_VAR_1, SPECIES_AUDINO
	goto DewfordTown_OldManGifter_25

DewfordTown_OldManGifter_31:
# 142 "data/maps/DewfordTown_House2/scripts.pory"
	setflag FLAG_DEWFORD_GIFT_MAN
# 143 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_11
# 144 "data/maps/DewfordTown_House2/scripts.pory"
	release
	end

DewfordTown_OldManGifter_32:
# 131 "data/maps/DewfordTown_House2/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 132 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_8
	goto DewfordTown_OldManGifter_31

DewfordTown_OldManGifter_33:
# 134 "data/maps/DewfordTown_House2/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 135 "data/maps/DewfordTown_House2/scripts.pory"
	msgbox DewfordTown_OldManGifter_Text_9
	goto DewfordTown_OldManGifter_31


DewfordTown_OldManGifter_Text_0:
# 71 "data/maps/DewfordTown_House2/scripts.pory"
	.string "I've got a good feeling. You and your\n"
	.string "Pokemon will make folks around you\l"
	.string "smile!$"

DewfordTown_OldManGifter_Text_1:
# 76 "data/maps/DewfordTown_House2/scripts.pory"
	.string "I travelled the world when I was young,\n"
	.string "and received a lot of help.$"

DewfordTown_OldManGifter_Text_2:
# 77 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Looking back, it was the little gifts\n"
	.string "and moments that stayed with me.$"

DewfordTown_OldManGifter_Text_3:
# 91 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Here, have a token of the wonderful\n"
	.string "memories I made.$"

DewfordTown_OldManGifter_Text_4:
# 97 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Good luck on your journey!$"

DewfordTown_OldManGifter_Text_5:
# 103 "data/maps/DewfordTown_House2/scripts.pory"
	.string "I loved partnering with Pokemon that\n"
	.string "loved to spread cheer to others. But\l"
	.string "now that I can't travel as much, they've\l"
	.string "not had opportunities to interact with\l"
	.string "others.$"

DewfordTown_OldManGifter_Text_6:
# 104 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Would you take a POKéMON along with\n"
	.string "you?$"

DewfordTown_OldManGifter_Text_7:
# 106 "data/maps/DewfordTown_House2/scripts.pory"
	.string "That's all right. Come see me if you\n"
	.string "change your mind. It's never too late to\l"
	.string "spread cheer in the world!$"

DewfordTown_OldManGifter_Text_8:
# 132 "data/maps/DewfordTown_House2/scripts.pory"
	.string "{STR_VAR_1} was sent to the PC!$"

DewfordTown_OldManGifter_Text_9:
# 135 "data/maps/DewfordTown_House2/scripts.pory"
	.string "Received {STR_VAR_1}!$"

DewfordTown_OldManGifter_Text_10:
# 137 "data/maps/DewfordTown_House2/scripts.pory"
	.string "You haven't got room right now. Come\n"
	.string "back when you've made some space.$"

DewfordTown_OldManGifter_Text_11:
# 143 "data/maps/DewfordTown_House2/scripts.pory"
	.string "I hope you'll find someone to help along\n"
	.string "the way, too.$"
