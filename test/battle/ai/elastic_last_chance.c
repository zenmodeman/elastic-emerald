#include "global.h"
#include "test/battle.h"
#include "battle_ai_main.h"

AI_SINGLE_BATTLE_TEST("Elastic-tests: Shinx gets one reliable Quick Attack before repeats lose the last-chance bonus at random")
{
    PASSES_RANDOMLY(100 - REPEAT_LAST_CHANCE_CHANCE, 100, RNG_AI_REPEAT_LAST_CHANCE);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_TORCHIC) {
            Level(7); Gender(MON_MALE); Speed(12); Defense(11); SpDefense(13);
            Moves(MOVE_EMBER, MOVE_LIFE_DEW);
        }
        OPPONENT(SPECIES_SHINX) {
            Level(4); Gender(MON_MALE); Ability(ABILITY_RIVALRY); HP(1);
            Speed(9); Attack(10); SpAttack(7);
            Moves(MOVE_THUNDER_SHOCK, MOVE_FAKE_TEARS, MOVE_MUD_SLAP, MOVE_QUICK_ATTACK);
        }
    } WHEN {
        TURN {
            MOVE(player, MOVE_LIFE_DEW);
            SCORE_EQ_VAL(opponent, MOVE_QUICK_ATTACK, AI_SCORE_DEFAULT + GOOD_EFFECT);
            SCORE_GT(opponent, MOVE_QUICK_ATTACK, MOVE_MUD_SLAP);
            EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK);
        }
        TURN {
            MOVE(player, MOVE_LIFE_DEW);
            SCORE_EQ_VAL(opponent, MOVE_QUICK_ATTACK, AI_SCORE_DEFAULT);
            EXPECT_MOVE(opponent, MOVE_MUD_SLAP);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: A player switch does not refresh last chance and both priority slots share its repeat gate")
{
    PASSES_RANDOMLY(REPEAT_LAST_CHANCE_CHANCE, 100, RNG_AI_REPEAT_LAST_CHANCE);
    GIVEN {
        AI_FLAGS(AI_FLAG_TRY_TO_FAINT | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_CHANSEY) { Speed(100); MaxHP(500); HP(500); Moves(MOVE_TACKLE, MOVE_SPLASH); }
        PLAYER(SPECIES_CHANSEY) { Speed(100); MaxHP(500); HP(500); Moves(MOVE_TACKLE, MOVE_SPLASH); }
        OPPONENT(SPECIES_SHINX) { Speed(10); HP(1); Attack(10); Moves(MOVE_QUICK_ATTACK, MOVE_AQUA_JET, MOVE_BITE); }
    } WHEN {
        TURN { SWITCH(player, 1); }
        TURN {
            MOVE(player, MOVE_SPLASH);
            SCORE_EQ_VAL(opponent, MOVE_QUICK_ATTACK, AI_SCORE_DEFAULT + LAST_CHANCE);
            SCORE_EQ_VAL(opponent, MOVE_AQUA_JET, AI_SCORE_DEFAULT + LAST_CHANCE);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: First last chance can outrank a slower KO alternative")
{
    PASSES_RANDOMLY(PRIORITIZE_LAST_CHANCE_CHANCE, 100, RNG_AI_PRIORITIZE_LAST_CHANCE);
    GIVEN {
        AI_FLAGS(AI_FLAG_TRY_TO_FAINT | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_CHANSEY) { Speed(100); Defense(100); HP(32); Moves(MOVE_TACKLE, MOVE_SPLASH); }
        OPPONENT(SPECIES_SHINX) { Level(50); Ability(ABILITY_INTIMIDATE); Speed(10); HP(1); Attack(100); Moves(MOVE_QUICK_ATTACK, MOVE_STRENGTH); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_SPLASH);
            SCORE_EQ_VAL(opponent, MOVE_STRENGTH, AI_SCORE_DEFAULT + SLOW_KILL);
            SCORE_EQ_VAL(opponent, MOVE_QUICK_ATTACK, AI_SCORE_DEFAULT + SLOW_KILL + 2);
            EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Last chance refreshes when the AI switches out and comes back")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_TRY_TO_FAINT | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_CHANSEY) { Speed(100); MaxHP(500); HP(500); Moves(MOVE_TACKLE, MOVE_SPLASH, MOVE_ROAR); }
        OPPONENT(SPECIES_SHINX) { Speed(10); HP(1); Attack(10); Moves(MOVE_QUICK_ATTACK, MOVE_BITE); }
        OPPONENT(SPECIES_LITLEO) { Speed(20); Moves(MOVE_SPLASH); }
    } WHEN {
        TURN { MOVE(player, MOVE_ROAR); EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK); }
        TURN { MOVE(player, MOVE_ROAR); }
        TURN {
            MOVE(player, MOVE_SPLASH);
            SCORE_GT_VAL(opponent, MOVE_QUICK_ATTACK, AI_SCORE_DEFAULT + LAST_CHANCE);
            EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Flinching before Quick Attack does not spend last chance")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_TRY_TO_FAINT | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_CHANSEY) { Level(50); Speed(100); Attack(10); MaxHP(500); HP(500); Moves(MOVE_FAKE_OUT, MOVE_SEISMIC_TOSS, MOVE_SPLASH); }
        OPPONENT(SPECIES_SHINX) { Speed(10); HP(40); Defense(100); Attack(10); Moves(MOVE_QUICK_ATTACK, MOVE_BITE); }
    } WHEN {
        TURN { MOVE(player, MOVE_FAKE_OUT); EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK); }
        TURN {
            MOVE(player, MOVE_SPLASH);
            SCORE_GT_VAL(opponent, MOVE_QUICK_ATTACK, AI_SCORE_DEFAULT + LAST_CHANCE);
            EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Priority that can KO still earns the fast KO bonus after last chance")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_TRY_TO_FAINT | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_CHANSEY) { Speed(100); Defense(100); HP(24); Moves(MOVE_TACKLE, MOVE_SPLASH); }
        OPPONENT(SPECIES_SHINX) { Level(50); Speed(10); HP(1); Attack(100); Moves(MOVE_QUICK_ATTACK); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK); }
        TURN {
            MOVE(player, MOVE_SPLASH);
            SCORE_EQ_VAL(opponent, MOVE_QUICK_ATTACK, AI_SCORE_DEFAULT + FAST_KILL);
            EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK);
        }
    }
}
