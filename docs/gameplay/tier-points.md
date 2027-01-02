# Tier Points
This page presents  Tier Points values for Pokemon. These points are most relevant for the "Tiered" option avaialble at the start of the game, where the sum of points on the team cannot exceed the points cap of *20*; there are automatic procedures that take place based on changes to a team violating the cap, such as auto-boxing a newly captured Pokemon or a Pokemon whose evolution exceeds the Tier Points value.

The Tier Points system also has added functionality tied to the Tera system in Restricted Mode where a Pokemon that has a Tier Points value of 4 or higher cannot tera unless it has an ability or form exception. See [Curated Tera Type Distribution](curated-tera-type-distribution.md) for more information on that.

This document lists the currently implemented changes in points based on progression. A Pokemon species' tier points can go down as the game progresses, but it can never go up without some other change in state such as an evolution or an ability change. 

For some of the lists, especially for Tier Points values of 1 and 2, are organized between fully evolved Pokemon and not fully evolved Pokemon. This is to separate the Pokemon whose points are low because of their terminal power level from the Pokemon that have low points only if the user deliberately chooses to not evolve them. 

## MaxTierPoints and move teaching

The game uses a function call, `GetMonMaxTierPoints`, to acquire the highest current Tier Points value across the current Pokemon, its evolutions, and any megas within the line. In settings where a Pokemon cannot evolve into its evolution (e.g. Fletchling cannot become Fletchinder or Talonflame in Mono Normal or in non-Mono-Ghost Restricted Mode, Nincada cannot naturally produce Shedinja), the evolution is not accounted for in max tier points value.

In Resource Mode, Pokémon with *MaxTierPoints <= 2* receive free Pokémon Center tutor lessons and move relearner lessons, including when the corresponding resource is exhausted. Any TMs they use are also replenished immediately after, with some flavor text. 

In Restricted Mode, Pokémon with *MaxTierPoints >= 5** cannot learn a TM or tutor move before its earliest level in their **current species'** level-up learnset. 

### Unavailable until the Post-Game
All Legendaries/Mythicals with a BST above 600 aside from Regigigas are unavailable until the post-game.

Beyond that, all Pokemon should be elligble in some way, though some Pokemon have been given some Restricted Mode limitations to maintain a power level within the 6-tier-point value.

In the event that a player decides to give themselves one of the following Pokemon with debug mode, they are set to always have the maximum Tier Points value of 6, although they are well above the curve of a Tier Points 6 Pokemon:

- **Kanto**: Mewtwo
- **Johto**: Lugia, Lugia-Shadow, Ho-Oh
- **Hoenn**: Kyogre, Groudon, Rayquaza
- **Sinnoh**: Dialga, Dialga-Origin, Palkia, Palkia-Origin, Giratina, Giratina-Origin, Arceus (all types
- **Unova**: Reshiram, Zekrom, Kyurem, Kyurem-White, Kyurem-Black
- **Kalos**: Xerneas, Yveltal
- **Alola**: Necrozma-Dusk-Mane, Necrozma-Dawn-Wings
- **Galar**: Zacian, Zacian-Crowned, Zamazenta, Zamazenta-Crowned, Eternatus, Calyrex-Ice, Calyrex-Shadow
- **Paldea**: Koraidon, Miraidon

## Varying Tier Points based on Ability

This covers Pokemon with different Tier Points schemes based on notable differences in potency depending on ability. To avoid excessive conditional sets, these point values are narrowed down to a small pool  of notable abilities. Not all Pokemon with the below ability categories will have ability-oriented conditionals, especially in cases where a Pokemon has multiple comparably potent abilities.

It's also worth noting that some of these Pokemon also have progression restrictions on using ability patches, which are documented in the [Restricted Mode documentation](restricted-mode.md). 

### Weather and Terrain
- **Politoed**
	- If Drizzle: always 6 Points
	- If not Drizzle: always 3 Points
- **Pelipper**
	- If Drizzle: always 6 Points
	- If not Drizzle: starts at 3 Points; drops to 2 Points after 5 badges
- **Torkoal**
	- If Drought: always 6 Points
	- If not Drought: starts at 5 Points; drops to 4 Points after 3 badges; ends at 3 Points after 6 badges
- **Vulpix**
	- If Drought: starts at 6 Points; drops to 5 Points after 8 badges
	- If not Drought: starts at 3 Points; drops to 2 Points after 3 badges; ends at 1 Point after 4 badges
- **Vulpix-Alola**
	- If Snow Warning: starts at 6 Points; drops to 5 Points after 8 badges
	- If not Snow Warning: starts at 3 Points; drops to 2 Points after 3 badges; ends at 1 Point after 4 badges
- **Ninetales**
	- If Drought: always 6 Points
	- If not Drought: starts at 6 Points; drops to 5 Points after 2 badges; drops to 4 Points after 3 badges; ends at 3 Points after 4 badges
- **Ninetales-Alola**
	- If Snow Warning: starts at 6 Points; drops to 5 Points after 8 badges
	- If not Snow Warning: starts at 6 Points; drops to 5 Points after 2 badges; drops to 4 Points after 3 badges; ends at 3 Points after 4 badges
- **Snover**
	- If Snow Warning: starts at 5 Points; drops to 4 Points after 2 badges; ends at 3 Points after 3 badges
	- If not Snow Warning: starts at 3 Points; drops to 2 Points after 4 badges
- **Abomasnow**
	- If Snow Warning: starts at 5 Points; drops to 4 Points after 8 badges
	- If not Snow Warning: starts at 3 Points; drops to 2 Points after 5 badges
- **Amaura**
	- If Snow Warning: starts at 5 Points; drops to 4 Points after 2 badges; ends at 3 Points after 3 badges
	- If not Snow Warning: starts at 3 Points; drops to 2 Points after 5 badges
- **Aurorus**
	- If Snow Warning: starts at 5 Points; drops to 4 Points after 8 badges
	- If not Snow Warning: starts at 3 Points; drops to 2 Points after 6 badges
- **Vanilluxe**
	- If Snow Warning: starts at 5 Points; drops to 4 Points after 8 badges
	- If not Snow Warning: starts at 3 Points; drops to 2 Points after 5 badges
- **Gigalith**
	- If Sand Stream: starts at 6 Points; drops to 5 Points after 6 badges; ends at 4 Points after 8 badges
	- If not Sand Stream: starts at 4 Points; drops to 3 Points after 6 badges
- **Tyranitar**
	- If Sand Stream: always 6 Points
	- If not Sand Stream: always 4 Points

### Regenerator
- **Slowpoke, Slowpoke-Galar**
	- If Regenerator: starts at 4 Points; drops to 3 Points after 5 badges
	- If not Regenerator: starts at 3 Points; drops to 2 Points after 3 badges
- **Slowbro, Slowbro-Galar, Slowking, Slowking-Galar, Tangrowth**
	- If Regenerator: always 5 Points
	- If not Regenerator: always 4 Points
- **Tangela**
	- If Regenerator: starts at 5 Points; drops to 4 Points after 6 badges
	- If not Regenerator: always 3 Points
- **Corsola**
	- If Regenerator: starts at 5 Points; drops to 4 Points after 3 badges; ends at 3 Points after 6 badges
	- If not Regenerator: starts at 4 Points; drops to 3 Points after 2 badges; drops to 2 Points after 4 badges; ends at 1 Point after 5 badges
- **Audino**
	- If Regenerator: starts at 5 Points; drops to 4 Points after 3 badges; ends at 3 Points after 6 badges
	- If not Regenerator: starts at 4 Points; drops to 3 Points after 2 badges; ends at 2 Points after 4 badges
- **Solosis**
	- If Regenerator or Magic Guard: starts at 4 Points; drops to 3 Points after 3 badges; ends at 2 Points after 4 badges
	- If Overcoat: starts at 3 Points; drops to 2 Points after 3 badges; ends at 1 Point after 4 badges
- **Duosion**
	- If Regenerator or Magic Guard: starts at 4 Points; drops to 3 Points after 6 badges
	- If Overcoat: starts at 3 Points; drops to 2 Points after 6 badges
- **Reuniclus**
	- If Regenerator: starts at 5 Points; drops to 4 Points after 7 badges
	- If Magic Guard: always 4 Points
	- If Overcoat: always 3 Points
- **Foongus**
	- If Regenerator: starts at 4 Points; drops to 3 Points after 7 badges
	- If not Regenerator: starts at 3 Points; drops to 2 Points after 6 badges
- **Alomomola**
	- If Regenerator: starts at 6 Points; drops to 5 Points after 5 badges
	- If not Regenerator: starts at 5 Points; drops to 4 Points after 3 badges; ends at 3 Points after 6 badges
- **Mienfoo**
	- If Regenerator: starts at 4 Points; drops to 3 Points after 5 badges
	- If not Regenerator: starts at 3 Points; drops to 2 Points after 5 badges
- **Mienshao**
	- If Regenerator: always 4 Points
	- If not Regenerator: always 3 Points
- **Mareanie**
	- If Regenerator: starts at 6 Points; drops to 5 Points after 6 badges; ends at 4 Points after 8 badges
	- If not Regenerator: starts at 3 Points; drops to 2 Points after 6 badges
- **Amoonguss, Toxapex**
	- If Regenerator: always 6 Points
	- If not Regenerator: always 4 Points
- **Gossifleur**
	- If Regenerator or Cotton Down: starts at 6 Points; drops to 5 Points after 5 badges; ends at 4 Points after 8 badges
	- If Effect Spore: starts at 3 Points; drops to 2 Points after 4 badges
- **Eldegoss**
	- If Regenerator or Cotton Down: always 4 Points
	- If Effect Spore: always 3 Points
- **Hydrapple**
	- If Regenerator: always 6 Points
	- If not Regenerator: always 5 Points
- **Klawf**
	- If Regenerator: starts at 5 Points; drops to 4 Points after 6 badges
	- If Shell Armor: starts at 4 Points; drops to 3 Points after 7 badges
	- If Anger Shell: starts at 4 Points; drops to 3 Points after 5 badges
- **Cyclizar**
	- If Regenerator: starts at 6 Points; drops to 5 Points after 3 badges; ends at 4 Points after 6 badges
	- If not Regenerator: starts at 5 Points; drops to 4 Points after 3 badges; ends at 3 Points after 6 badges

### Huge Power and Pure Power

### Shell Armor and Battle Armor

### Speed Boost
- **Torchic**
	- If Speed Boost: starts at 5 Points; drops to 4 Points after 2 badges; drops to 3 Points after 3 badges; drops to 2 Points after 4 badges; ends at 1 Point after 7 badges
	- If not Speed Boost: starts at 3 Points; drops to 2 Points after 3 badges; ends at 1 Point after 4 badges
- **Combusken**
	- If Speed Boost: starts at 5 Points; drops to 4 Points after 5 badges
	- If not Speed Boost: starts at 4 Points; drops to 3 Points after 5 badges
- **Blaziken**
	- If Speed Boost: starts at 6 Points; drops to 5 Points after 5 badges
	- If not Speed Boost: starts at 4 Points; drops to 3 Points after 5 badges
- **Yanma**
	- If Speed Boost: starts at 4 Points; drops to 3 Points after 5 badges
	- If not Speed Boost: starts at 3 Points; drops to 2 Points after 5 badges
- **Carvanha**
	- If Speed Boost: starts at 4 Points; drops to 3 Points after 3 badges
	- If not Speed Boost: starts at 3 Points; drops to 2 Points after 3 badges
- **Venipede**
	- If Speed Boost: starts at 3 Points; drops to 2 Points after 2 badges; ends at 1 Point after 4 badges
	- If not Speed Boost: starts at 2 Points; drops to 1 Point after 2 badges
- **Whirlipede**
	- If Speed Boost: starts at 4 Points; drops to 3 Points after 4 badges
	- If not Speed Boost: starts at 3 Points; drops to 2 Points after 4 badges
- **Yanmega**
	- If Speed Boost: starts at 5 Points; drops to 4 Points after 6 badges
	- If not Speed Boost: starts at 4 Points; drops to 3 Points after 6 badges
- **Sharpedo**
	- If Speed Boost: always 4 Points
	- If not Speed Boost: always 3 Points
- **Scolipede**
	- If Speed Boost: starts at 5 Points; drops to 4 Points after 5 badges
	- If not Speed Boost: starts at 4 Points; drops to 3 Points after 5 badges
- **Flittle**
	- If Speed Boost: starts at 4 Points; drops to 3 Points after 3 badges; ends at 2 Points after 4 badges
	- If not Speed Boost: starts at 3 Points; drops to 2 Points after 3 badges; ends at 1 Point after 4 badges
- **Espathra**
	- If Speed Boost: starts at 5 Points; drops to 4 Points after 6 badges
	- If not Speed Boost: starts at 4 Points; drops to 3 Points after 5 badges

### Contrary

### Moxie

### Toxic Debris
- Glimmora
	- If Toxic Debris: always 6 Points
	- If not Toxic Debris: always 3 Points
- Glimmet
	- If Toxic Debris: always 5 Points
	- It not Toxic Debris: 3 points until 3 badges, then 2 points until 6 badges, and then 1 point

### Darmanitan Abilities
- Darmanitan-Galar
	- With Gorilla Tactics, always 6 Points
	- With Zen Mode, always 5 Points
- Darmanitan
	- With Sheer Force, always 5 Points
	- With Zen Mode, always 4 Points



## Always 6 Points

- **Kanto/Regionals**: Slowbro-Mega, Kangaskhan-Mega, Mega Charizard Y(**Note: this mega stone requires an additional battle point cost**)
- **Kanto Eviolite mons**: Chansey
- **Johto/Regionals**: Blissey
- **Hoenn/Regionals**: Shedinja, Salamence-Mega, Metagross-Mega
- **Sinnoh**: Lucario-Mega, Darkrai
- **Kalos/Regionals**: Aegislash, Goodra-Hisui
- **Alola**: Marshadow, Magearna, Melmetal, Pheromosa, Kartana, Blacephalon
- **Galar:** Dragapult, Urshifu-Single-Strike, Urshifu-Rapid-Strike
- **Paldea**: Palafin, Archaludon, Annihilape, Iron-Hands, Gouging-Fire, Raging-Bolt, Walking-Wake, Great-Tusk, Roaring-Moon, Iron-Valiant, Flutter-Mane, Iron-Bundle, Chi-Yu, Chien-Pao

---

## Always 5 Points

- **Kanto/Regionals**: Arcanine-Hisui, Snorlax, Dragonite
- **Kanto Megas**: Venusaur-Mega, Mega Charizard X, Beedrill-Mega, Pinsir-Mega, Gyarados-Mega, Aerodactyl-Mega, Alakazam-Mega, Gengar-Mega
- **Johto/Regionals:** Typhlosion-Hisui, Crobat, Scizor, Steelix
- **Johto Megas**: Steelix-Mega, Scizor-Mega, Houndoom-Mega, Tyranitar-Mega
- **Hoenn/Regionals**: Milotic, Salamence
- **Hoenn Megas**: Sceptile-Mega, Swampert-Mega, Blaziken-Mega, Latias-Mega, Latios-Mega, Medicham-Mega, Aggron-Mega, Mawile-Mega, Sharpedo-Mega, Sableye-Mega, Gardevoir-Mega
- **Sinnoh/Regionals**: Infernape, Garchomp, Togekiss
- **Sinnoh Megas**: Garchomp-Mega, Lopunny-Mega, Gallade-Mega
- **Unova/Regionals**: Excadrill, Ferrothorn, Volcarona
- **Kalos**: Greninja, Florges
- **Kalos Megas**: Diancie-Mega, Dragalge-Mega
- **Alola**: Primarina, Golisopod, Naganadel
- **Galar**: Rillaboom, Cinderace, Corviknight, Obstagoon
- **Hisui**: Ursaluna, Basculegion-M, Basculegion-F, Sneasler
- **Paldea**: Meowscarada, Skeledirge, Garganacl, Gholdengo, Kingambit, Baxcalibur, Ursaluna-Bloodmoon, Dipplin
---

## Always 4 Points

- **Kanto/ Regionals**: Venusaur, Charizard, Arcanine, Clefable, Alakazam, Marowak, Marowak-Alola, Muk-Alola, Cloyster, Gengar, Starmie, Gyarados, Vaporeon
- **Kanto Eviolite mons**: Scyther, Primeape, Magneton, Rhydon
- **Kanto Megas**: Blastoise-Mega, Pidgeot-Mega
- Johto/Regionals: Typhlosion, Azumarill, Jumpluff, Forretress, Espeon, Umbreon, Kingdra
- Johto Eviolite mons: Ursaring, Porygon2
- **Johto Megas**: Ampharos-Mega, Heracross-Mega
- Hoenn: Swampert, Swellow, Gardevoir, Slaking, Metagross, Medicham
- **Hoenn Megas**: Glalie-Mega, Banette-Mega, Absol-Mega, Manectric-Mega, Camerupt-Mega, Altaria-Mega
- **Sinnoh:** Torterra, Empoleon, Staraptor, Roserade, Bronzong, Lucario, Hippowdon, Drapion, Weavile, Magnezone, Rhyperior, Gliscor, Mamoswine, Gallade, Ambipom, Floatzel, Porygon-Z, Mismagius
- **Sinnoh Megas**: Abomasnow-Mega
- **Unova / Regionals**: Samurott, Samurott-Hisui, Conkeldurr, Whimsicott, Lilligant-Hisui, Krookodile, Zoroark, Zoroark-Hisui, Archeops, Escavalier, Chandelure, Haxorus, Mandibuzz, Hydreigon, Cinccino
- **Unova Eviolite mons**: Bisharp
- **Unova Megas**: Audino-Mega
- **Kalos/Regionals**: Chesnaught, Delphox, Diggersby, Talonflame, Sylveon, Goodra, Avalugg, Avalugg-Hisui, Noivern
- **Kalos/Regionals Eviolite Mons**: Sliggoo-Hisui
- **Alola**: Incineroar, Mudsdale, Araquanid, Salazzle, Silvally, Kommo-o
- **Galar**: Inteleon, Drednaw, Barraskewda, Coalossal, Hatterene, Grimmsnarl, Perrserker
- **Hisui**: Kleavor
- **Paldea**: Quaquaval, Bellibolt, Lokix, Pawmot, Maushold-Three, Maushold-Four, Dachsbun, Arboliva, Tinkaton, Armarouge, Ceruledge, Farigiraf, Clodsire

---

## Always 3 Points
- **Kanto / Regionals:**  Blastoise, Raticate, Raichu, Raichu-Alola, Sandslash, Nidoqueen, Wigglytuff, Vileplume, Persian-Alola, Dugtrio, Poliwrath, Machamp, Tentacruel, Golem, Golem-Alola, Muk, Electrode-Hisui, Kingler, Dodrio, Exeggutor, Exeggutor-Alola, Hitmonlee, Hitmonchan, Weezing, Weezing-Galar, Jynx, Mr-Mime, Jolteon, Rapidash, Rapidash-Galar
- **Kanto Eviolite**: Golbat, Dragonair, Graveler, Graveler-Alola, Machoke, Magmar, Electabuzz, Mr-Mime-Galar
    
- **Johto / Regionals:**  Meganium, Lanturn, Feraligatr, Ampharos, Bellossom, Sudowoodo, Wobbuffet, Mantine, Houndoom, Donphan, Hitmontop
- **Johto / Regionals Eviolite:** Gligar, Pupitar, Sneasel, Sneasel-Hisui, Qwilfish-Hisui, Togetic, Skiploom, Corsola-Galar, Girafarig
    
- **Hoenn / Regionals:**  Sceptile, Ludicolo, Breloom, Hariyama, Ninjask, Manectric, Grumpig, Flygon, Crawdaunt, Walrein, Gorebyss
- **Hoenn Eviolite Mons**: Metang, Shelgon, Lairon, Vigoroth, Dusclops
    
- **Sinnoh / Regionals:**  Luxray, Bastiodon, Wormadam-Trash, Gastrodon, Gastrodon-East, Drifblim, Toxicroak, Lickilicky, Electivire, Magmortar, Dusknoir, Probopass, Froslass
- **Sinnoh Eviolite Mons:** Munchlax, Gabite
    
- **Unova / Regionals:**  Serperior, Emboar, Stoutland, Musharna, Unfezant, Zebstrika, Seismitoad, Lilligant, Cofagrigus, Carracosta, Sawsbuck, Jellicent, Gothitelle, Galvantula, Klinklang, Accelgor, Golurk, Braviary, Braviary-Hisui
- **Unova Eviolite Mons:** Zweilous, Ferroseed, Vullaby, Boldore, Gurdurr, Cottonee
    
- **Kalos / Regionals:**  Vivillon, Pyroar, Gogoat, Pangoro, Meowstic, Meowstic-F, Tyrantrum, Aromatisse, Slurpuff, Barbaracle, Dragalge, Heliolisk, Trevenant
- **Kalos Eviolite Mons**: Doublade, Sliggoo, Floette
- **Alola / Regionals**: Decidueye-Hisui, Decidueye, Vikavolt, Ribombee, Lycanroc-Dusk, Lycanroc-Midday, Shiinotic, Bewear, Tsareena, Palossand
- **Alola Eviolite Mons**: Hakamo-o, Wimpod, Type-Null
- **Galar / Regionals**: Greedent, Orbeetle, Dubwool, Boltund, Appletun, Sandaconda, Grapploct, Centiskorch, Cursola, Toxtricity-Amped, Toxtricity-Low-Key, Sirfetch’d, Runerigus, Copperajah, Alcremie, Frosmoth, Mr-Rime
- **Galar Eviolite Mons**: Duraludon, Drakloak, Linoone-Galar
- **Hisui**: Overqwil
- **Paldea**: Oinkologne-F, Oinkologne-M, Toedscruel, Mabosstiff, Kilowattrel, Revavroom, Houndstone, Dudunsparce, Cetitan, Sinistcha, Brambleghast
- **Paldea Eviolite Mons**: Arctibax, Tinkatuff, Naclstack

## Ends at 5 Points
Note: the legendaries / mythicals / ultra beasts / paradoxes listed here are all obtained post-badge-8, so the pointing before then is a failsafe for Debug play.

- **Starts at 6 points; ends at 5 points after 7 badges**: Zapdos, Latias, Latios, Heatran, Manaphy, Shaymin-Sky, Terrakion, Tornadus-Therian, Landorus-Incarnate, Landorus-Therian, Genesect, Zygarde-50 (Aura Break), Tapu-Koko, Tapu-Fini, Tapu-Lele, Nihilego, Buzzwole, Celesteela, Zeraora, Enamorus, Iron-Moth, Ting-Lu, Iron-Boulder, Iron-Crown, Pecharunt, Ogerpon, Ogerpon-Cornerstone, Ogerpon-Hearthflame, Ogerpon-Wellspring
- **Starts at 6 points; ends at 5 points after 6 badges**: Hawlucha, Dondozo
- **Starts at 6 points; ends at 5 points after 5 badges**: Skarmory, Mimikyu, Dracovish

## Ends at 4 Points
- **Starts at 6 points; drops to 5 points after 6 badges; ends at 4 points after 8 badges**: Articuno-Galar, Zapdos-Galar, Moltres-Galar, Moltres, Mew, Raikou, Entei, Suicune, Celebi, Registeel, Jirachi, Cresselia, Shaymin, Victini, Cobalion, Tornadus, Keldeo, Meloetta, Meloetta-Pirouette, Diancie, Hoopa, Volcanion, Tapu-Bulu, Xurkitree, Stakataka, Necrozma, Glastrier, Zarude, Regieleki, Regidrago, Enamorus-Therian, Wo-Chien, Brute-Bonnet, Scream-Tail, Sandy-Shocks, Iron-Treads, Iron-Jugulis, Iron-Thorns, Slither-Wing, Terapagos, Iron-Leaves, Fezandipiti, Munkidori, Okidogi, Azelf
- **Starts at 6 points; drops to 5 points after 3 badges; ends at 4 points after 6 badges**: Tauros, Tauros-Paldea-Aqua, Tauros-Paldea-Blaze, Tauros-Paldea-Combat, Lapras, Aerodactyl, Heracross, Rotom-Wash, Dracozolt, Flamigo, Sawk, Durant, Zangoose
- **Starts at 5 points; ends at 4 points after 5 badges**: Klefki, Togedemaru, Eiscue, Indeedee-F, Indeedee-M, Falinks, Orthworm

## Ends at 3 Points
- **Starts at 6 points; ends at 3 points after 8 badges**: Magearna-Original
- **Starts at 6 points; drops to 5 points after 6 badges; ends at 3 points after 8 badges**: Thundurus, Thundurus-Therian, Spectrier, Deoxys-Normal, Deoxys-Attack, Deoxys-Speed, Keldeo-Resolute, Genesect-Douse, Genesect-Shock, Genesect-Burn, Genesect-Chill, Zygarde-50-Power-Construct, Hoopa-Unbound, Zarude-Dada
- **Starts at 6 points; drops to 5 points after 4 badges; drops to 4 points after 6 badges; ends at 3 points after 8 badges**: Articuno, Regice, Regirock, Deoxys-Defense, Mesprit, Uxie, Regigigas, Virizion, Zygarde-10 (Aura Break), Zygarde-10-Power-Construct, Guzzlord, Calyrex
- **Starts at 6 points; drops to 5 points after 3 badges; drops to 4 points after 5 badges; ends at 3 points after 7 badges**: Kangaskhan, Pinsir, Miltank, Throh, Passimian, Rotom-Heat, Rotom-Fan, Rotom-Mow
- **Starts at 5 points; drops to 4 points after 5 badges; ends at 3 points after 7 badges**: Wishiwashi, Wishiwashi-School
- **Starts at 5 points; drops to 4 points after 3 badges; ends at 3 points after 6 badges**: Relicanth, Spiritomb, Sigilyph, Furfrou (all trims), Minior (all colors and cores), Turtonator, Drampa, Stonjourner, Arctovish, Arctozolt, Rotom, Comfey, Bruxish, Komala, Bombirdier, Tatsugiri-Curly, Tatsugiri-Droopy, Tatsugiri-Stretchy
-  **Starts at 4 points but drops to 3 points after 8 badges**: Crustle, Armaldo, Kabutops, Omastar, Nidoking
-  **Starts at 4 points but drops to 3 points after 7 badges**: Aggron, Dugtrio-Alola
- **Starts at 4 points but drops to 3 points after 5 badges**: Ivysaur, Marshtomp, Grotle, Monferno, Frogadier, Raboot, Thwackey, Floragato, Kadabra, Haunter
- **Starts at 4 points; ends at 3 points after 4 badges**: Farfetch’d, Shuckle, Smeargle, Kecleon, Basculin-Blue-Striped, Stunfisk, Stunfisk-Galar, Carbink, Oricorio-Pom-Pom, Oricorio-Baile, Oricorio-Pau, Oricorio-Sensu, Pyukumuku, Morpeko, Pincurchin, Squawkabilly (all colors), Veluza
- **Starts at 4 points; ends at 3 points after 1 badge**: Unown (B–Z, ! and ?)

## Ends at 2 Points
- **Starts at 5 points; drops to 4 points after 3 badges; drops to 3 points after 5 badges; ends at 2 points after 6 badges**: Druddigon, Bouffalant, Rotom-Frost, Dhelmise, Absol
- **Starts at 5 points; drops to 4 points after 2 badges; drops to 3 points after 3 badges; ends at 2 points after 6 badges**: Cryogonal
- **Starts at 4 points; drops to 3 points after 2 badges; ends at 2 points after 5 badges**:
	- Fully-Evolved: Dedenne, Oranguru, Heatmor
	- Not-Fully-Evolved: Quilava
- **Starts at 4 points; drops to 3 points after 2 badges; ends at 2 points after 4 badges**:
	- Fully-Evolved: Butterfree, Dustox, Sableye, Mawile, Volbeat, Illumise, Solrock, Lunatone, Tropius, Basculin-Red-Striped, Maractus, Emolga, Cramorant, Ditto
	- Not-Fully-Evolved: Trumbeak, Staravia, Lombre, Nuzleaf, Flaaffy, Luxio
- **Starts at 3 points and then drops to 2 points after 6 badges**: 
	- Fully Evolved: Claydol, Eelektross
	- Not-Fully-Evolved: Vibrava
- **Starts at 3 points and then drops to 2 points after 5 badges**: 
	- Fully-Evolved: Swalot, Camerupt, Altaria, Rampardos, Wormadam-Sandy, Leafeon, Scrafty, Garbodor, Beheeyem, Beartic, Stantler, Wyrdeer, Clawitzer, Gourgeist, Lycanroc-Midnight, Lurantis, Grafaiai, Scovillain
	- Not-Fully-Evolved: Charmeleon, Wartortle, Bayleef, Croconaw, Grovyle, Prinplup, Servine, Pignite, Dewott, Quilladin, Braixen, Dartrix, Torracat, Brionne, Drizzile, Crocalor, Quaxwell, Larvesta, Rufflet, Corvisquire, Carkol, Poliwhirl, Palpitoad, Mudbray, Hippopotas, Dwebble, Koffing, Vanillish, Dolliv, Grimer, Grimer-Alola, Trubbish, Silicobra, Croagunk, Tirtouga, Archen, Lileep, Bergmite, Klink, Fraxure, Scraggy, Eelektrik, Binacle, Tyrunt, Ponyta, Ponyta-Galar, Omanyte, Kabuto, Anorith, Skorupi, Frillish, Varoom, Lampent, Rhyhorn, Sandygast, Golett, Skrelp, Pawniard, Pikachu, Exeggcute, Voltorb-Hisui, Clefairy, Staryu, Roselia, Misdreavus, Cetoddle, Shelmet, Phantump, Lickitung, Aipom, Dunsparce
- **Starts at 3 points and then drops to 2 points after 4 badges**: 
	- Persian, Hypno, Weepinbell, Victreebel, Fearow, Arbok, Sandslash-Alola, Venomoth, Dewgong, Electrode, Flareon, Noctowl, Xatu, Granbull, Octillery, Masquerain, Cacturne, Whiscash, Chimecho, Huntail, Vespiquen, Cherrim, Lopunny, Honchkrow, Purugly, Skuntank, Glaceon, Liepard, Simisage, Simisear, Simipour, Leavanny, Swanna, Raticate-Alola, Malamar, Toucannon, Gumshoos, Crabominable, Thievul, Flapple, Wugtrio, Rabsca
	- Not-Fully-Evolved: Charjabug, Swadloon, Krokorok, Seadra, Sealeo, Gloom, Dewpider, Chewtle, Stufful, Meowth-Galar, Krabby, Cubone, Drifloon, Tranquill, Hattrem, Morgrem, Piloswine, Bronzor
- **Starts at 3 points and then drops to 2 points after 3 badges**: Pidgeotto, Fletchinder, Loudred, Wailmer, Honedge, Growlithe, Growlithe-Hisui, Onix, Nosepass, Shieldon, Houndour, Kirlia, Gothorita, Drilbur, Darumaka, Darumaka-Galar, Nidorino, Nidorina, Herdier, Steenee, Pawmo, Buizel, Arrokuda
- **Always 2 points**: Golduck, Pidgeot, Exploud, Wailord, Cradily, Finizen

## Ends at 1 Point
- **Starts at 4 points; drops to 3 points after 2 badges; drops to 2 points after 4 badges; ends at 1 point after 5 badges**: Qwilfish, Plusle, Minun, Seviper, Castform, Pachirisu, Chatot, Carnivine, Phione
- **Starts at 4 points; drops to 3 points after 1 badge; drops to 2 points after 4 badges; ends at 1 point after 5 badges**: Delibird, Spinda, Luvdisc, Unown (A)
- **Starts at 4 points; drops to 3 points after 2 badge; drops to 2 points after 3 badges; ends at 1 point after 5 badges**: Beedrill, Furret, Beautifly, Bibarel, Kricketune, Spidops
- **Starts at 4 points; drops to 3 points after 2 badges; drops to 2 points after 3 badges; ends at 1 point after 4 badges:** Bulbasaur, Mudkip, Turtwig, Froakie, Scorbunny, Grookey, Sprigatito
- **Starts at 3 points; drops to 2 points after 4 badges; ends at 1 point after 5 badges**: 
	- Fully-Evolved: Parasect, Seaking, Ledian, Ariados, Sunflora, Magcargo, Mightyena, Linoone, Delcatty, Banette, Wormadam-Plant, Mothim, Lumineon, Swoobat, Watchog
	- Not-Fully-Evolved: Trapinch, Swablu, Litleo, Joltik, Axew, Litwick, Vanillite, Clamperl, Spritzee, Swirlix, Milcery, Porygon, Minccino
- **Starts at 3 points; drops to 2 points after 3 badges; ends at 1 point after 4 badges**: 
	- Not Fully-Evolved: Numel, Barboach, Baltoy, Buneary, Murkrow, Ducklett, Cubchoo, Elgyem, Inkay, Clauncher, Pumpkaboo, Crabrawler, Rockruff, Fomantis, Applin, Mime Jr., Wiglett, Capsakid, Rellor, Bramblin, Happiny, Dratini, Larvitar, Bagon, Gible, Deino, Goomy, Jangmo-o, Dreepy, Frigibax, Riolu, Charmander, Squirtle, Chikorita, Cyndaquil, Totodile, Treecko, Piplup, Chimchar, Snivy, Tepig, Oshawott, Fennekin, Chespin, Rowlet, Litten, Popplio, Sobble, Fuecoco, Quaxly, Abra, Gastly, Meditite, Shuppet, Duskull, Geodude, Geodude-Alola, Aron, Elekid, Magby, Smoochum, Bonsly, Budew, Nacli, Tinkatink, Roggenrola, Machop, Timburr, Fidough, Chinchou, Blitzle, Meowth, Meowth-Alola, Sizzlipede, Shroodle, Sandile, Tentacool, Toedscool, Magnemite, Voltorb, Teddiursa, Corphish, Cranidos, Shellos-East, Shellos-West, Zorua, Zorua-Hisui, Maschiff, Greavard, Venonat, Doduo, Pineco, Horsea, Skiddo, Pancham, Hatenna, Impidimp, Salandit, Seel, Stunky, Yamask, Yamask-Galar, Deerling, Cufant, Slugma, Glameow, Charcadet, Sinistea-Phony, Sinistea-Antique, Poltchageist-Artisan, Poltchageist-Counterfeit, Eevee, Pansear, Shellder, Panpour, Pansage, Tadbulb, Jigglypuff, Munna, Petilil, Helioptile, Snorunt, Karrablast, Clobbopus
- **Starts at 3 points; drops to 2 points after 2 badges; ends at 1 point after 3 badges**: 
	- Not Fully Evolved: Pidgey, Hoothoot, Taillow, Starly, Pidove, Fletchling, Pikipek, Rookidee, Wattrel, Lotad, Seedot, Sentret, Bidoof, Lillipup, Patrat, Yungoos, Mareep, Shinx, Wynaut, Nidoran-M, Nidoran-F, Marill, Surskit, Poliwag, Wingull, Poochyena, Nickit, Hoppip, Oddish, Bellsprout, Rolycoly, Pawmi, Ekans, Gulpin, Sandshrew, Sandshrew-Alola, Flabébé, Rattata, Rattata-Alola, Zigzagoon, Zigzagoon-Galar, Skwovet, Wooloo, Whismur, Lechonk, Nymble, Nincada, Spearow, Natu, Wooper, Wooper-Paldea, Remoraid, Makuhita, Snubbull, Shroomish, Paras, Morelull, Cherubi, Phanpy, Espurr, Cutiefly, Yamper, Tandemaus, Smoliv, Diglett, Diglett-Alola, Electrike, Finneon, Spoink, Cacnea, Spheal, Goldeen, Swinub
- **Starts at 2 points and drops to 1 points after 6 badges**: Glalie
- **Starts at 2 points and drops to 1 point after 3 badges**: 
	- Not Fully Evolved: Beldum, Psyduck, Drowzee, Feebas, Ralts, Toxel, Slakoth, Tyrogue, Skitty, Tynamo
- **Starts at 2 points and drops to 1 point after 2 badges**: 
	- Note Fully Evolved: Zubat, Woobat, Noibat, Togepi, Igglybuff, Pichu, Azurill, Cleffa, Sunkern, Sewaddle, Snom, Chingling
- **Starts at 2 points and drops to 1 point after 1 badge**: 
	- Note Fully Evolved: Metapod, Kakuna, Ledyba, Spinarak, Silcoon, Cascoon, Combee, Burmy, Burmy-Sandy, Burmy-Trash, Spewpa, Grubbin, Dottler, Tarountula, Bounsweet
- **Always 1 point**: 
	- Not Fully Evolved: Magikarp, Caterpie, Weedle, Wurmple, Kricketot, Scatterbug, Blipbug
