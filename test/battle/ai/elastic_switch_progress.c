#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"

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
