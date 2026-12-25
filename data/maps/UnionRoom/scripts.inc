UnionRoom_MapScripts::
# 2 "data/maps/UnionRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, UnionRoom_SetVisitors
	.byte 0


UnionRoom_Entrance::
# 6 "data/maps/UnionRoom/scripts.pory"
	lock
# 7 "data/maps/UnionRoom/scripts.pory"
	faceplayer
# 8 "data/maps/UnionRoom/scripts.pory"
	goto_if_unset FLAG_SYS_POKEDEX_GET, UnionRoom_Entrance_2
# 11 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Entrance_Text_1, MSGBOX_YESNO
# 12 "data/maps/UnionRoom/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq UnionRoom_Entrance_5
UnionRoom_Entrance_1:
# 19 "data/maps/UnionRoom/scripts.pory"
	release
	end

UnionRoom_Entrance_2:
# 9 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Entrance_Text_0
	goto UnionRoom_Entrance_1

UnionRoom_Entrance_5:
# 13 "data/maps/UnionRoom/scripts.pory"
	closemessage
# 14 "data/maps/UnionRoom/scripts.pory"
	special SetUnionRoomReturnWarp
# 15 "data/maps/UnionRoom/scripts.pory"
	warp MAP_UNION_ROOM, 7, 9
# 16 "data/maps/UnionRoom/scripts.pory"
	waitstate
	goto UnionRoom_Entrance_1


UnionRoom_Enthusiasts::
# 24 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Enthusiasts_Text_0, MSGBOX_NPC
	end


UnionRoom_DoubleBattles::
# 29 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_DoubleBattles_Text_0, MSGBOX_NPC
	end


UnionRoom_SetVisitors:
# 34 "data/maps/UnionRoom/scripts.pory"
	setflag FLAG_TEMP_2
# 35 "data/maps/UnionRoom/scripts.pory"
	setflag FLAG_TEMP_1
# 36 "data/maps/UnionRoom/scripts.pory"
	specialvar VAR_TEMP_0, GetUnionRoomOrigin
# 37 "data/maps/UnionRoom/scripts.pory"
	compare VAR_TEMP_0, MAP_OLDALE_TOWN_POKEMON_CENTER_2F
	goto_if_eq UnionRoom_SetVisitors_2
UnionRoom_SetVisitors_1:
	end

UnionRoom_SetVisitors_2:
# 38 "data/maps/UnionRoom/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_MAN_3
# 39 "data/maps/UnionRoom/scripts.pory"
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_HIKER
# 40 "data/maps/UnionRoom/scripts.pory"
	clearflag FLAG_TEMP_1
	goto UnionRoom_SetVisitors_1


UnionRoom_EventScript_Attendant::
# 46 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_EventScript_Attendant_Text_0, MSGBOX_NPC
	end


UnionRoom_Visitor1::
# 51 "data/maps/UnionRoom/scripts.pory"
	lock
# 52 "data/maps/UnionRoom/scripts.pory"
	faceplayer
# 53 "data/maps/UnionRoom/scripts.pory"
	compare VAR_TEMP_0, MAP_OLDALE_TOWN_POKEMON_CENTER_2F
	goto_if_eq UnionRoom_Visitor1_2
UnionRoom_Visitor1_1:
# 56 "data/maps/UnionRoom/scripts.pory"
	release
	end

UnionRoom_Visitor1_2:
# 54 "data/maps/UnionRoom/scripts.pory"
	call UnionRoom_Finn
	goto UnionRoom_Visitor1_1


UnionRoom_Finn:
# 61 "data/maps/UnionRoom/scripts.pory"
	goto_if_set FLAG_OLDALE_ZIGZAGOON_TRADED, UnionRoom_Finn_2
# 65 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Finn_Text_1
# 66 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Finn_Text_2
# 67 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Finn_Text_3
# 68 "data/maps/UnionRoom/scripts.pory"
	goto_if_set FLAG_EV_MODE, UnionRoom_Finn_5
UnionRoom_Finn_4:
# 71 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Finn_Text_5, MSGBOX_YESNO
# 72 "data/maps/UnionRoom/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq UnionRoom_Finn_8
# 75 "data/maps/UnionRoom/scripts.pory"
	special ChoosePartyMon
# 76 "data/maps/UnionRoom/scripts.pory"
	compare VAR_0x8004, PARTY_SIZE
	goto_if_ge UnionRoom_Finn_11
# 79 "data/maps/UnionRoom/scripts.pory"
	setvar VAR_0x8005, INGAME_TRADE_GALAR_ZIGZAGOON
# 80 "data/maps/UnionRoom/scripts.pory"
	specialvar VAR_RESULT, GetTradeSpecies
# 81 "data/maps/UnionRoom/scripts.pory"
	compare VAR_RESULT, SPECIES_ZIGZAGOON
	goto_if_ne UnionRoom_Finn_15
UnionRoom_Finn_13:
# 85 "data/maps/UnionRoom/scripts.pory"
	bufferpartymonnick STR_VAR_1, VAR_0x8004
# 86 "data/maps/UnionRoom/scripts.pory"
	specialvar VAR_RESULT, ChosenMonHasEffortRibbon
# 87 "data/maps/UnionRoom/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq UnionRoom_Finn_19
# 91 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Finn_Text_8, MSGBOX_YESNO
# 92 "data/maps/UnionRoom/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq UnionRoom_Finn_22
# 95 "data/maps/UnionRoom/scripts.pory"
	special CreateInGameTradePokemon
# 96 "data/maps/UnionRoom/scripts.pory"
	special DoInGameTradeScene
# 97 "data/maps/UnionRoom/scripts.pory"
	setflag FLAG_OLDALE_ZIGZAGOON_TRADED
# 98 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Finn_Text_9
	return

UnionRoom_Finn_2:
# 62 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Finn_Text_0
	return

UnionRoom_Finn_5:
# 69 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Finn_Text_4
	goto UnionRoom_Finn_4

UnionRoom_Finn_8:
	return

UnionRoom_Finn_11:
	return

UnionRoom_Finn_14:
# 82 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Finn_Text_6
	return

UnionRoom_Finn_15:
# 81 "data/maps/UnionRoom/scripts.pory"
	compare VAR_RESULT, SPECIES_LINOONE
	goto_if_ne UnionRoom_Finn_14
	goto UnionRoom_Finn_13

UnionRoom_Finn_19:
# 88 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Finn_Text_7
	return

UnionRoom_Finn_22:
	return


UnionRoom_Visitor2::
# 102 "data/maps/UnionRoom/scripts.pory"
	compare VAR_TEMP_0, MAP_OLDALE_TOWN_POKEMON_CENTER_2F
	goto_if_eq UnionRoom_Visitor2_2
UnionRoom_Visitor2_1:
	end

UnionRoom_Visitor2_2:
# 103 "data/maps/UnionRoom/scripts.pory"
	msgbox UnionRoom_Visitor2_Text_0, MSGBOX_NPC
	goto UnionRoom_Visitor2_1


UnionRoom_Entrance_Text_0:
# 9 "data/maps/UnionRoom/scripts.pory"
	.string "The Union Room is where Trainers from\n"
	.string "different regions meet. Bring your\l"
	.string "Pokédex next time and I'll let you in!$"

UnionRoom_Entrance_Text_1:
# 11 "data/maps/UnionRoom/scripts.pory"
	.string "Welcome! Would you like to visit the\n"
	.string "Union Room?$"

UnionRoom_Enthusiasts_Text_0:
# 24 "data/maps/UnionRoom/scripts.pory"
	.string "Pokémon enthusiasts meet up here. Some\n"
	.string "know tricks you won't learn from a TM!$"

UnionRoom_DoubleBattles_Text_0:
# 29 "data/maps/UnionRoom/scripts.pory"
	.string "In a double battle, Follow Me draws\n"
	.string "attacks away from a partner. Watch out\l"
	.string "for moves like Surf that hit both\l"
	.string "Pokémon!$"

UnionRoom_EventScript_Attendant_Text_0:
# 46 "data/maps/UnionRoom/scripts.pory"
	.string "Different Trainers visit each Pokémon\n"
	.string "Center. Step on the pad at the bottom\l"
	.string "of the room to head back.$"

UnionRoom_Finn_Text_0:
# 62 "data/maps/UnionRoom/scripts.pory"
	.string "Your old partner's been digging through\n"
	.string "my rucksack. Found a biscuit I'd lost on\l"
	.string "the train back in Galar!$"

UnionRoom_Finn_Text_1:
# 65 "data/maps/UnionRoom/scripts.pory"
	.string "I'm Finn, from Galar! Back home, our\n"
	.string "Zigzagoon are black and white. First\l"
	.string "time I saw a brown one here, I thought\l"
	.string "it had rolled in mud!$"

UnionRoom_Finn_Text_2:
# 66 "data/maps/UnionRoom/scripts.pory"
	.string "I'm looking for a Hoenn Zigzagoon or\n"
	.string "Linoone with an Effort Ribbon.$"

UnionRoom_Finn_Text_3:
# 67 "data/maps/UnionRoom/scripts.pory"
	.string "The league automatically gives these\n"
	.string "ribbons out if you max out a Pokémon's\l"
	.string "Triumph Points.$"

UnionRoom_Finn_Text_4:
# 69 "data/maps/UnionRoom/scripts.pory"
	.string "But I hear someone gives them out for\n"
	.string "maxing out a Pokémon's effort values\l"
	.string "too.$"

UnionRoom_Finn_Text_5:
# 71 "data/maps/UnionRoom/scripts.pory"
	.string "Fancy trading one for my Galarian\n"
	.string "Zigzagoon, Riff?$"

UnionRoom_Finn_Text_6:
# 82 "data/maps/UnionRoom/scripts.pory"
	.string "I'm after a Zigzagoon or Linoone from\n"
	.string "Hoenn. The brown-striped kind!$"

UnionRoom_Finn_Text_7:
# 88 "data/maps/UnionRoom/scripts.pory"
	.string "I don't see an Effort Ribbon on\n"
	.string "{STR_VAR_1}. Come back when you've\l"
	.string "earned one!$"

UnionRoom_Finn_Text_8:
# 91 "data/maps/UnionRoom/scripts.pory"
	.string "Trade {STR_VAR_1} for Riff? Any\n"
	.string "held item goes with your Pokémon.$"

UnionRoom_Finn_Text_9:
# 98 "data/maps/UnionRoom/scripts.pory"
	.string "Cheers! Riff loves a good scrap. Take\n"
	.string "care of him!$"

UnionRoom_Visitor2_Text_0:
# 103 "data/maps/UnionRoom/scripts.pory"
	.string "I hike all over Sinnoh. On Mt. Coronet I\n"
	.string "can follow my footprints back through\l"
	.string "the snow. Here I took one wrong turn\l"
	.string "and ended up in a flower shop!$"
