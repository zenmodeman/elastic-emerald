#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_PERPLEX_DANCE) == EFFECT_PERPLEX_DANCE);
    ASSUME(GetMovePP(MOVE_PERPLEX_DANCE) == GetMovePP(MOVE_TEETER_DANCE));
    ASSUME(GetMovePriority(MOVE_PERPLEX_DANCE) == 1);
    ASSUME(GetMoveTarget(MOVE_PERPLEX_DANCE) == TARGET_SELECTED);
}

SINGLE_BATTLE_TEST("Elastic-tests: Perplex Dance lowers both offenses and confuses its user")
{
    GIVEN {
        PLAYER(SPECIES_SPINDA) { Ability(ABILITY_TANGLED_FEET); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PERPLEX_DANCE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PERPLEX_DANCE, player);
        ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_CONFUSION, player);
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 2);
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - 2);
        EXPECT_GT((u32)player->volatiles.confusionTimer, 0);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Own Tempo prevents Perplex Dance self-confusion after its debuffs")
{
    GIVEN {
        PLAYER(SPECIES_SPINDA) { Ability(ABILITY_OWN_TEMPO); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PERPLEX_DANCE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PERPLEX_DANCE, player);
        ABILITY_POPUP(player, ABILITY_OWN_TEMPO);
        NOT ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_CONFUSION, player);
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 2);
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - 2);
        EXPECT_EQ((u32)player->volatiles.confusionTimer, 0);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Perplex Dance acts at plus one priority")
{
    GIVEN {
        PLAYER(SPECIES_SPINDA) { Ability(ABILITY_OWN_TEMPO); Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_PERPLEX_DANCE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PERPLEX_DANCE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Perplex Dance AI prefers its dual debuff when confusion is prevented")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_SPINDA) { Ability(ABILITY_OWN_TEMPO); Moves(MOVE_PERPLEX_DANCE, MOVE_SPLASH); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_PERPLEX_DANCE); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Perplex Dance AI rejects targets with both offenses minimized")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE);
        PLAYER(SPECIES_WOBBUFFET) { HP(5000); MaxHP(5000); Ability(ABILITY_SIMPLE); }
        OPPONENT(SPECIES_SPINDA) { HP(5000); MaxHP(5000); Ability(ABILITY_OWN_TEMPO); Moves(MOVE_PERPLEX_DANCE, MOVE_SCRATCH); }
    } WHEN {
        TURN { MOVE(player, MOVE_SUPERPOWER); }
        TURN { MOVE(player, MOVE_SUPERPOWER); }
        TURN { MOVE(player, MOVE_SUPERPOWER); }
        TURN { MOVE(player, MOVE_DRACO_METEOR); }
        TURN { MOVE(player, MOVE_DRACO_METEOR); }
        TURN {
            MOVE(player, MOVE_CELEBRATE);
            SCORE_LT_VAL(opponent, MOVE_PERPLEX_DANCE, AI_SCORE_DEFAULT);
            EXPECT_MOVE(opponent, MOVE_SCRATCH);
        }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], MIN_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPATK], MIN_STAT_STAGE);
    }
}
