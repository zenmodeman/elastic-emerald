#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_BATON_PASS) == EFFECT_BATON_PASS);
}

// This softlocked the game before.
SINGLE_BATTLE_TEST("Baton Pass used after Memento works correctly")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
        OPPONENT(SPECIES_CATERPIE);
    } WHEN {
        TURN { MOVE(player, MOVE_MEMENTO); SEND_OUT(player, 1); MOVE(opponent, MOVE_BATON_PASS); SEND_OUT(opponent, 1); }
    } SCENE {
        MESSAGE("Wobbuffet used Memento!");
        MESSAGE("Wobbuffet fainted!");
        MESSAGE("The opposing Wynaut used Baton Pass!");
        MESSAGE("2 sent out Caterpie!");
        MESSAGE("Go! Wobbuffet!");
    }
}

TO_DO_BATTLE_TEST("Baton Pass switches out the user");
TO_DO_BATTLE_TEST("Baton Pass fails if there's no valid party Pokémon left");
TO_DO_BATTLE_TEST("Baton Pass passes both positive and negative stat changes");
TO_DO_BATTLE_TEST("AI doesn't choose Baton Pass if the Ace Pokémon is the last one available to switch in");
TO_DO_BATTLE_TEST("Baton Pass doesn't pass non-volatile status conditions"); // Status1
TO_DO_BATTLE_TEST("Baton Pass doesn't pass infatuation");
TO_DO_BATTLE_TEST("Baton Pass doesn't pass type changes");
TO_DO_BATTLE_TEST("Baton Pass doesn't pass ability changes");

//
// Move these to the corresponding effect files.
//
TO_DO_BATTLE_TEST("Baton Pass passes confusion status");                                                    // test/battle/volatiles/confusion.c

TO_DO_BATTLE_TEST("Baton Pass passes Focus Energy's effect");                                               // test/battle/move_effect/focus_energy.c
TO_DO_BATTLE_TEST("Baton Pass passes Heal Block's effect");                                                 // test/battle/move_effect/heal_block.c
TO_DO_BATTLE_TEST("Baton Pass passes Ingrain's effect");                                                    // test/battle/move_effect/ingrain.c
TO_DO_BATTLE_TEST("Baton Pass passes Magnet Rise's effect");                                                // test/battle/move_effect/magnet_rise.c
TO_DO_BATTLE_TEST("Baton Pass doesn't pass Mimic's learnt move");                                           // test/battle/move_effect/mimic.c
TO_DO_BATTLE_TEST("Baton Pass passes Minimize's evasion but not the weakness to stomping moves");           // test/battle/move_effect/minimize.c
TO_DO_BATTLE_TEST("Baton Pass passes No Retreat's escape prevention effect");                               // test/battle/move_effect/no_retreat.c
TO_DO_BATTLE_TEST("Baton Pass passes Octolock's escape prevention effect");                                 // test/battle/move_effect/octolock.c
TO_DO_BATTLE_TEST("Baton Pass passes Perish Song's effect");                                                // test/battle/move_effect/perish_song.c
TO_DO_BATTLE_TEST("Baton Pass passes Power Trick's effect");                                                // test/battle/move_effect/power_trick.c
TO_DO_BATTLE_TEST("Baton Pass doesn't pass Rollout's multiplier");                                          // test/battle/move_effect/rollout.c
TO_DO_BATTLE_TEST("Baton Pass passes Sappy Seed's effect");                                                 // test/battle/move_effect/sappy_seed.c
TO_DO_BATTLE_TEST("Baton Pass doesn't pass Transformations");                                               // test/battle/move_effect/transform.c
TO_DO_BATTLE_TEST("Baton Pass doesn't pass Yawn's effect");                                                 // test/battle/move_effect/yawn.c

TO_DO_BATTLE_TEST("Baton Pass passes Core Enforcer's effect");                                              // test/battle/move_effect_secondary/core_enforcer.c
TO_DO_BATTLE_TEST("Baton Pass passes escape prevention secondary effect");                                  // test/battle/move_effect_secondary/prevent_escape.c (Thousand Waves, Spirit Shackle, Anchor Shot)
TO_DO_BATTLE_TEST("Baton Pass doesn't pass escape prevention secondary effect if it's used by the user");   // test/battle/move_effect_secondary/prevent_escape.c (Thousand Waves, Spirit Shackle, Anchor Shot)

// Unconfirmed by Bulbapedia, should be tested in-game:
// - Nightmare
// - Encore
// - Spotlight
// - Taunt
// - Throat Chop
// - Torment
// - Splinters
// - Power Boost
// - Power Drop
// - Guard Boost

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Baton Pass counts positive stages across the five combat stats")
{
    enum Move boost;
    PARAMETRIZE { boost = MOVE_SWORDS_DANCE; }
    PARAMETRIZE { boost = MOVE_IRON_DEFENSE; }
    PARAMETRIZE { boost = MOVE_AGILITY; }
    PARAMETRIZE { boost = MOVE_NASTY_PLOT; }
    PARAMETRIZE { boost = MOVE_AMNESIA; }
    PARAMETRIZE { boost = MOVE_CALM_MIND; }

    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, boost); }
        if (boost == MOVE_CALM_MIND)
            TURN { MOVE(opponent, MOVE_GROWL); }
        TURN { MOVE(player, MOVE_BATON_PASS, allowed: FALSE); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Baton Pass allows one Attack stage plus Accuracy")
{
    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HONE_CLAWS); }
        TURN { MOVE(player, MOVE_BATON_PASS); SEND_OUT(player, 1); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_ACC], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Baton Pass allows up to two Evasion stages with Accuracy")
{
    u32 evasion;
    PARAMETRIZE { evasion = 1; }
    PARAMETRIZE { evasion = 2; }

    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_HONE_CLAWS); MOVE(opponent, MOVE_GROWL); }
        TURN { MOVE(player, MOVE_DOUBLE_TEAM); }
        if (evasion == 2)
            TURN { MOVE(player, MOVE_DOUBLE_TEAM); }
        TURN { MOVE(player, MOVE_BATON_PASS); SEND_OUT(player, 1); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_ACC], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_EVASION], DEFAULT_STAT_STAGE + evasion);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Baton Pass blocks mixed boosts and three Evasion stages")
{
    bool32 mixed;
    PARAMETRIZE { mixed = TRUE; }
    PARAMETRIZE { mixed = FALSE; }

    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DOUBLE_TEAM); }
        if (mixed) {
            TURN { MOVE(player, MOVE_HONE_CLAWS); }
        } else {
            TURN { MOVE(player, MOVE_DOUBLE_TEAM); }
            TURN { MOVE(player, MOVE_DOUBLE_TEAM); }
        }
        TURN { MOVE(player, MOVE_BATON_PASS, allowed: FALSE); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Baton Pass allows multiple stages outside Restricted Mode or for opponents")
{
    bool32 restricted;
    PARAMETRIZE { restricted = FALSE; }
    PARAMETRIZE { restricted = TRUE; }

    GIVEN {
        if (restricted)
            FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        if (restricted) {
            TURN { MOVE(opponent, MOVE_SWORDS_DANCE); }
            TURN { MOVE(opponent, MOVE_BATON_PASS); SEND_OUT(opponent, 1); }
        } else {
            TURN { MOVE(player, MOVE_SWORDS_DANCE); }
            TURN { MOVE(player, MOVE_BATON_PASS); SEND_OUT(player, 1); }
        }
    } THEN {
        EXPECT_EQ((restricted ? opponent : player)->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 2);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Baton Pass rechecks boosts gained after selection")
{
    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        PLAYER(SPECIES_WYNAUT) { Speed(5); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(20); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_DECORATE); MOVE(player, MOVE_BATON_PASS); }
    } SCENE {
        MESSAGE("Restricted Path Baton Pass Limit: Passing these stats is unfair!");
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Restricted Baton Pass forces Struggle when no other move is usable")
{
    GIVEN {
        FLAG_SET(FLAG_RESTRICTED_MODE);
        PLAYER(SPECIES_WOBBUFFET) { MovesWithPP({MOVE_SWORDS_DANCE, 1}, {MOVE_BATON_PASS, 10}); }
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SWORDS_DANCE); }
        TURN { FORCED_MOVE(player); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_STRUGGLE, player);
    }
}
