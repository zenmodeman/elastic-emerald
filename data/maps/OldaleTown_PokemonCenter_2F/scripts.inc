# 1 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
OldaleTown_PokemonCenter_2F_MapScripts::
# 2 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CableClub_OnFrame
# 3 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, CableClub_OnWarp
# 4 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, CableClub_OnLoad
# 5 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, CableClub_OnTransition
# 6 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.byte 0

OldaleTown_PokemonCenter_2F_Tutor::
# 10 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	lock
# 11 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	faceplayer
# 12 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_0
# 13 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_1
# 14 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_2
# 15 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_3
# 16 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_4
# 17 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_5
# 18 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_6, MSGBOX_YESNO
# 19 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq OldaleTown_PokemonCenter_2F_Tutor_2
# 34 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_11
OldaleTown_PokemonCenter_2F_Tutor_1:
# 36 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	release
	end

OldaleTown_PokemonCenter_2F_Tutor_2:
# 20 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	fadescreen FADE_TO_BLACK
# 21 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	special ChooseMonForFollowMeTutor
# 22 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	lock
# 23 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	faceplayer
# 24 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	compare VAR_RESULT, FOLLOW_ME_TUTOR_UNQUALIFIED
	goto_if_eq OldaleTown_PokemonCenter_2F_Tutor_5
# 28 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq OldaleTown_PokemonCenter_2F_Tutor_6
# 31 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_10
	goto OldaleTown_PokemonCenter_2F_Tutor_1

OldaleTown_PokemonCenter_2F_Tutor_5:
# 25 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	special Script_BufferChosenMonTriumph
# 26 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_7
# 27 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_8
	goto OldaleTown_PokemonCenter_2F_Tutor_1

OldaleTown_PokemonCenter_2F_Tutor_6:
# 29 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Tutor_Text_9
	goto OldaleTown_PokemonCenter_2F_Tutor_1


OldaleTown_PokemonCenter_2F_Furret::
# 41 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	lock
# 42 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	faceplayer
# 43 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	playmoncry SPECIES_FURRET, CRY_MODE_NORMAL
# 44 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_Furret_Text_0
# 45 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	waitmoncry
# 46 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	release
	end


OldaleTown_PokemonCenter_2F_EventScript_Machines::
# 51 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	lock
# 52 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	faceplayer
# 53 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	goto_if_set FLAG_RESOURCE_MODE, OldaleTown_PokemonCenter_2F_EventScript_Machines_2
# 58 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_EventScript_Machines_Text_3
# 59 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_EventScript_Machines_Text_4
OldaleTown_PokemonCenter_2F_EventScript_Machines_1:
# 61 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	release
	end

OldaleTown_PokemonCenter_2F_EventScript_Machines_2:
# 54 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_EventScript_Machines_Text_0
# 55 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_EventScript_Machines_Text_1
# 56 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_EventScript_Machines_Text_2
	goto OldaleTown_PokemonCenter_2F_EventScript_Machines_1


OldaleTown_PokemonCenter_2F_EventScript_WonderTrade::
# 66 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	msgbox OldaleTown_PokemonCenter_2F_EventScript_WonderTrade_Text_0, MSGBOX_NPC
	end


OldaleTown_PokemonCenter_2F_Tutor_Text_0:
# 12 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "Furret's my favorite Pokémon! People\n"
	.string "tell me there are plenty of stronger\l"
	.string "Pokémon out there.$"

OldaleTown_PokemonCenter_2F_Tutor_Text_1:
# 13 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "Heh! I know just what makes my partner\n"
	.string "special!$"

OldaleTown_PokemonCenter_2F_Tutor_Text_2:
# 14 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "My Furret has the Hidden Ability\n"
	.string "Covered. The added effects of attacks\l"
	.string "don't faze it one bit!$"

OldaleTown_PokemonCenter_2F_Tutor_Text_3:
# 15 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "In a Double Battle, I have Furret use\n"
	.string "Follow Me. It takes hits for its partner\l"
	.string "without worrying about those pesky\l"
	.string "side effects!$"

OldaleTown_PokemonCenter_2F_Tutor_Text_4:
# 16 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "Are you a Sentret or Furret fan, too?\n"
	.string "I'll teach yours Follow Me for free!$"

OldaleTown_PokemonCenter_2F_Tutor_Text_5:
# 17 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "But I want to see how far you've come\n"
	.string "together. Your Sentret or Furret needs\l"
	.string "at least 20 Triumph Points.$"

OldaleTown_PokemonCenter_2F_Tutor_Text_6:
# 18 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "So, shall I teach it Follow Me?$"

OldaleTown_PokemonCenter_2F_Tutor_Text_7:
# 26 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "Let's see... {STR_VAR_1} has\n"
	.string "{STR_VAR_2} out of the 20 Triumph\l"
	.string "Points it needs.$"

OldaleTown_PokemonCenter_2F_Tutor_Text_8:
# 27 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "Keep battling together! I bet\n"
	.string "{STR_VAR_1} will surprise you. Come\l"
	.string "see us again when you reach 20!$"

OldaleTown_PokemonCenter_2F_Tutor_Text_9:
# 29 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "There you go! Try Follow Me in a Double\n"
	.string "Battle. Your partner will steal the\l"
	.string "show!$"

OldaleTown_PokemonCenter_2F_Tutor_Text_10:
# 31 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "Come back anytime! My Furret and I will\n"
	.string "be right here.$"

OldaleTown_PokemonCenter_2F_Tutor_Text_11:
# 34 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "Oh, well! It's always nice to meet\n"
	.string "another Furret fan!$"

OldaleTown_PokemonCenter_2F_Furret_Text_0:
# 44 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "Furret stretched up on its hind legs.\n"
	.string "Everyone turned to look!$"

OldaleTown_PokemonCenter_2F_EventScript_Machines_Text_0:
# 54 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "I used my last TM on a Pokémon I ended\n"
	.string "up leaving in the PC…$"

OldaleTown_PokemonCenter_2F_EventScript_Machines_Text_1:
# 55 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "The Underdog Meister reimburses TM use\n"
	.string "for weaker Pokémon, those who have a\l"
	.string "Max Tier Points value less than 3.$"

OldaleTown_PokemonCenter_2F_EventScript_Machines_Text_2:
# 56 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "So now, I check if I should give a TM to\n"
	.string "one of these Pokémon first.$"

OldaleTown_PokemonCenter_2F_EventScript_Machines_Text_3:
# 58 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "When I was young, a TM broke after one\n"
	.string "use. We'd save one for months for fear\l"
	.string "we'd never find another!$"

OldaleTown_PokemonCenter_2F_EventScript_Machines_Text_4:
# 59 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "These new TMs can teach a move over\n"
	.string "and over without breaking. How\l"
	.string "convenient things are now!$"

OldaleTown_PokemonCenter_2F_EventScript_WonderTrade_Text_0:
# 66 "data/maps/OldaleTown_PokemonCenter_2F/scripts.pory"
	.string "We may be able to offer Wonder Trades\n"
	.string "here someday. Please check back later!$"
