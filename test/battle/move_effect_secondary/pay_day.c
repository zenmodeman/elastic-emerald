#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(MoveHasAdditionalEffectWithChance(MOVE_PAY_DAY, MOVE_EFFECT_PAYDAY, 0) == TRUE);
}

SINGLE_BATTLE_TEST("Pay Day Scatters coins around after it hits - singles")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET)
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PAY_DAY); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PAY_DAY, player);
        HP_BAR(opponent);
        MESSAGE("Coins were scattered everywhere!");
    }
}

DOUBLE_BATTLE_TEST("Pay Day Scatters coins around after it hits - doubles")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET)
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_PAY_DAY, target: opponentLeft); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PAY_DAY, playerLeft);
        HP_BAR(opponentLeft);
        MESSAGE("Coins were scattered everywhere!");
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Both sides scatter Pay Day coins for the winner before Happy Hour multiplies them")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(12); MaxHP(200); HP(200); }
        OPPONENT(SPECIES_MEOWTH) { Level(8); MaxHP(200); HP(200); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); MOVE(opponent, MOVE_PAY_DAY); }
        TURN { MOVE(player, MOVE_PAY_DAY); MOVE(opponent, MOVE_HAPPY_HOUR); }
        TURN { MOVE(player, MOVE_SPLASH); MOVE(opponent, MOVE_PAY_DAY); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PAY_DAY, opponent);
        MESSAGE("Coins were scattered everywhere!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PAY_DAY, player);
        MESSAGE("Coins were scattered everywhere!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PAY_DAY, opponent);
        MESSAGE("Coins were scattered everywhere!");
    } THEN {
        EXPECT_EQ(gPaydayMoney, 140);
        EXPECT_EQ(gBattleStruct->payDayLoss, 140);
        EXPECT_EQ((u32)gBattleStruct->moneyMultiplier, 2);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Blocked Pay Day and Make It Rain do not add to whiteout losses")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(12); MaxHP(200); HP(200); }
        OPPONENT(SPECIES_MEOWTH) { Level(8); MaxHP(200); HP(200); }
    } WHEN {
        TURN { MOVE(player, MOVE_PROTECT); MOVE(opponent, MOVE_PAY_DAY); }
        TURN { MOVE(player, MOVE_MAKE_IT_RAIN); MOVE(opponent, MOVE_MAKE_IT_RAIN); }
    } THEN {
        EXPECT_EQ(gPaydayMoney, 60);
        EXPECT_EQ(gBattleStruct->payDayLoss, 0);
    }
}
