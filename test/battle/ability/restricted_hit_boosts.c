#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Mode blocks hit boosts when the affected offensive stat is at +2")
{
    enum Ability ability;
    enum Species species;
    enum Move setup, hit;
    enum Stat stat;

    PARAMETRIZE { species = SPECIES_ARCANINE; ability = ABILITY_JUSTIFIED; setup = MOVE_SWORDS_DANCE; hit = MOVE_FEINT_ATTACK; stat = STAT_ATK; }
    PARAMETRIZE { species = SPECIES_BAXCALIBUR; ability = ABILITY_THERMAL_EXCHANGE; setup = MOVE_SWORDS_DANCE; hit = MOVE_EMBER; stat = STAT_ATK; }
    PARAMETRIZE { species = SPECIES_LEDIAN; ability = ABILITY_ASTRAL_CHARGE; setup = MOVE_NASTY_PLOT; hit = MOVE_FAIRY_WIND; stat = STAT_SPATK; }

    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(species) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, setup); }
        TURN { MOVE(opponent, hit); }
    } SCENE {
        HP_BAR(player);
        NOT ABILITY_POPUP(player, ability);
    } THEN {
        EXPECT_EQ(player->statStages[stat], DEFAULT_STAT_STAGE + 2);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Mode still allows repeated Defense boosts from hits and absorption")
{
    enum Species species;
    enum Ability ability;
    enum Move hit;
    PARAMETRIZE { species = SPECIES_SANDYGAST; ability = ABILITY_WATER_COMPACTION; hit = MOVE_WATER_GUN; }
    PARAMETRIZE { species = SPECIES_DACHSBUN; ability = ABILITY_WELL_BAKED_BODY; hit = MOVE_EMBER; }

    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(species) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_IRON_DEFENSE); }
        TURN { MOVE(opponent, hit); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 4);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Justified reactivates after Attack drops and checks each Beat Up hit")
{
    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_ARCANINE) { Ability(ABILITY_JUSTIFIED); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); }
        TURN { MOVE(player, MOVE_NASTY_PLOT); MOVE(opponent, MOVE_GROWL); }
        TURN { MOVE(opponent, MOVE_BEAT_UP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BEAT_UP, opponent);
        ABILITY_POPUP(player, ABILITY_JUSTIFIED);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BEAT_UP, opponent);
        NOT ABILITY_POPUP(player, ABILITY_JUSTIFIED);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 2);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted hit boosts leave opponents and ordinary mode unchanged")
{
    bool32 restricted;
    PARAMETRIZE { restricted = FALSE; }
    PARAMETRIZE { restricted = TRUE; }

    GIVEN {
        if (restricted)
            FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_ARCANINE) { Ability(ABILITY_JUSTIFIED); }
        OPPONENT(SPECIES_ARCANINE) { Ability(ABILITY_JUSTIFIED); }
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); MOVE(opponent, MOVE_SWORDS_DANCE); }
        TURN { MOVE(player, MOVE_FEINT_ATTACK); MOVE(opponent, MOVE_FEINT_ATTACK); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + (restricted ? 2 : 3));
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 3);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted absorbers still block damage without boosting at +2 and +3")
{
    enum Ability ability;
    enum Species species;
    enum Move setup, hit;
    enum Stat stat;

    PARAMETRIZE { species = SPECIES_GASTRODON_EAST; ability = ABILITY_STORM_DRAIN; setup = MOVE_NASTY_PLOT; hit = MOVE_WATER_GUN; stat = STAT_SPATK; }
    PARAMETRIZE { species = SPECIES_RAICHU; ability = ABILITY_LIGHTNING_ROD; setup = MOVE_NASTY_PLOT; hit = MOVE_THUNDER_SHOCK; stat = STAT_SPATK; }
    PARAMETRIZE { species = SPECIES_MARILL; ability = ABILITY_SAP_SIPPER; setup = MOVE_SWORDS_DANCE; hit = MOVE_VINE_WHIP; stat = STAT_ATK; }
    PARAMETRIZE { species = SPECIES_BRAMBLIN; ability = ABILITY_WIND_RIDER; setup = MOVE_SWORDS_DANCE; hit = MOVE_GUST; stat = STAT_ATK; }

    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        WITH_CONFIG(B_REDIRECT_ABILITY_IMMUNITY, GEN_5);
        PLAYER(species) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, setup); }
        TURN { MOVE(opponent, hit); }
        TURN { MOVE(player, MOVE_WORK_UP); }
        TURN { MOVE(opponent, hit); }
    } SCENE {
        ABILITY_POPUP(player, ability);
        ABILITY_POPUP(player, ability);
    } THEN {
        EXPECT_EQ(player->hp, player->maxHP);
        EXPECT_EQ(player->statStages[stat], DEFAULT_STAT_STAGE + 3);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Mode leaves Weak Armor active at +2 Speed")
{
    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        WITH_CONFIG(B_WEAK_ARMOR_SPEED, GEN_7);
        PLAYER(SPECIES_SLUGMA) { Ability(ABILITY_WEAK_ARMOR); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_AGILITY); }
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 4);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 1);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Anger Shell skips the entire effect when either offensive stat is at +2")
{
    enum Move setup;
    PARAMETRIZE { setup = MOVE_SWORDS_DANCE; }
    PARAMETRIZE { setup = MOVE_NASTY_PLOT; }
    PARAMETRIZE { setup = MOVE_AGILITY; }

    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_KLAWF) { Ability(ABILITY_ANGER_SHELL); MaxHP(500); HP(251); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, setup); }
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } THEN {
        EXPECT_LE(player->hp, 250);
        if (setup == MOVE_AGILITY) {
            EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
            EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
            EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 3);
            EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE - 1);
            EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE - 1);
        } else {
            EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + (setup == MOVE_SWORDS_DANCE ? 2 : 0));
            EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + (setup == MOVE_NASTY_PLOT ? 2 : 0));
            EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
            EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
            EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: AI stops penalizing Dark hits when Restricted Justified cannot activate")
{
    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_ABILITY_OMNISCIENCE);
        PLAYER(SPECIES_ARCANINE) { Ability(ABILITY_JUSTIFIED); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_FEINT_ATTACK, MOVE_SCRATCH); }
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); SCORE_LT(opponent, MOVE_FEINT_ATTACK, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_CELEBRATE); SCORE_EQ(opponent, MOVE_FEINT_ATTACK, MOVE_SCRATCH); }
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Anger Point still maximizes Attack from +2 or higher in Restricted Mode")
{
    bool32 boostTwice;
    PARAMETRIZE { boostTwice = FALSE; }
    PARAMETRIZE { boostTwice = TRUE; }

    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_PRIMEAPE) { Ability(ABILITY_ANGER_POINT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); }
        if (boostTwice)
            TURN { MOVE(player, MOVE_SWORDS_DANCE); }
        TURN { MOVE(opponent, MOVE_SCRATCH, criticalHit: TRUE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_ANGER_POINT);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], MAX_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Berserk cannot boost Special Attack at +2")
{
    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_DRAMPA) { Ability(ABILITY_BERSERK); MaxHP(500); HP(251); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_NASTY_PLOT); }
        TURN { MOVE(opponent, MOVE_SCRATCH, criticalHit: TRUE); }
    } SCENE {
        HP_BAR(player);
        NOT ABILITY_POPUP(player, ABILITY_BERSERK);
    } THEN {
        EXPECT_LE(player->hp, 250);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 2);
    }
}
