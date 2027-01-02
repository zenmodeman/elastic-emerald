# Elastic Emerald custom feature reference

This reference describes current functional features and player-visible rules. Keep descriptions concise. Repair records belong in the [change history](change-history.md); implementation and maintenance details belong in the [repository skills](../SKILL.md). Restoring expected behavior does not create a new feature entry.

## Run modes and progression

Players choose Restricted, Resource, EV, Monotype, Tiered, and curated Tera options early in the game. These choices affect encounters, gifts, shops, move services, evolutions, and party eligibility. Monotype and Tiered modes are mutually exclusive.

Level caps follow progression, including rival and Champion milestones. The Pokémon Center helper shows the recommended level for current progress even when caps are disabled. EV Mode uses progression-based per-stat and total EV limits and allows EV redistribution through the Summary Screen. On the EV page, Start opens the editor. A or Start saves a valid spread and B cancels.

## Monotype

Wild encounters, gifts, evolutions, and Tera eligibility support the chosen type. Exceptions allow Pokemon that can evolve into a compatible type, with suitable genders for split evolutions. Mono Ghost Nincada evolves directly into Shedinja at level 20, or level 40 in Restricted Mode. Other teams get Ninjask at level 20. Restricted Mode prevents the extra Shedinja and preserves the Poké Ball. The Pokédex shows only routes available in the current mode. Flying and Poison teams receive the appropriate Wurmple evolution.

Starting PC storage includes 12 of each resist berry covering a weakness of the selected type. Terastallization must preserve the chosen type or use Stellar. The player can Mega Evolve only into a form with the chosen type. Opponents and partner trainers are exempt.

See [encounter notes](../../manage-elastic-emerald-encounters/SKILL.md) and the [gameplay reference](../../../docs/gameplay/README.md).

## Tier Points

Tiered Mode limits the party's total cost. Costs depend on species, ability and current badges. Standalone Pokémon can cost more early in the game regardless of when they were acquired. Captures, gifts, hatches, evolutions, PC transfers, and ability changes respect that budget; excess Pokemon are boxed or the change is blocked as appropriate. The Summary Screen displays Tier Points. Select on the Pokédex Stats screen shows ordinary Tier Points by ability slot and badge count for the displayed form, highlighting the current badge count.

MaxTierPoints uses the current cost as a floor and checks all abilities of terminal evolutions and their Megas compatible with the selected mode. Mono Normal Fletchling is terminal. Nincada counts Shedinja only when the mode permits its direct or split evolution.

See [Tier Points](../../../docs/gameplay/tier-points.md) for costs and eligibility rules.

## Restricted Mode

Restricted Mode limits battle items, evolution and ability changes, stat-boosting abilities, and Terastallization. Trainer battles enforce a held-item clause. Restricted Mode blocks Box Link in the Elite Four and Champion rooms and all five connecting halls. Baton Pass fails for the player with any positive stage in Attack, Defense, Special Attack, Special Defense, or Speed, or more than two positive Evasion stages. Accuracy and stat drops do not count.

The player cannot use the Bag in trainer battles. Salamencite and Pinsirite cannot trigger Mega Evolution for a player's Pokémon with active Moxie and positive Attack stages.

Restricted Mode gates only Ability Patches that grant Hidden Abilities. Pincurchin and both Indeedee forms require badge seven. The Wingull, Vulpix (both regions), Grookey, and Mareanie lines, Poliwag, Poliwhirl, Politoed, and Torkoal require badge eight. Reverse patches remain subject to the usual Tier Point check.

With active Battle Armor or Shell Armor, the player cannot select Reflect, Light Screen, Acupressure, or moves that guarantee a Defense or Special Defense boost for the user. Chance-based boosts on attacks remain legal.

Toxic Spikes consume one layer after poisoning an AI-controlled switch-in, even if the poison is immediately cured. This means if 2 Toxic Spikes are setup, it will amount to one Badly poison and one regular poison before expiring.

For the player's own Pokémon, an incoming hit cannot trigger an ability boost to Attack or Special Attack when the affected stat is already at +2 or higher. This covers Justified, Thermal Exchange, Astral Charge, Berserk, Lightning Rod, Storm Drain, Sap Sipper, and Wind Rider. Wind Rider also checks Attack when Tailwind starts or the ability activates under an existing Tailwind. Anger Point remains exempt and maximizes Attack on a critical hit. Anger Shell skips all changes if either offensive stat is already at +2 or higher. Eligible boosts retain their full amount. Immunity, redirection, defensive boosts, Speed boosts, and other non-hit triggers remain unchanged.

Player Defiant and Competitive boosts are capped at two positive stages. Moxie-family abilities cannot add another boost once the relevant stat is positive. Mirror Herb copies only boosts directly given to its target by Swagger, Flatter, Spicy Extract, or Decorate. Opponent abilities retain their ordinary behavior.

The Pokédex shows additional evolution level requirements only in Restricted Mode. Moon Stone use on Nidorina and Nidorino requires level 30. King's Rock use on Slowpoke and Linking Cord use on Kadabra, Graveler, Machoke, and Haunter require level 32. These minimums apply only to the item method. The party menu shows a matching item as Not Ready below its minimum.

Wild Chansey in all modes, including DexNav searches, holds Lucky Punch (95%) or Lucky Egg (5%). A Compound Eyes or Super Luck lead raises the Lucky Egg chance to 20%.

Happiny's evolution into Chansey awards a held Lucky Punch when the held-item slot is empty, before evolution moves are offered. Until badge eight in Restricted Mode, Chansey holding Lucky Punch or Lucky Egg accepts only a swap for the other item. Chansey requires both level 60 and sufficient friendship to evolve into Blissey in Restricted Mode.


## Bag pockets

The TM/HM pocket holds 173 distinct machine stacks. The catalog supports TM01 through TM170. The 80 active TMs include Cut, Flash, and Rock Smash. No HMs remain. The Items pocket holds 250 stacks and the Key Items pocket holds 60 stacks. The Medicine pocket holds 50 stacks. It stores recovery items, vitamins, PP Up and PP Max, EV feathers and mochi, nature mints, and level-up candies. The Mega Stones pocket holds 100 stacks.

## Resource Mode
Resource Mode makes TMs, consumable held items, and move-service points finite. Normal held-item activations spend the item; Knock Off, Fling, and theft cause temporary removal. Thief and Covet cannot steal wild held items in Resource Mode; their damage still applies. Other transfers of wild consumables to the player remain blocked, while immediate berry consumption and other non-consumable transfers remain available. In trainer battles, Thief and Covet temporarily give the stolen item to the user and restore its original held item after battle in either mode.

Pickup and Honey Gather each allow three generated items into the Bag across the whole team. Honey Gather can still produce Honey for its holder after the limit. Restricted Mode automatically spends an available use when storing a duplicate and discards it when exhausted.

## Trainer healing and battle-end status

Route bosses and selected accomplished trainer classes heal the player's party before battle. Other selected classes cure status with medicine appropriate to their theme. Full healing takes precedence when paired trainers offer different services; facilities retain their own rules.

After ordinary battles, sleeping Pokemon receive a fresh two-to-four-turn sleep duration. Running from trainer battles remains disabled.

See [trainer rules](../../../docs/gameplay/trainers.md).

## Terastallization

Tera types can use curated species choices or random assignment. Compatible random types and Stellar can take precedence in Monotype runs. Tera Orb charging is free.

Restricted Mode bans Terastallization at four or more current Tier Points. The party Pokémon's Tier Points determine eligibility even if its ability changes in battle. Trainer AI accounts for player eligibility when making Tera decisions.

See [curated Tera types](../../../docs/gameplay/curated-tera-type-distribution.md).

## Move services

Pokemon Centers provide move tutoring, and the party menu provides direct level-up move relearning. Restricted Mode withholds selected Center lessons through the eight-badge League pool. Oldale's Tech House offers additional tutors, including alternate niche abilities.

Resource Mode starts with three tutor and relearner points, or five for Monotype teams. Badges award further points, with extra support for depleted balances. When points run out, free tutoring requires the current Pokemon and its reachable evolutions to stay at one Tier Point or less; relearning uses a two-point threshold. Beedrill is exempt from both limits.

## Significant Move Changes

Egg Bomb has one additional critical-hit stage and a 50% chance to lower the target's Defense by one stage. This is designed to work alongside Lucky Punch and Serene Grace on Chansey.

Numerous moves have increased accuracy to 100%. Barrage and Fury Swipes have 20 power, and Octazooka has 85 power.

## Custom moves and effects

- Overwhelm Beam is a 120-power, 80%-accuracy Special Normal attack with 10 PP and an Insomnia ability-replacement secondary effect.
- Plusle and Minun learn Cheer at level 1. One Cheer per side boosts other party members’ damage by 9/8 until the setter faints. Switching and Court Change preserve ownership.
- Wigglytuff learns Sleep Pact on evolution and Whiscash learns it at level 34. It attempts Yawn and then Rest, including at full HP or against a blocked target.
- Psycho Burst is a 120-power special Psychic attack with 100% accuracy and 5 PP. A hit lowers the user’s Special Attack and Special Defense by one stage each. Contrary reverses both changes.
- Both regional forms of Darmanitan learn Psych Guard at level 1. If the foe is affected, it averages the user’s Attack, the foe’s Attack and the foe’s Special Attack each separately with the user’s unchanged Special Attack. It independently spends half the user’s maximum HP for a decoy of that size, rounded down and capped at 255 HP.
- Chi Strike is a 95-power physical Fighting contact move with 100% accuracy and 10 PP. Each hit raises the user’s and its ally’s critical-hit stages by one, sharing G-Max Chi Strike’s three-stage cap.
- Cold Snap is an 85%-accurate Ice status move with 15 PP. Alolan Vulpix learns it at level 25 and Alolan Ninetales at level 1. Chill cures and prevents burns, halves special damage dealt and doubles secondary freeze odds until switching out. Thawing leaves Chill intact. Sun prevents new applications of Chill. Existing Chill remains active in sun. Ice types, Magma Armor and Safeguard protect against application.
- Mesmerize is an ascended version of Hypnosis, as a semi-signature move for Hypno and Malamar. It's fully accurate but has -1 priority.
- Drain Douse and Metal Rush add custom battle effects.
- Big Root increases drain recovery by 40%; Water Veil doubles Aqua Ring's final recovery.
- Refresh cures all major status conditions, including those that ordinarily prevent movement.
- Stockpile and Swallow have improved healing and Gluttony synergy.
- Life Dew heals one third without an ally and one quarter per recipient with a doubles partner.
- Mud Sport and Water Sport have increased priority and additional status protection.
- Foresight, Odor Sleuth, and Laser Focus raise Accuracy and permit repeated use.
- Razor Wind fires immediately under Tailwind; Lucky Chant has adjusted duration and priority.
- Snore and Bounce have species-specific bonuses. Other moves receive balance changes to power, accuracy, healing, or secondary effects.

## Custom abilities

- Boxer’s Guard is a new Hitmonchan custom ability (replacing Keen Eye). For each punching move and Punching Gloves, it gains a 1.1x Defense boost, upto 1.5x (the boost is calculated like Fur Coat).

- Unown forms guarantee three perfect IVs on random generation: A–F each fix one stat in display order and randomize two others; G–Z cover all twenty fixed triples; question mark picks any triple; exclamation mark picks one offensive, one defensive, and one HP/Speed stat. Other IVs can naturally roll 31.
- Hidden Power has 60 base power and only Unown (all forms) can use it. Unown receives a damage multiplier of `(Sp. Atk + Attack / 4) / Sp. Atk`, using its stats before battle stages and item/ability multipliers. After switching and target redirection, it chooses the strongest ordinary type using type matchups, explicitly revealed abilities, weather, terrain, STAB, known opposing items, and the user’s held type boosters or Gems. Equally valued best types are chosen uniformly at random when the move is used. Its type is announced before Proactive Color Change.
- Proactive Color Change changes the target's type before immunity checks, including for status moves. Struggle, matching types, and None/Mystery/Stellar types do not trigger it.
- Astral Charge boosts Special Attack when hit by Fairy or Psychic attacks; Mystic boosts Psychic damage by 50%; Dominate uses Download's defensive comparison.
- Dedicated extends field and protection effects. Merry provides Delibird with gifting and battle bonuses. Covered provides Shield Dust-style protection; Solar Core benefits from sun.
- Anticipation reduces damage from super-effective threats on initial switch-in.
- Illuminate, Cute Charm, and Frisk support illuminating, enticing, and item-interacting move categories. Frisk makes item-oriented moves bypass accuracy checks.
- Damp heals in Rain or Water Sport. Limber prevents Speed reductions, and Inner Focus preserves Focus Punch. Losing focus counts as a flinch and triggers Steadfast once.
- Big Pecks protects screens and positive Defense stages from critical-hit and Chip Away bypasses.
- Truant improves Slack Off healing and interacts with failed-action effects. Honey Gather and Suction Cups provide additional item and overworld benefits.

## Battle AI

Trainer AI compares damage, residual effects, resist berries, priority, hazards, weather, and recovery when choosing moves and switches. In singles it can anticipate player Tera types and known Mega Stone evolutions when choosing attacks or escaping a fast knockout. It knows player held items, coordinates doubles targeting and Speed control, and uses Tera for knockouts or survival.

Hidden attack damage estimates include eligible known Mega Stone types and conditional Archaludon Electro Shot without revealing move effects. Fast-KO escapes require 80% HP or full Regenerator healing and a survivable replacement; full-value Regenerator can escape after commitment. Sucker Punch status caution follows its recent use and observed opposing moves.

Singles immunity-switch prediction becomes available after at least five voluntary player switches during the current opponent's stint. It considers revealed reserve Pokemon and favors frequently used immunity candidates. Forced switches do not contribute.

See the [AI behavior summary](../../modify-elastic-emerald-ai-logic/references/behavior-summary.md) for individual decision rules.

## Maps, trainers, and story

Custom areas and events include Petalburg Grove, Oldale Ruins, Sandfront, Rustboro Grass, Dewford Garden, the Trainer School, Tech House, and expanded early routes and Granite Cave. Trainer parties, rivals, bosses, shops, gifts, and progression gates reflect the selected modes.

Route 109's Cassia requires defeating the beach and Seashore House trainers, heals the party, and offers mode-dependent Power Herb rewards. Her encounter closes after badge three only in Restricted Mode. Rival 110 completion raises beach trainer levels by three. Edmond awards mode-dependent Water Gems after a paired battle.

In singles and doubles, a Pokémon earns Triumph Points after a first-time trainer victory if it directly KOs an opponent no more than five levels below it. Each qualifying Pokémon earns one point per victory, or two if any qualifying KO exceeds the opponent level threshold while the Pokémon's current Triumph total is below the corresponding threshold. The level and Triumph pairs are (35, 4), (40, 8), (45, 12), (50, 16), and (55, 20). The cap is 30 and thus reaching it from zero takes at least 20 qualifying victories. Rematches and special battle formats remain ineligible. Reaching 30 points awards the Effort Ribbon if the Pokémon lacks it. The ribbon ceremony follows evolution and move learning. Showing a ribbon holder in Slateport earns one Ability Patch per save. Claiming the IV reward preserves the ribbon. At 30 points, the Pokémon Center helper maximizes up to 7 minus the Pokémon’s Max Tier Points in distinct, randomly chosen imperfect IVs. A successful claim marks the reward as claimed permanently. A Pokémon with six perfect IVs keeps its points.

The Trainer School includes an AI-versus-AI demonstration and a one-time, Monotype-aware egg gift. The standard egg pool rolls Igglybuff, Toxel, Smoochum, or Bonsly with equal odds. Mono Rock receives Bonsly, and Mono Flying receives Gligar. 

Petalburg Grove's Birch scene is limited to the period until beating Brawly. 

Flannery's diagonal fog is visual and does not introduce Misty Terrain.

The Dewford Old Man gift has been altered to now give one of four Pokemon instead of just Delibird (Delibird, Cherubi, Audino, Pachirisu.) They no longer use the custom IVs approach and have 3 random perfect IVs as is standard for gifts.

See [NPC and trainer notes](../../modify-elastic-emerald-npcs/SKILL.md) and [trainer rules](../../../docs/gameplay/trainers.md).

## Overworld and quality of life

At the battle command menu, SELECT opens read-only battle information after the player obtains the Pokédex. Debug Mode makes the full battle debug menu available even before obtaining the Pokédex. Both menus offer Player Dmg and AI Dmg. AI Dmg groups player ability options by their effect on damage ranges and keeps AI scores on a separate debug-only page.

For playtesting, Set Flag XYZ… toggles `FLAG_CLEAR_CAUGHT_ON_RELEASE` (0049, 0x31). When enabled, a successful PC release clears the species’ National Dex caught bit even if another copy remains. Seen status is preserved.

MenuFly, designated HM users, HM deletion, party nicknaming, Box Link, and Pokedex Plus extend navigation and menus. Oldale's Corviknight caller grants MenuFly. Early Fly travel from Route 109 preserves access to Briney's boat.

The in-game clock supports time advancement, including eight-hour Pokemon Center rests. Egg hatching is faster and supports automatic boxing. Ordinary scripted gifts with unspecified IVs receive at least three perfect IVs.

Split EXP becomes more generous with badges. With two participants, each receives 50%, 62.5%, 75%, 87.5%, and 100% at zero, two, four, six, and eight badges. A sole participant receives full EXP.

A Dragon-type lead with an Effort Ribbon and Draco Meteor compatibility rolls independently every 256 steps starting at level 50 by default, or above its species threshold when configured. A successful 50% roll waits behind any pending item. Declining or canceling replacement allows future rolls. Learning Draco Meteor this way permanently adds it to that Pokémon’s level-one relearner pool whenever forgotten.

An eligible lead has a 50% chance every 256 steps to have a gift ready. Talking to the follower selects the item. A full Bag leaves the gift pending for a fresh roll on the next interaction. Shuckle needs no Triumph Points. The other eligible species need 20. Resource Mode shares one limit across all rewards and finders in each pool. Heatmor and Flapple have independent allowances even when both find Salac Berries. See the [item acquisition skill](../../manage-elastic-emerald-item-acquisition/SKILL.md#ability-items-and-follower-gifts).

Fishing uses shorter rounds. The Old, Good, and Super Rods have base bite rates of 85%, 90%, and 95% and reel timeouts of 90, 84, and 78 frames respectively. When the selected rod has no eligible Monotype catch, fishing reports this unless Suction Cups finds an item. Suction Cups can award Bottle Caps after failed bites, with badge and Resource Mode restrictions. Berry yields have increased minimums and selected individual adjustments.

The Summary Screen includes IV/EV information and a Details page for Tier Points, Triumphs, and Tera Type.

## Species, learnsets, and item balance

Species stats, abilities, evolution levels, learnsets, tutor compatibility, machines, items, prices, encounters, and trainer parties receive custom balance changes. Examples include revised early-game bulk profiles, Wind Rider Beautifly, Corrosion Dustox, and Beautifly's Mud-Slap compatibility.

Heart Scale has a species-specific effect with Luvdisc make all its move and ability effects that are gender-dependent apply regardless of gender.

Detailed values and acquisition rules belong in the [gameplay reference](../../../docs/gameplay/README.md), [item notes](../../manage-elastic-emerald-item-acquisition/SKILL.md), and [learnset tools](../../../tools/learnset_helpers/README.md).
