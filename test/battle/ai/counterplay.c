#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"

AI_SINGLE_BATTLE_TEST("Elastic-tests: Powder surprises a Fire attacker and Protect preserves the safe turn")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_PARASECT) { Moves(MOVE_POWDER, MOVE_PROTECT, MOVE_SPLASH); Speed(10); }
        OPPONENT(SPECIES_NINETALES) { Ability(ABILITY_FLASH_FIRE); Moves(MOVE_FLAMETHROWER, MOVE_SHADOW_BALL); Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_POWDER); EXPECT_MOVE(opponent, MOVE_FLAMETHROWER); }
        TURN { MOVE(player, MOVE_PROTECT); EXPECT_MOVE(opponent, MOVE_SHADOW_BALL); }
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_MOVE(opponent, MOVE_SHADOW_BALL); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Spore counts as an alternative but a free sleep turn does not age Powder")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_PARASECT) { Moves(MOVE_POWDER, MOVE_SPORE, MOVE_SPLASH); Speed(10); }
        OPPONENT(SPECIES_NINETALES) { Ability(ABILITY_FLASH_FIRE); Moves(MOVE_FLAMETHROWER, MOVE_SHADOW_BALL); Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_POWDER); EXPECT_MOVE(opponent, MOVE_FLAMETHROWER); }
        TURN { MOVE(player, MOVE_SPORE); EXPECT_MOVE(opponent, MOVE_SHADOW_BALL); }
        TURN { MOVE(player, MOVE_SPLASH); }
    } THEN {
        EXPECT_EQ(gBattleHistory->replyWindow[B_POSITION_PLAYER_LEFT][0], 1);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Repeated Powder refreshes avoidance even against coverage")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_PARASECT) { MaxHP(900); HP(900); SpDefense(500); Moves(MOVE_POWDER, MOVE_SPLASH); }
        OPPONENT(SPECIES_NINETALES) { MaxHP(900); HP(900); Moves(MOVE_FLAMETHROWER, MOVE_EMBER, MOVE_SHADOW_BALL); }
    } WHEN {
        TURN { MOVE(player, MOVE_POWDER); }
        TURN { MOVE(player, MOVE_POWDER); EXPECT_MOVE(opponent, MOVE_SHADOW_BALL); }
        TURN {
            MOVE(player, MOVE_SPLASH);
            SCORE_EQ_VAL(opponent, MOVE_FLAMETHROWER, 0);
            SCORE_EQ_VAL(opponent, MOVE_EMBER, 0);
            EXPECT_MOVE(opponent, MOVE_SHADOW_BALL);
        }
        TURN { MOVE(player, MOVE_SPLASH); }
        TURN { MOVE(player, MOVE_POWDER); SCORE_GT_VAL(opponent, MOVE_FLAMETHROWER, 0); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Powder cannot suppress the only usable attack")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_PARASECT) { Moves(MOVE_POWDER); }
        OPPONENT(SPECIES_NINETALES) { Moves(MOVE_FLAMETHROWER); }
    } WHEN {
        TURN { MOVE(player, MOVE_POWDER); EXPECT_MOVE(opponent, MOVE_FLAMETHROWER); }
        TURN { MOVE(player, MOVE_POWDER); EXPECT_MOVE(opponent, MOVE_FLAMETHROWER); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Known interception discourages matching actions for a turn")
{
    enum Move reply, intercepted;
    PARAMETRIZE { reply = MOVE_MAGIC_COAT; intercepted = MOVE_GROWL; }
    PARAMETRIZE { reply = MOVE_SNATCH; intercepted = MOVE_SWORDS_DANCE; }
    PARAMETRIZE { reply = MOVE_QUICK_GUARD; intercepted = MOVE_QUICK_ATTACK; }
    PARAMETRIZE { reply = MOVE_UPPER_HAND; intercepted = MOVE_QUICK_ATTACK; }
    PARAMETRIZE { reply = MOVE_WIDE_GUARD; intercepted = MOVE_ROCK_SLIDE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_MACHAMP) { MaxHP(800); HP(800); Moves(reply, MOVE_SPLASH); }
        OPPONENT(SPECIES_TAUROS) { MaxHP(800); HP(800); Moves(intercepted, MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, reply); }
        TURN { MOVE(player, MOVE_SPLASH); SCORE_EQ_VAL(opponent, intercepted, 0); EXPECT_MOVE(opponent, MOVE_TACKLE); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: A weak resisted Brick Break can be too expensive to deter Reflect")
{
    enum Move other;
    PARAMETRIZE { other = MOVE_TACKLE; }
    PARAMETRIZE { other = MOVE_EARTHQUAKE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_POWERFUL_STATUS | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_MACHAMP) { Speed(200); Moves(MOVE_BRICK_BREAK, other); }
        OPPONENT(SPECIES_ARBOK) { Speed(100); MaxHP(800); HP(800); Moves(MOVE_REFLECT); }
    } WHEN {
        TURN {
            MOVE(player, other);
            if (other == MOVE_TACKLE)
                SCORE_EQ_VAL(opponent, MOVE_REFLECT, AI_SCORE_DEFAULT);
            else
                SCORE_GT_VAL(opponent, MOVE_REFLECT, AI_SCORE_DEFAULT);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Retaliation diverts a substantial hit into safe coverage")
{
    enum Move reply, risky, safe;
    PARAMETRIZE { reply = MOVE_COUNTER; risky = MOVE_STRENGTH; safe = MOVE_SWIFT; }
    PARAMETRIZE { reply = MOVE_MIRROR_COAT; risky = MOVE_SWIFT; safe = MOVE_TACKLE; }
    PARAMETRIZE { reply = MOVE_METAL_BURST; risky = MOVE_STRENGTH; safe = MOVE_CONSTRICT; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_WOBBUFFET) { HP(800); MaxHP(800); Defense(100); SpDefense(100); Speed(10); Moves(reply, MOVE_SPLASH); }
        OPPONENT(SPECIES_TAUROS) { Level(50); HP(250); MaxHP(250); Attack(120); SpAttack(120); Speed(100); Moves(risky, safe); }
    } WHEN {
        TURN { MOVE(player, reply); }
        TURN { MOVE(player, MOVE_SPLASH); SCORE_EQ_VAL(opponent, risky, 0); EXPECT_MOVE(opponent, safe); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Sucker Punch gives useful setup a safe opening")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_PREFER_STATUS_MOVES);
        PLAYER(SPECIES_RATTATA) { Moves(MOVE_SUCKER_PUNCH, MOVE_SPLASH); HP(600); MaxHP(600); }
        OPPONENT(SPECIES_TAUROS) { Moves(MOVE_TACKLE, MOVE_SWORDS_DANCE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SUCKER_PUNCH); }
        TURN { MOVE(player, MOVE_SPLASH); SCORE_EQ_VAL(opponent, MOVE_TACKLE, 0); EXPECT_MOVE(opponent, MOVE_SWORDS_DANCE); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Returning Powder user retains knowledge with intermediate caution")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_PARASECT) { MaxHP(900); HP(900); Moves(MOVE_POWDER); }
        PLAYER(SPECIES_VAPOREON) { MaxHP(900); HP(900); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_NINETALES) { Level(30); Moves(MOVE_EMBER, MOVE_SHADOW_BALL); }
    } WHEN {
        TURN { MOVE(player, MOVE_POWDER); }
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
    } THEN {
        EXPECT_EQ(gBattleHistory->usedMoves[B_POSITION_PLAYER_LEFT][0], MOVE_POWDER);
        EXPECT_EQ(gBattleHistory->replyWindow[B_POSITION_PLAYER_LEFT][0], 1);
    }
}

AI_DOUBLE_BATTLE_TEST("Elastic-tests: Wide Guard protects the partner's target assessment too")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_MACHAMP) { MaxHP(800); HP(800); Moves(MOVE_WIDE_GUARD, MOVE_SPLASH); }
        PLAYER(SPECIES_SNORLAX) { MaxHP(800); HP(800); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_TAUROS) { Moves(MOVE_ROCK_SLIDE, MOVE_TACKLE); }
        OPPONENT(SPECIES_MAGIKARP) { Moves(MOVE_SPLASH); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_WIDE_GUARD); MOVE(playerRight, MOVE_SPLASH); }
        TURN {
            MOVE(playerLeft, MOVE_SPLASH);
            MOVE(playerRight, MOVE_SPLASH);
            SCORE_EQ_VAL(opponentLeft, MOVE_ROCK_SLIDE, 0, target:playerLeft);
            SCORE_EQ_VAL(opponentLeft, MOVE_ROCK_SLIDE, 0, target:playerRight);
        }
    }
}
