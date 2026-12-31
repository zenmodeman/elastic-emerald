#include "global.h"
#include "test/battle.h"
#include "battle_ai_main.h"

AI_SINGLE_BATTLE_TEST("Elastic-tests: Cindy's Meowth prioritizes Happy Hour once over ordinary Pay Day damage")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(200); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_MEOWTH) { Level(8); Moves(MOVE_HAPPY_HOUR, MOVE_PAY_DAY); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_SPLASH);
            SCORE_EQ_VAL(opponent, MOVE_HAPPY_HOUR, AI_SCORE_DEFAULT + 3);
            EXPECT_MOVE(opponent, MOVE_HAPPY_HOUR);
        }
        TURN {
            MOVE(player, MOVE_SPLASH);
            SCORE_EQ_VAL(opponent, MOVE_HAPPY_HOUR, AI_SCORE_DEFAULT - 10);
            EXPECT_MOVE(opponent, MOVE_PAY_DAY);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: A visible KO outranks unused Happy Hour regardless of Speed")
{
    u32 speed;
    PARAMETRIZE { speed = 10; }
    PARAMETRIZE { speed = 30; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_PREFER_STATUS_MOVES);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Speed(20); Moves(MOVE_HAPPY_HOUR); }
        PLAYER(SPECIES_WYNAUT) { MaxHP(300); HP(300); Speed(20); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_MEOWTH) { Speed(speed); Moves(MOVE_HAPPY_HOUR, MOVE_PAY_DAY); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_HAPPY_HOUR);
            SCORE_GT(opponent, MOVE_PAY_DAY, MOVE_HAPPY_HOUR);
            EXPECT_MOVE(opponent, MOVE_PAY_DAY);
            SEND_OUT(player, 1);
        }
        // Only the faster player had time to activate Happy Hour before fainting.
        TURN {
            MOVE(player, MOVE_SPLASH);
            if (speed < 20)
                EXPECT_MOVE(opponent, MOVE_PAY_DAY);
            else
                EXPECT_MOVE(opponent, MOVE_HAPPY_HOUR);
        }
    }
}

AI_DOUBLE_BATTLE_TEST("Elastic-tests: Only the first trainer partner to choose uses Happy Hour")
{
    u32 reverse;
    PARAMETRIZE { reverse = 0; }
    PARAMETRIZE { reverse = 100; }
    GIVEN {
        WITH_CONFIG(AI_REVERSE_BATTLER_LOGIC_ORDER_CHANCE, reverse);
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(200); Moves(MOVE_SPLASH); }
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(200); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_MEOWTH) { Level(8); Moves(MOVE_HAPPY_HOUR, MOVE_PAY_DAY); }
        OPPONENT(SPECIES_MEOWTH) { Level(8); Moves(MOVE_HAPPY_HOUR, MOVE_PAY_DAY); }
    } WHEN {
        TURN {
            EXPECT_MOVE(opponentLeft, reverse ? MOVE_PAY_DAY : MOVE_HAPPY_HOUR);
            EXPECT_MOVE(opponentRight, reverse ? MOVE_HAPPY_HOUR : MOVE_PAY_DAY);
        }
    }
}
