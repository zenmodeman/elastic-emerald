#include "global.h"
#include "test/battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"

AI_SINGLE_BATTLE_TEST("Elastic-tests: Cold Snap gets viability credit against a known special attacker")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_WATER_GUN); }
        OPPONENT(SPECIES_VULPIX_ALOLA) { Moves(MOVE_COLD_SNAP, MOVE_SCRATCH); }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_COLD_SNAP, AI_SCORE_DEFAULT + DECENT_EFFECT); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Cold Snap avoids curing a physical attacker's burn")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_BURN); Moves(MOVE_SCRATCH); }
        OPPONENT(SPECIES_VULPIX_ALOLA) { Moves(MOVE_COLD_SNAP, MOVE_SCRATCH); }
    } WHEN {
        TURN { SCORE_LT_VAL(opponent, MOVE_COLD_SNAP, AI_SCORE_DEFAULT); }
    }
}
