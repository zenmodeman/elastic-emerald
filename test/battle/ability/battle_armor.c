#include "global.h"
#include "event_data.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Battle Armor and Shell Armor block critical hits")
{
    enum Species species;
    enum Ability ability;

    PARAMETRIZE { species = SPECIES_KINGLER; ability = ABILITY_SHELL_ARMOR; }
    PARAMETRIZE { species = SPECIES_ARMALDO; ability = ABILITY_BATTLE_ARMOR; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, criticalHit: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        NOT MESSAGE("A critical hit!");
    }
}

SINGLE_BATTLE_TEST("Mold Breaker, Teravolt and Turboblaze ignore Battle Armor and Shell Armor")
{
    u32 j;
    enum Species species1, species2;
    enum Ability ability1, ability2;
    static const u32 breakerData[][2] =
    {
        {SPECIES_PINSIR,   ABILITY_MOLD_BREAKER},
        {SPECIES_ZEKROM,   ABILITY_TERAVOLT},
        {SPECIES_RESHIRAM, ABILITY_TURBOBLAZE},
    };

    for (j = 0; j < ARRAY_COUNT(breakerData); j++)
    {
        PARAMETRIZE { species1 = breakerData[j][0]; ability1 = breakerData[j][1]; species2 = SPECIES_KINGLER; ability2 = ABILITY_SHELL_ARMOR; }
        PARAMETRIZE { species1 = breakerData[j][0]; ability1 = breakerData[j][1]; species2 = SPECIES_ARMALDO; ability2 = ABILITY_BATTLE_ARMOR; }
    }

    GIVEN {
        PLAYER(species1) { Ability(ability1); }
        OPPONENT(species2) { Ability(ability2); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, criticalHit: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        MESSAGE("A critical hit!");
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Mode blocks defensive setup with Battle Armor or Shell Armor")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_DEFENSE_CURL; }
    PARAMETRIZE { move = MOVE_STOCKPILE; }
    PARAMETRIZE { move = MOVE_AMNESIA; }
    PARAMETRIZE { move = MOVE_CALM_MIND; }
    PARAMETRIZE { move = MOVE_CURSE; }
    PARAMETRIZE { move = MOVE_REFLECT; }
    PARAMETRIZE { move = MOVE_LIGHT_SCREEN; }
    PARAMETRIZE { move = MOVE_ACUPRESSURE; }
    PARAMETRIZE { move = MOVE_PSYSHIELD_BASH; }
    PARAMETRIZE { move = MOVE_SKULL_BASH; }

    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_ARMALDO) { Ability(ABILITY_BATTLE_ARMOR); }
        PLAYER(SPECIES_KINGLER) { Ability(ABILITY_SHELL_ARMOR); }
        OPPONENT(SPECIES_MAGIKARP);
    } WHEN {
        TURN {
            if (move == MOVE_ACUPRESSURE)
                MOVE(player, move, target: player, allowed: FALSE);
            else
                MOVE(player, move, allowed: FALSE);
            MOVE(player, MOVE_CELEBRATE);
        }
        TURN { SWITCH(player, 1); }
        TURN {
            if (move == MOVE_ACUPRESSURE)
                MOVE(player, move, target: player, allowed: FALSE);
            else
                MOVE(player, move, allowed: FALSE);
            MOVE(player, MOVE_CELEBRATE);
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Mode permits chance-based defense boosts and offensive setup with Battle Armor")
{
    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_ARMALDO) { Ability(ABILITY_BATTLE_ARMOR); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ANCIENT_POWER); }
        TURN { MOVE(player, MOVE_SWORDS_DANCE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ANCIENT_POWER, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWORDS_DANCE, player);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted defense limits require active player crit immunity")
{
    bool32 restricted;
    PARAMETRIZE { restricted = TRUE; }
    PARAMETRIZE { restricted = FALSE; }

    GIVEN {
        if (restricted)
            FLAG_SET(FLAG_RESTRICTED_MODE);
        else
            FlagClear(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_KINGLER) { Ability(ABILITY_SHELL_ARMOR); }
        OPPONENT(SPECIES_ARMALDO) { Ability(ABILITY_BATTLE_ARMOR); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_REFLECT); }
        if (restricted)
            TURN { MOVE(opponent, MOVE_GASTRO_ACID); }
        TURN { MOVE(player, MOVE_AMNESIA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REFLECT, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_AMNESIA, player);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Mode allows Light Screen selected before gaining Shell Armor")
{
    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); Ability(ABILITY_SHADOW_TAG); }
        OPPONENT(SPECIES_KINGLER) { Speed(20); Ability(ABILITY_SHELL_ARMOR); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SKILL_SWAP); MOVE(player, MOVE_LIGHT_SCREEN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SKILL_SWAP, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LIGHT_SCREEN, player);
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_SHELL_ARMOR);
    }
}
