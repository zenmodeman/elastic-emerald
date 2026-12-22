#include "global.h"
#include "battle_environment.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_COLD_SNAP) == EFFECT_COLD_SNAP);
    ASSUME(MoveHasAdditionalEffect(MOVE_COLD_SNAP, MOVE_EFFECT_CHILL));
}

SINGLE_BATTLE_TEST("Elastic-tests: Cold Snap cures burns and blocks Will-O-Wisp and Flame Orb")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Status1(STATUS1_BURN); Item(ITEM_FLAME_ORB); }
    } WHEN {
        TURN { MOVE(player, MOVE_COLD_SNAP); }
        TURN { MOVE(player, MOVE_WILL_O_WISP); }
    } SCENE {
        STATUS_ICON(opponent, none: TRUE);
        MESSAGE("The opposing Wobbuffet was chilled!");
    } THEN {
        EXPECT(opponent->volatiles.chill);
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_STATUS), STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Chill halves special damage only and a thawing move cannot remove it", s16 special, s16 physical)
{
    bool32 chill;
    PARAMETRIZE { chill = FALSE; }
    PARAMETRIZE { chill = TRUE; }
    GIVEN {
        ASSUME(MoveThawsUser(MOVE_FLAME_WHEEL));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, chill ? MOVE_COLD_SNAP : MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_FLAME_WHEEL, WITH_RNG(RNG_SECONDARY_EFFECT, FALSE)); }
        TURN { MOVE(opponent, MOVE_WATER_GUN); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].physical);
        HP_BAR(player, captureDamage: &results[i].special);
    } THEN {
        EXPECT(opponent->volatiles.chill == chill);
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE);
    } FINALLY {
        EXPECT_EQ(results[0].physical, results[1].physical);
        EXPECT_MUL_EQ(results[0].special, Q_4_12(0.5), results[1].special);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Chill doubles Ice Beam freeze odds and stacks with Serene Grace")
{
    enum Ability ability;
    u32 chance;
    PARAMETRIZE { ability = ABILITY_NATURAL_CURE; chance = 20; }
    PARAMETRIZE { ability = ABILITY_SERENE_GRACE; chance = 40; }
    PASSES_RANDOMLY(chance, 100, RNG_SECONDARY_EFFECT);
    GIVEN {
        ASSUME(MoveHasAdditionalEffectWithChance(MOVE_ICE_BEAM, MOVE_EFFECT_FREEZE, 10));
        PLAYER(SPECIES_CHANSEY) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_COLD_SNAP); }
        TURN { MOVE(player, MOVE_ICE_BEAM); }
    } SCENE {
        STATUS_ICON(opponent, freeze: TRUE);
    } THEN {
        EXPECT(opponent->volatiles.chill);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Sun and Safeguard prevent Chill without curing an existing burn")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SUNNY_DAY; }
    PARAMETRIZE { move = MOVE_SAFEGUARD; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Status1(STATUS1_BURN); }
    } WHEN {
        TURN { MOVE(opponent, move); }
        TURN { MOVE(player, MOVE_COLD_SNAP); }
    } THEN {
        EXPECT(!opponent->volatiles.chill);
        EXPECT(opponent->status1 & STATUS1_BURN);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Chill still halves special damage in sunlight", s16 damage)
{
    bool32 chill;
    PARAMETRIZE { chill = FALSE; }
    PARAMETRIZE { chill = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, chill ? MOVE_COLD_SNAP : MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SUNNY_DAY); }
        TURN { MOVE(opponent, MOVE_CONFUSION, WITH_RNG(RNG_SECONDARY_EFFECT, FALSE)); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Chill doubles Secret Power's freeze chance on ice")
{
    PASSES_RANDOMLY(60, 100, RNG_SECONDARY_EFFECT);
    GIVEN {
        ASSUME(GetMoveSecondaryEffectChance(MOVE_SECRET_POWER) == 30);
        ASSUME(gBattleEnvironmentInfo[BATTLE_ENVIRONMENT_ICE].secretPowerEffect == MOVE_EFFECT_FREEZE);
        Environment(BATTLE_ENVIRONMENT_ICE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_COLD_SNAP); }
        TURN { MOVE(player, MOVE_SECRET_POWER); }
    } SCENE {
        STATUS_ICON(opponent, freeze: TRUE);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Chill gives Tri Attack two freeze outcomes out of three")
{
    PASSES_RANDOMLY(2, 3, RNG_RANDOM_FROM_LIST);
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(MOVE_TRI_ATTACK, MOVE_EFFECT_RANDOM_FROM_LIST));
        ASSUME(!B_USE_FROSTBITE);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_COLD_SNAP); }
        TURN { MOVE(player, MOVE_TRI_ATTACK, WITH_RNG(RNG_SECONDARY_EFFECT, TRUE)); }
    } SCENE {
        STATUS_ICON(opponent, freeze: TRUE);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Switching clears Chill and leaves a cured burn gone")
{
    GIVEN {
        PLAYER(SPECIES_CHANSEY);
        OPPONENT(SPECIES_WOBBUFFET) { Status1(STATUS1_BURN); }
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(player, MOVE_COLD_SNAP); }
        TURN { SWITCH(opponent, 1); }
        TURN { SWITCH(opponent, 0); }
    } THEN {
        EXPECT(!opponent->volatiles.chill);
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Ice types and Magma Armor prevent Chill")
{
    enum Species species;
    enum Ability ability;
    PARAMETRIZE { species = SPECIES_SNORUNT; ability = ABILITY_INNER_FOCUS; }
    PARAMETRIZE { species = SPECIES_SLUGMA; ability = ABILITY_MAGMA_ARMOR; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, MOVE_COLD_SNAP); }
    } THEN {
        EXPECT(!opponent->volatiles.chill);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Chill still prevents burns in sunlight")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_COLD_SNAP); }
        TURN { MOVE(player, MOVE_SUNNY_DAY); }
        TURN { MOVE(player, MOVE_WILL_O_WISP); }
    } SCENE {
        MESSAGE("The opposing Wobbuffet was chilled!");
        NOT STATUS_ICON(opponent, burn: TRUE);
    } THEN {
        EXPECT(opponent->volatiles.chill);
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
    }
}
