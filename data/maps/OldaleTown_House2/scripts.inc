OldaleTown_House2_MapScripts::
	.byte 0


OldaleTown_House2_EventScript_Woman::
# 4 "data/maps/OldaleTown_House2/scripts.pory"
	lock
# 5 "data/maps/OldaleTown_House2/scripts.pory"
	faceplayer
# 6 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Woman_Text_0
# 7 "data/maps/OldaleTown_House2/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, OldaleTown_House2_EventScript_Woman_2
# 10 "data/maps/OldaleTown_House2/scripts.pory"
	specialvar VAR_RESULT, GetTradeObedienceLevel
# 11 "data/maps/OldaleTown_House2/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_RESULT
# 12 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Woman_Text_2
OldaleTown_House2_EventScript_Woman_1:
# 14 "data/maps/OldaleTown_House2/scripts.pory"
	goto_if_set FLAG_EV_MODE, OldaleTown_House2_EventScript_Woman_6
OldaleTown_House2_EventScript_Woman_5:
# 26 "data/maps/OldaleTown_House2/scripts.pory"
	release
	end

OldaleTown_House2_EventScript_Woman_2:
# 8 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Woman_Text_1
	goto OldaleTown_House2_EventScript_Woman_1

OldaleTown_House2_EventScript_Woman_6:
# 15 "data/maps/OldaleTown_House2/scripts.pory"
	specialvar VAR_RESULT, GetEVStatCap
# 16 "data/maps/OldaleTown_House2/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_RESULT
# 17 "data/maps/OldaleTown_House2/scripts.pory"
	specialvar VAR_RESULT, GetTrainingEVTotal
# 18 "data/maps/OldaleTown_House2/scripts.pory"
	buffernumberstring STR_VAR_2, VAR_RESULT
# 19 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Woman_Text_3
# 20 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Woman_Text_4
# 21 "data/maps/OldaleTown_House2/scripts.pory"
	goto_if_unset FLAG_BADGE07_GET, OldaleTown_House2_EventScript_Woman_8
	goto OldaleTown_House2_EventScript_Woman_5

OldaleTown_House2_EventScript_Woman_8:
# 22 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Woman_Text_5
# 23 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Woman_Text_6
	goto OldaleTown_House2_EventScript_Woman_5


OldaleTown_House2_EventScript_Man::
# 31 "data/maps/OldaleTown_House2/scripts.pory"
	lock
# 32 "data/maps/OldaleTown_House2/scripts.pory"
	faceplayer
# 33 "data/maps/OldaleTown_House2/scripts.pory"
	goto_if_set FLAG_LEVEL_CAP, OldaleTown_House2_EventScript_Man_2
# 38 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Man_Text_3
# 39 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Man_Text_4
OldaleTown_House2_EventScript_Man_1:
# 41 "data/maps/OldaleTown_House2/scripts.pory"
	release
	end

OldaleTown_House2_EventScript_Man_2:
# 34 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Man_Text_0
# 35 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Man_Text_1
# 36 "data/maps/OldaleTown_House2/scripts.pory"
	msgbox OldaleTown_House2_EventScript_Man_Text_2
	goto OldaleTown_House2_EventScript_Man_1


OldaleTown_House2_EventScript_Woman_Text_0:
# 6 "data/maps/OldaleTown_House2/scripts.pory"
	.string "May I see your Trainer Card? I can tell\n"
	.string "you a few things from your Badges.$"

OldaleTown_House2_EventScript_Woman_Text_1:
# 8 "data/maps/OldaleTown_House2/scripts.pory"
	.string "All eight! Even Pokémon you got in\n"
	.string "trades will obey you at any level.$"

OldaleTown_House2_EventScript_Woman_Text_2:
# 12 "data/maps/OldaleTown_House2/scripts.pory"
	.string "With your experience, traded Pokémon\n"
	.string "up to level {STR_VAR_1} will obey\l"
	.string "you. A new Badge will earn you a little\l"
	.string "more respect!$"

OldaleTown_House2_EventScript_Woman_Text_3:
# 19 "data/maps/OldaleTown_House2/scripts.pory"
	.string "There's only so much a Pokémon can get\n"
	.string "out of training at your stage of the\l"
	.string "journey.$"

OldaleTown_House2_EventScript_Woman_Text_4:
# 20 "data/maps/OldaleTown_House2/scripts.pory"
	.string "Right now, that's {STR_VAR_1}\n"
	.string "Effort Values per stat and\l"
	.string "{STR_VAR_2} in total.$"

OldaleTown_House2_EventScript_Woman_Text_5:
# 22 "data/maps/OldaleTown_House2/scripts.pory"
	.string "As you gain experience earning Badges,\n"
	.string "you'll be able to train them further.$"

OldaleTown_House2_EventScript_Woman_Text_6:
# 23 "data/maps/OldaleTown_House2/scripts.pory"
	.string "As you get more badges, I can tell you\n"
	.string "how this changes.$"

OldaleTown_House2_EventScript_Man_Text_0:
# 34 "data/maps/OldaleTown_House2/scripts.pory"
	.string "Oh, you've decided to stick to the\n"
	.string "recommended levels!$"

OldaleTown_House2_EventScript_Man_Text_1:
# 35 "data/maps/OldaleTown_House2/scripts.pory"
	.string "As you progress through your journey,\n"
	.string "even outside of just getting gym\l"
	.string "badges, your recommended levels can\l"
	.string "change!$"

OldaleTown_House2_EventScript_Man_Text_2:
# 36 "data/maps/OldaleTown_House2/scripts.pory"
	.string "Ask the helper at the Pokémon Center\n"
	.string "for the recommended level whenever you\l"
	.string "lose track.$"

OldaleTown_House2_EventScript_Man_Text_3:
# 38 "data/maps/OldaleTown_House2/scripts.pory"
	.string "Whenever I reach a new town, I ask the\n"
	.string "helper at the Pokémon Center for the\l"
	.string "recommended level.$"

OldaleTown_House2_EventScript_Man_Text_4:
# 39 "data/maps/OldaleTown_House2/scripts.pory"
	.string "I could train my Pokémon well beyond it…\n"
	.string "But where's the fun in knowing I'll win?$"
