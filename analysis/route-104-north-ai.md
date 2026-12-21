# Route 104 north AI review

Baseline `bc14909298` plus this working change. Static review of Route104 map objects and scripts, initial parties in `src/data/trainers.party`, Monotype replacements in `src/battle_setup.c`, and the battle AI and move handlers. Excludes rematches and the later rival event. No battle runs or measured win rates.

## Collector Darren

The previous scorers rewarded the damage of a potential KO immediately, scored the charge boost separately, and evaluated Stockpile, Double Team and recovery independently. That can overvalue both a lethal-looking charge that never lands and a fresh boost that delays progress.

The first pass gives Seel a default opening of Stockpile against a healthy foe. The first Double Team then usually beats an unprotected charge. Reflect can accelerate the attack, and heavy pressure can favor more Stockpile. Once covered, Skull Bash gets +2 plus the usual best damage point. A second Double Team has a 50% chance to reach +3, which can tie the charge. Selection still depends on other moves and tie breaking. A safe KO can skip setup. The safety estimate assumes incoming moves hit.

Swallow spends one pile per third of maximum HP, rounded down per pile. At 80/120 HP with two piles and no incoming damage before healing, one pile remains. At 79/120 both go. Defense earned from Skull Bash and evasion survive either outcome. The AI prefers these cushions for discretionary heals, gives urgent recovery priority and rebuilds from zero. The model estimates damage at current bulk for recovery. It can underestimate the next hit after losing both defenses. Screen expiry, critical hits and an unexpected priority move can also invalidate a charge.

Dottler already has strong Reflect scoring against physical attackers. A useful Struggle Bug now competes more strongly against special attackers, and Supersonic gains value if Dottler can act before a lethal hit. The role follows the lead and its living reserve, including the Chilling Water variant. This leaves the switch engine free to react to danger. Watch for early switches that expose Seel before support lands.

## Other initial battles

| Trainer | Decision and rationale |
| --- | --- |
| Winston | Give a modest Tearful Look drop another chance to compete while the Full Restore remains. Preserve higher-value survival checks. Leave Sturdy and actual item timing alone. |
| Haley | Marill can consider Aqua Ring when the fight looks long. Aqua Jet retains quick finishes. Alolan Vulpix already has checks for confusion, Disable and damage, so it gets no forced opener. |
| Gina and Mia | Milcery can support Stunky's Smog, Poison Gas and Fury Cutter through Sweet Scent. Check accuracy against each target so a prior drop can remove the incentive. This values available options and does not guarantee Stunky selects one. |
| Ivan | His initial party uses level-up moves. Level 10 Magikarp has only Splash in the Gen 9 learnset. Move scoring cannot supply an attack. Leave the party and ordinary switching intact. Goldeen and Wishiwashi already have attacks and status alternatives. |

## Playtest priorities

Check how often Seel gets a first attack against neutral physical and special leads, then count consecutive healing cycles without damage. Compare a fast attacker with fixed damage against a slower physical attacker. Check known evasion counters and Ghost or Steel Monotype separately. Those substitutions retain Dottler support and use generic Seel scoring.
