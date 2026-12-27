# Hitmonchan versus Silvally-Ground

Use the [solver guide](../../../tools/matchup_enumeration/README.md) for commands, supported actions and preset differences. The historical preset captures the initial independent study. Both presets now use 60 base HP, 1.15× Punching Glove power and 1/6 Shell Bell healing. Neither preset provides a complete vanilla comparison.

## Study assumptions

These were the design assumptions in the original Hitmonchan study, not permanent source-of-truth values. Reconfirm against the current project or the requested scenario.

| Rule | Historical Elastic assumption |
|---|---|
| Hitmonchan | Base 60 HP, 105 Attack, 79 Defense, 76 Speed |
| Boxer's Guard | +0.1x Defense per punching move in the equipped moveset; an additional +0.1x when holding Punching Glove |
| Punching Glove | 1.15x punching move base power vs vanilla 1.1x |
| Big Root | 1.4x drain healing vs vanilla 1.3x |
| Shell Bell | Recover 1/6 of actual damage dealt vs vanilla 1/8 |
| Silvally-Ground | Ground-type Multi-Attack, 120 BP, when configured to use it every turn |

Verify whether the actual engine applies an effect to base power, the offensive/defensive stat, final damage, recovery, or another calculation stage; do not simply multiply final damage by a nominal ratio. For Boxer's Guard, count punches from the configured moveset, not the chosen move each turn. In the historical set, Fake Out is not a punching move; it trades a possible additional 0.1x defense for first-turn chip/flinch. Treat a fourth filler punch as non-selectable **only if explicitly modeled that way**; include the fourth attack if it could materially improve the policy. When comparing unbuffed items, revert only the requested item effects; retain Elastic abilities/species/mechanics unless the user asks for a full vanilla simulation.

## Historical regression checks (independent approximate model only)

These are optional sanity checks for the earlier standalone simulator, not golden tests of the current ROM. Under its specified mechanics, level 100 and 31 IVs:
- Silvally-Ground Jolly, 116 HP / 140 Atk / 252 Spe: HP 360, Atk 261, Def 226, Spe 317. EVless: HP 331, Atk 226, Def 226, Spe 248.
- Neutral Hitmonchan, 148 HP / 120 Atk / 240 Def, historical Punching Glove, three punches and Fake Out: Fake Out -> Drain Punch -> Ice Punch -> Mach Punch; 19/298 HP (6.38%) guaranteed in that model.
- Adamant Hitmonchan, 128 HP / 140 Atk / 240 Def, Life Orb, four punching moves: loss probability approximately 4.061946e-7 (1 in 2,461,874).
- Neutral EVless Hitmonchan, historical Punching Glove: zero EVs on both sides, failure approximately 1 in 110 with the earlier model. Standard 1.1x modifier: approximately 1 in 13.9.

Do not force these outcomes if the current engine differs. Report the reason for divergence.
