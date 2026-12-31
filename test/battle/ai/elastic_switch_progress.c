#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"

AI_SINGLE_BATTLE_TEST("Elastic-tests: Skitty stays against Surskit when Attract or Fake Tears offers progress")
{
    enum Move first, second, third;
    PARAMETRIZE { first = MOVE_ATTRACT;    second = MOVE_CHARM;      third = MOVE_FAKE_TEARS; }
    PARAMETRIZE { first = MOVE_ATTRACT;    second = MOVE_CELEBRATE;  third = MOVE_SPLASH; }
    PARAMETRIZE { first = MOVE_FAKE_TEARS; second = MOVE_CELEBRATE;  third = MOVE_SPLASH; }
    PASSES_RANDOMLY(100, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_ABILITY_OMNISCIENCE | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_SURSKIT) {
            Gender(MON_MALE); Level(9); Speed(20); MaxHP(28); HP(28); SpDefense(21); Moves(MOVE_SPLASH);
        }
        OPPONENT(SPECIES_SKITTY) {
            Gender(MON_FEMALE); Ability(ABILITY_CUTE_CHARM); Item(ITEM_ORAN_BERRY);
            Level(9); Speed(16); SpAttack(12); Moves(first, second, third, MOVE_WATER_PULSE);
        }
        OPPONENT(SPECIES_STUFFUL) { Gender(MON_MALE); Ability(ABILITY_CUTE_CHARM); Level(9); Speed(15); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_SPLASH);
            SCORE_GT_VAL(opponent, first, AI_SCORE_DEFAULT);
            if (third == MOVE_FAKE_TEARS)
                EXPECT_MOVES(opponent, MOVE_ATTRACT, MOVE_FAKE_TEARS, MOVE_WATER_PULSE);
            else
                EXPECT_MOVES(opponent, first, MOVE_WATER_PULSE);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Ineligible Attract and Fake Tears with only fixed damage allow stalled switching")
{
    PASSES_RANDOMLY(SHOULD_SWITCH_STALLED_PERCENTAGE, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_ABILITY_OMNISCIENCE);
        PLAYER(SPECIES_BLISSEY) { Gender(MON_FEMALE); Speed(100); MaxHP(192); HP(192); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_SKITTY) {
            Gender(MON_FEMALE); Ability(ABILITY_CUTE_CHARM); Level(31); Speed(50);
            Moves(MOVE_ATTRACT, MOVE_FAKE_TEARS, MOVE_SEISMIC_TOSS);
        }
        OPPONENT(SPECIES_MACHAMP) { Speed(60); Moves(MOVE_BRICK_BREAK); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_SWITCH(opponent, 1); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Neutral setup scores prevent stalled switching only when one use breaks the wall")
{
    enum Move setup;
    enum Ability ability = ABILITY_DAMP;
    enum Item item = ITEM_NONE;
    u32 hp = 180;
    bool32 stalled = FALSE;
    PARAMETRIZE { setup = MOVE_SWORDS_DANCE; }
    PARAMETRIZE { setup = MOVE_SCREECH; }
    PARAMETRIZE { setup = MOVE_SWORDS_DANCE; ability = ABILITY_UNAWARE; stalled = TRUE; }
    PARAMETRIZE { setup = MOVE_SCREECH; ability = ABILITY_UNAWARE; }
    PARAMETRIZE { setup = MOVE_SCREECH; item = ITEM_CLEAR_AMULET; stalled = TRUE; }
    PARAMETRIZE { setup = MOVE_NASTY_PLOT; stalled = TRUE; }
    PARAMETRIZE { setup = MOVE_SCREECH; hp = 240; stalled = TRUE; }
    PASSES_RANDOMLY(stalled ? SHOULD_SWITCH_STALLED_PERCENTAGE : 100, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        // Tackle misses 30 even on a critical hit. A two-stage change clears
        // 30 but falls short of 40. Seismic Toss denies a full setup KO.
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_QUAGSIRE) {
            Ability(ability); Item(item); Level(20); Speed(10); Defense(100);
            MaxHP(hp); HP(hp); Moves(MOVE_SEISMIC_TOSS);
        }
        OPPONENT(SPECIES_PIKACHU) {
            Level(50); Speed(20); Attack(100); MaxHP(60); HP(60); Moves(setup, MOVE_TACKLE);
        }
        OPPONENT(SPECIES_VENUSAUR) { Level(50); Speed(60); Moves(MOVE_ENERGY_BALL); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_SEISMIC_TOSS);
            if (stalled)
                EXPECT_SWITCH(opponent, 1);
            else {
                SCORE_EQ_VAL(opponent, setup, AI_SCORE_DEFAULT);
                EXPECT_MOVE(opponent, MOVE_TACKLE);
            }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Fixed damage must cover passive healing and the remaining six-hit threshold")
{
    enum Item item;
    u32 level;
    bool32 stalled = FALSE;
    PARAMETRIZE { item = ITEM_NONE; level = 31; stalled = TRUE; }
    PARAMETRIZE { item = ITEM_NONE; level = 32; stalled = FALSE; }
    PARAMETRIZE { item = ITEM_LEFTOVERS; level = 43; stalled = TRUE; }
    PARAMETRIZE { item = ITEM_LEFTOVERS; level = 44; stalled = FALSE; }
    if (stalled)
        PASSES_RANDOMLY(SHOULD_SWITCH_STALLED_PERCENTAGE, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_ITEM_OMNISCIENCE);
        PLAYER(SPECIES_BLISSEY) { Speed(100); MaxHP(192); HP(192); Item(item); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_PIKACHU) { Speed(50); Level(level); Moves(MOVE_SEISMIC_TOSS); }
        OPPONENT(SPECIES_MACHAMP) { Speed(60); Moves(MOVE_BRICK_BREAK); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_SPLASH);
            if (stalled)
                EXPECT_SWITCH(opponent, 1);
            else
                EXPECT_MOVE(opponent, MOVE_SEISMIC_TOSS);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Only known recovery raises the progress threshold and a finishing hit still counts")
{
    u32 hp, level;
    u64 flags;
    bool32 stalled = FALSE;
    PARAMETRIZE { hp = 192; level = 63; flags = 0; stalled = FALSE; }
    PARAMETRIZE { hp = 192; level = 63; flags = AI_FLAG_MOVE_OMNISCIENCE; stalled = TRUE; }
    PARAMETRIZE { hp = 192; level = 64; flags = AI_FLAG_MOVE_OMNISCIENCE; stalled = FALSE; }
    PARAMETRIZE { hp = 40; level = 40; flags = AI_FLAG_MOVE_OMNISCIENCE; stalled = FALSE; }
    if (stalled)
        PASSES_RANDOMLY(SHOULD_SWITCH_STALLED_PERCENTAGE, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | flags);
        PLAYER(SPECIES_BLISSEY) { Speed(100); MaxHP(192); HP(hp); Moves(MOVE_SPLASH, MOVE_RECOVER); }
        OPPONENT(SPECIES_PIKACHU) { Speed(50); Level(level); Moves(MOVE_SEISMIC_TOSS); }
        OPPONENT(SPECIES_MACHAMP) { Speed(60); Moves(MOVE_BRICK_BREAK); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_SPLASH);
            if (stalled)
                EXPECT_SWITCH(opponent, 1);
            else
                EXPECT_MOVE(opponent, MOVE_SEISMIC_TOSS);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Shell Armor can turn Charm into a wall while Lucky Chant alone cannot")
{
    enum Ability ability = ABILITY_NONE;
    PARAMETRIZE { ability = ABILITY_SHELL_ARMOR; }
    PARAMETRIZE { ability = ABILITY_SKILL_LINK; }
    if (ability == ABILITY_SHELL_ARMOR)
        PASSES_RANDOMLY(SHOULD_SWITCH_STALLED_PERCENTAGE, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_ABILITY_OMNISCIENCE);
        PLAYER(SPECIES_CLOYSTER) { Ability(ability); Speed(100); Defense(100); MaxHP(96); HP(96); Moves(MOVE_LUCKY_CHANT, MOVE_CHARM, MOVE_SPLASH); }
        OPPONENT(SPECIES_PIKACHU) { Level(50); Speed(50); Attack(100); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_MACHAMP) { Speed(60); Moves(MOVE_BRICK_BREAK); }
    } WHEN {
        TURN { MOVE(player, MOVE_LUCKY_CHANT); EXPECT_MOVE(opponent, MOVE_TACKLE); }
        TURN { MOVE(player, MOVE_CHARM); EXPECT_MOVE(opponent, MOVE_TACKLE); }
        TURN {
            MOVE(player, MOVE_SPLASH);
            if (ability == ABILITY_SHELL_ARMOR)
                EXPECT_SWITCH(opponent, 1);
            else
                EXPECT_MOVE(opponent, MOVE_TACKLE);
        }
    } THEN {
        EXPECT(gSideStatuses[B_SIDE_PLAYER] & SIDE_STATUS_LUCKY_CHANT);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Overheat permits resetting Special Attack even with sufficient critical damage")
{
    PASSES_RANDOMLY(SHOULD_SWITCH_ATTACKING_STAT_MINUS_TWO_PERCENTAGE, 100, RNG_AI_SWITCH_STATS_LOWERED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING);
        PLAYER(SPECIES_BLISSEY) { Speed(100); SpDefense(100); MaxHP(240); HP(240); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_PIKACHU) { Level(50); Speed(50); Attack(150); SpAttack(100); Moves(MOVE_OVERHEAT); }
        OPPONENT(SPECIES_MACHAMP) { Speed(60); Moves(MOVE_BRICK_BREAK); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_MOVE(opponent, MOVE_OVERHEAT); }
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_SWITCH(opponent, 1); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Shinx does not switch to Litleo just to resist a second Ember")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_TORCHIC) { Level(7); Gender(MON_MALE); Speed(12); Defense(11); SpAttack(14); MaxHP(24); HP(24); Moves(MOVE_EMBER); }
        OPPONENT(SPECIES_SHINX) { Level(5); Gender(MON_MALE); Ability(ABILITY_RIVALRY); Speed(9); Attack(10); SpDefense(12); MaxHP(22); HP(22); Moves(MOVE_QUICK_ATTACK); }
        OPPONENT(SPECIES_LITLEO) { Level(6); Ability(ABILITY_RIVALRY); Speed(10); Moves(MOVE_TACKLE); }
    } WHEN {
        // A burn can independently trigger a switch for insufficient damage.
        TURN { MOVE(player, MOVE_EMBER, secondaryEffect: FALSE); EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK); }
        TURN { MOVE(player, MOVE_EMBER); EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: A committed fast KO threat cannot trigger another escape through Storm Drain")
{
    GIVEN {
        WITH_CONFIG(B_REDIRECT_ABILITY_IMMUNITY, GEN_5);
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING);
        PLAYER(SPECIES_SQUIRTLE) { Level(50); Speed(100); SpAttack(100); MaxHP(240); HP(240); Moves(MOVE_SURF, MOVE_SPLASH); }
        OPPONENT(SPECIES_PIKACHU) { Level(50); Speed(50); SpDefense(100); MaxHP(90); HP(90); Moves(MOVE_DRAGON_RAGE); }
        OPPONENT(SPECIES_GASTRODON) { Speed(60); Ability(ABILITY_STORM_DRAIN); Moves(MOVE_EARTH_POWER); }
    } WHEN {
        TURN { MOVE(player, MOVE_SURF); EXPECT_MOVE(opponent, MOVE_DRAGON_RAGE); }
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_MOVE(opponent, MOVE_DRAGON_RAGE); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: An ineffective attack cannot mask a faster lethal attack")
{
    PASSES_RANDOMLY(SHOULD_SWITCH_HASBADODDS_PERCENTAGE, 100, RNG_AI_SWITCH_HASBADODDS);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_MEWTWO) { Level(100); Speed(100); SpAttack(400); Moves(MOVE_TACKLE, MOVE_PSYCHIC, MOVE_SPLASH); }
        OPPONENT(SPECIES_GASTLY) { Speed(50); MaxHP(100); HP(100); SpDefense(100); Moves(MOVE_SHADOW_BALL); }
        OPPONENT(SPECIES_TYRANITAR) { Speed(60); Defense(250); Moves(MOVE_CRUNCH); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_SWITCH(opponent, 1); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: One HP alone does not imply an incoming fast KO")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_MEWTWO) { Speed(100); MaxHP(120); HP(120); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_GASTLY) { Speed(50); MaxHP(1); HP(1); Moves(MOVE_DRAGON_RAGE); }
        OPPONENT(SPECIES_TYRANITAR) { Speed(60); Moves(MOVE_CRUNCH); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_MOVE(opponent, MOVE_DRAGON_RAGE); }
    }
}
