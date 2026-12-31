#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Elastic-tests: Either side can activate Happy Hour and repeated uses share one multiplier")
{
    bool32 opponentFirst, repeat;
    PARAMETRIZE { opponentFirst = TRUE;  repeat = FALSE; }
    PARAMETRIZE { opponentFirst = FALSE; repeat = FALSE; }
    PARAMETRIZE { opponentFirst = TRUE;  repeat = TRUE; }
    PARAMETRIZE { opponentFirst = FALSE; repeat = TRUE; }
    GIVEN {
        PLAYER(SPECIES_MEOWTH);
        OPPONENT(SPECIES_MEOWTH);
    } WHEN {
        TURN {
            MOVE(player, opponentFirst ? MOVE_SPLASH : MOVE_HAPPY_HOUR);
            MOVE(opponent, opponentFirst ? MOVE_HAPPY_HOUR : MOVE_SPLASH);
        }
        if (repeat)
            TURN { MOVE(player, MOVE_HAPPY_HOUR); MOVE(opponent, MOVE_HAPPY_HOUR); }
    } THEN {
        EXPECT((bool32)gBattleStruct->moneyMultiplierMove);
        EXPECT_EQ((u32)gBattleStruct->moneyMultiplier, 2);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Opposing Happy Hour stacks once with the player's Amulet Coin")
{
    GIVEN {
        PLAYER(SPECIES_MEOWTH) { Item(ITEM_AMULET_COIN); }
        OPPONENT(SPECIES_MEOWTH);
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); MOVE(opponent, MOVE_HAPPY_HOUR); }
    } THEN {
        EXPECT((bool32)gBattleStruct->moneyMultiplierItem);
        EXPECT((bool32)gBattleStruct->moneyMultiplierMove);
        EXPECT_EQ((u32)gBattleStruct->moneyMultiplier, 4);
    }
}
