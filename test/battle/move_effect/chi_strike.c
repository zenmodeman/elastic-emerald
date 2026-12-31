#include "global.h"
#include "test/battle.h"

DOUBLE_BATTLE_TEST("Elastic-tests: Chi Strike raises the user and ally's critical-hit stages once per hit up to three")
{
    u32 hits, expected;
    PARAMETRIZE { hits = 1; expected = 1; }
    PARAMETRIZE { hits = 2; expected = 2; }
    PARAMETRIZE { hits = 4; expected = 3; }

    GIVEN {
        PLAYER(SPECIES_MACHAMP) { Level(10); }
        PLAYER(SPECIES_MACHOP);
        OPPONENT(SPECIES_SLOWBRO) { Level(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        for (u32 hit = 0; hit < hits; hit++)
            TURN { MOVE(playerLeft, MOVE_CHI_STRIKE, target: opponentLeft); }
    } THEN {
        EXPECT_EQ((u32)playerLeft->volatiles.bonusCritStages, expected);
        EXPECT_EQ((u32)playerRight->volatiles.bonusCritStages, expected);
        EXPECT_EQ((u32)opponentLeft->volatiles.bonusCritStages, 0);
        EXPECT_EQ((u32)opponentRight->volatiles.bonusCritStages, 0);
    }
}
