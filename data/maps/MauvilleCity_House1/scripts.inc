# 1 "data/maps/MauvilleCity_House1/scripts.pory"

# 2 "data/maps/MauvilleCity_House1/scripts.pory"
MauvilleCity_House1_MapScripts::
# 3 "data/maps/MauvilleCity_House1/scripts.pory"
	.byte 0

MauvilleCity_House1_EventScript_RockSmashDude::
# 8 "data/maps/MauvilleCity_House1/scripts.pory"
	lock
# 9 "data/maps/MauvilleCity_House1/scripts.pory"
	faceplayer
# 10 "data/maps/MauvilleCity_House1/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_ROCK_SMASH, MauvilleCity_House1_EventScript_RockSmashDude_2
MauvilleCity_House1_EventScript_RockSmashDude_1:
# 13 "data/maps/MauvilleCity_House1/scripts.pory"
	msgbox MauvilleCity_House1_Text_ImRockSmashDudeTakeThis, MSGBOX_DEFAULT
# 14 "data/maps/MauvilleCity_House1/scripts.pory"
	compare VAR_MONOTYPE, TYPE_NONE
	goto_if_ne MauvilleCity_House1_EventScript_RockSmashDude_5
# 17 "data/maps/MauvilleCity_House1/scripts.pory"
	giveitem ITEM_TM_ROCK_SMASH, 6
MauvilleCity_House1_EventScript_RockSmashDude_4:
# 19 "data/maps/MauvilleCity_House1/scripts.pory"
	setflag FLAG_RECEIVED_HM_ROCK_SMASH
# 20 "data/maps/MauvilleCity_House1/scripts.pory"
	setflag FLAG_HIDE_ROUTE_111_ROCK_SMASH_TIP_GUY
# 21 "data/maps/MauvilleCity_House1/scripts.pory"
	msgbox MauvilleCity_House1_Text_ExplainRockSmash, MSGBOX_DEFAULT
# 22 "data/maps/MauvilleCity_House1/scripts.pory"
	release
	end

MauvilleCity_House1_EventScript_RockSmashDude_2:
# 11 "data/maps/MauvilleCity_House1/scripts.pory"
	goto MauvilleCity_House1_EventScript_ReceivedRockSmash
	goto MauvilleCity_House1_EventScript_RockSmashDude_1

MauvilleCity_House1_EventScript_RockSmashDude_5:
# 15 "data/maps/MauvilleCity_House1/scripts.pory"
	giveitem ITEM_TM_ROCK_SMASH, 8
	goto MauvilleCity_House1_EventScript_RockSmashDude_4


# 26 "data/maps/MauvilleCity_House1/scripts.pory"

# 27 "data/maps/MauvilleCity_House1/scripts.pory"

# 28 "data/maps/MauvilleCity_House1/scripts.pory"
MauvilleCity_House1_EventScript_ReceivedRockSmash::
# 29 "data/maps/MauvilleCity_House1/scripts.pory"
	msgbox MauvilleCity_House1_Text_MonCanFlyOutOfSmashedRock, MSGBOX_DEFAULT
# 30 "data/maps/MauvilleCity_House1/scripts.pory"
	release
# 31 "data/maps/MauvilleCity_House1/scripts.pory"
	end
# 32 "data/maps/MauvilleCity_House1/scripts.pory"

# 33 "data/maps/MauvilleCity_House1/scripts.pory"
MauvilleCity_House1_Text_ImRockSmashDudeTakeThis:
# 34 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "Woohoo!\p"
# 35 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "I hear people call me the ROCK SMASH\n"
# 36 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "GUY, but I find that sort of degrading.\p"
# 37 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "I think I deserve a bit more respect,\n"
# 38 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "like maybe the ROCK SMASH DUDE.\p"
# 39 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "Woohoo!\p"
# 40 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "Anyways, your POKéMON look pretty\n"
# 41 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "strong.\p"
# 42 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "I like that!\n"
# 43 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "Here, take this TM!$"
# 44 "data/maps/MauvilleCity_House1/scripts.pory"

# 45 "data/maps/MauvilleCity_House1/scripts.pory"
MauvilleCity_House1_Text_ExplainRockSmash:
# 46 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "That TM contains ROCK SMASH.\p"
# 47 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "If you come across large boulders\n"
# 48 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "that block your path…\p"
# 49 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "Well, use ROCK SMASH and smash\n"
# 50 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "them right out of your way!\p"
# 51 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "Yes, sir! Smash rocks aside, I say!\n"
# 52 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "Woohoo!$"
# 53 "data/maps/MauvilleCity_House1/scripts.pory"

# 54 "data/maps/MauvilleCity_House1/scripts.pory"
MauvilleCity_House1_Text_MonCanFlyOutOfSmashedRock:
# 55 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "Oh, yes, if you smash a rock, a POKéMON\n"
# 56 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "could come flying out of hiding.\p"
# 57 "data/maps/MauvilleCity_House1/scripts.pory"
	.string "Woohoo!$"
