# 1 "data/maps/RustboroCity_House1/scripts.pory"

# 2 "data/maps/RustboroCity_House1/scripts.pory"

# 3 "data/maps/RustboroCity_House1/scripts.pory"
RustboroCity_House1_MapScripts::
# 4 "data/maps/RustboroCity_House1/scripts.pory"
	.byte 0

RustboroCity_House1_EventScript_Trader::
# 8 "data/maps/RustboroCity_House1/scripts.pory"
	lock
# 9 "data/maps/RustboroCity_House1/scripts.pory"
	faceplayer
# 10 "data/maps/RustboroCity_House1/scripts.pory"
	goto_if_set FLAG_RUSTBORO_NPC_TRADE_COMPLETED, RustboroCity_House1_EventScript_Trader_2
# 13 "data/maps/RustboroCity_House1/scripts.pory"
	setvar VAR_0x8005, INGAME_TRADE_SEEDOT
# 14 "data/maps/RustboroCity_House1/scripts.pory"
	specialvar VAR_0x8009, GetInGameTradeSpeciesInfo
# 15 "data/maps/RustboroCity_House1/scripts.pory"
	msgbox RustboroCity_House1_Text_IllTradeIfYouWant, MSGBOX_YESNO
# 16 "data/maps/RustboroCity_House1/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq RustboroCity_House1_EventScript_Trader_6
RustboroCity_House1_EventScript_Trader_5:
# 32 "data/maps/RustboroCity_House1/scripts.pory"
	msgbox RustboroCity_House1_Text_YouDontWantToThatsOkay
RustboroCity_House1_EventScript_Trader_1:
# 34 "data/maps/RustboroCity_House1/scripts.pory"
	release
	end

RustboroCity_House1_EventScript_Trader_2:
# 11 "data/maps/RustboroCity_House1/scripts.pory"
	msgbox RustboroCity_House1_Text_AnyPokemonCanBeCute
	goto RustboroCity_House1_EventScript_Trader_1

RustboroCity_House1_EventScript_Trader_6:
# 17 "data/maps/RustboroCity_House1/scripts.pory"
	special ChoosePartyMon
# 18 "data/maps/RustboroCity_House1/scripts.pory"
	compare VAR_0x8004, PARTY_SIZE
	goto_if_lt RustboroCity_House1_EventScript_Trader_8
	goto RustboroCity_House1_EventScript_Trader_5

RustboroCity_House1_EventScript_Trader_8:
# 19 "data/maps/RustboroCity_House1/scripts.pory"
	specialvar VAR_RESULT, GetTradeSpecies
# 20 "data/maps/RustboroCity_House1/scripts.pory"
	compare VAR_RESULT, VAR_0x8009
	goto_if_eq RustboroCity_House1_EventScript_Trader_11
# 25 "data/maps/RustboroCity_House1/scripts.pory"
	bufferspeciesname STR_VAR_1, VAR_0x8009
# 26 "data/maps/RustboroCity_House1/scripts.pory"
	msgbox RustboroCity_House1_Text_DoesntLookLikeMonToMe
RustboroCity_House1_EventScript_Trader_10:
# 28 "data/maps/RustboroCity_House1/scripts.pory"
	release
	end

RustboroCity_House1_EventScript_Trader_11:
# 21 "data/maps/RustboroCity_House1/scripts.pory"
	call EventScript_DoInGameTrade
# 22 "data/maps/RustboroCity_House1/scripts.pory"
	msgbox RustboroCity_House1_Text_PleaseBeGoodToMyPokemon
# 23 "data/maps/RustboroCity_House1/scripts.pory"
	setflag FLAG_RUSTBORO_NPC_TRADE_COMPLETED
	goto RustboroCity_House1_EventScript_Trader_10


# 38 "data/maps/RustboroCity_House1/scripts.pory"

# 39 "data/maps/RustboroCity_House1/scripts.pory"
RustboroCity_House1_EventScript_Hiker::
# 40 "data/maps/RustboroCity_House1/scripts.pory"
	msgbox RustboroCity_House1_Text_AllSortsOfPlaces, MSGBOX_NPC
# 41 "data/maps/RustboroCity_House1/scripts.pory"
	end
# 42 "data/maps/RustboroCity_House1/scripts.pory"

# 43 "data/maps/RustboroCity_House1/scripts.pory"
RustboroCity_House1_Text_IllTradeIfYouWant:
# 44 "data/maps/RustboroCity_House1/scripts.pory"
	.string "Huh? My POKéMON is cute?\n"
# 45 "data/maps/RustboroCity_House1/scripts.pory"
	.string "Sure, I knew that.\p"
# 46 "data/maps/RustboroCity_House1/scripts.pory"
	.string "But if you really want, I'm willing\n"
# 47 "data/maps/RustboroCity_House1/scripts.pory"
	.string "to trade it to you.\p"
# 48 "data/maps/RustboroCity_House1/scripts.pory"
	.string "I'll trade you my {STR_VAR_2} for\n"
# 49 "data/maps/RustboroCity_House1/scripts.pory"
	.string "a {STR_VAR_1} if you want.$"
# 50 "data/maps/RustboroCity_House1/scripts.pory"

# 51 "data/maps/RustboroCity_House1/scripts.pory"
RustboroCity_House1_Text_PleaseBeGoodToMyPokemon:
# 52 "data/maps/RustboroCity_House1/scripts.pory"
	.string "Eheheh…\n"
# 53 "data/maps/RustboroCity_House1/scripts.pory"
	.string "Please be good to my POKéMON.$"
# 54 "data/maps/RustboroCity_House1/scripts.pory"

# 55 "data/maps/RustboroCity_House1/scripts.pory"
RustboroCity_House1_Text_DoesntLookLikeMonToMe:
# 56 "data/maps/RustboroCity_House1/scripts.pory"
	.string "Huh? That doesn't look anything like\n"
# 57 "data/maps/RustboroCity_House1/scripts.pory"
	.string "a {STR_VAR_1} to me.$"
# 58 "data/maps/RustboroCity_House1/scripts.pory"

# 59 "data/maps/RustboroCity_House1/scripts.pory"
RustboroCity_House1_Text_YouDontWantToThatsOkay:
# 60 "data/maps/RustboroCity_House1/scripts.pory"
	.string "Oh, if you don't want to, that's okay.\n"
# 61 "data/maps/RustboroCity_House1/scripts.pory"
	.string "But my POKéMON is cute, you know…$"
# 62 "data/maps/RustboroCity_House1/scripts.pory"

# 63 "data/maps/RustboroCity_House1/scripts.pory"
RustboroCity_House1_Text_AnyPokemonCanBeCute:
# 64 "data/maps/RustboroCity_House1/scripts.pory"
	.string "Any POKéMON can be cute if you raise\n"
# 65 "data/maps/RustboroCity_House1/scripts.pory"
	.string "it with care and kindness.$"
# 66 "data/maps/RustboroCity_House1/scripts.pory"

# 67 "data/maps/RustboroCity_House1/scripts.pory"
RustboroCity_House1_Text_AllSortsOfPlaces:
# 68 "data/maps/RustboroCity_House1/scripts.pory"
	.string "In all sorts of places, there are all\n"
# 69 "data/maps/RustboroCity_House1/scripts.pory"
	.string "sorts of POKéMON and people.\p"
# 70 "data/maps/RustboroCity_House1/scripts.pory"
	.string "I find that fascinating, so I go to all\n"
# 71 "data/maps/RustboroCity_House1/scripts.pory"
	.string "sorts of places.$"
