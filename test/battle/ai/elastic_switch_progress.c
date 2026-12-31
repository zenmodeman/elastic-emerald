#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"
#include "battle_ai_switch.h"

AI_SINGLE_BATTLE_TEST("Elastic-tests: Skitty stays against Surskit when Attract or Fake Tears offers progress")
{
    enum Move first, second, third;
    PARAMETRIZE { first = MOVE_ATTRACT;    second = MOVE_CHARM;      third = MOVE_FAKE_TEARS; }
    PARAMETRIZE { first = MOVE_ATTRACT;    second = MOVE_CELEBRATE;  third = MOVE_SPLASH; }
    PARAMETRIZE { first = MOVE_FAKE_TEARS; second = MOVE_CELEBRATE;  third = MOVE_SPLASH; }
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

AI_SINGLE_BATTLE_TEST("Elastic-tests: Low damage alone does not send Cindy's Gimmighoul out against Dustox")
{
    PASSES_RANDOMLY(100, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHES | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_DUSTOX) { Level(10); Speed(20); Defense(30); MaxHP(40); HP(40); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_GIMMIGHOUL) {
            Level(8); Speed(10); Attack(8); Item(ITEM_AMULET_COIN); Ability(ABILITY_RATTLED); Moves(MOVE_PAY_DAY, MOVE_THIEF);
        }
        OPPONENT(SPECIES_COMBEE) {
            Level(8); Speed(18); SpAttack(15); Item(ITEM_HONEY); Ability(ABILITY_HONEY_GATHER); Moves(MOVE_GUST, MOVE_BUG_BITE);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_MOVES(opponent, MOVE_PAY_DAY, MOVE_THIEF); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Only the listed defensive side prompts a wall switch before recovery is revealed")
{
    enum Species species;
    enum Move attack;
    bool32 stalled;
    for (u32 i = 0; i < gAiDefensiveWallCount; i++)
    {
        PARAMETRIZE {
            species = gAiDefensiveWalls[i].species;
            attack = gAiDefensiveWalls[i].defense == STAT_DEF ? MOVE_TACKLE : MOVE_SWIFT;
            stalled = TRUE;
        }
        PARAMETRIZE {
            species = gAiDefensiveWalls[i].species;
            attack = gAiDefensiveWalls[i].defense == STAT_DEF ? MOVE_SWIFT : MOVE_PSYSHOCK;
            stalled = FALSE;
        }
    }
    PARAMETRIZE { species = SPECIES_DUSTOX; attack = MOVE_SWIFT; stalled = FALSE; }
    PARAMETRIZE { species = SPECIES_BLISSEY; attack = MOVE_SEISMIC_TOSS; stalled = FALSE; }
    PASSES_RANDOMLY(stalled ? 75 : 100, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_ABILITY_OMNISCIENCE);
        PLAYER(species) { Speed(100); Defense(100); SpDefense(100); MaxHP(300); HP(300); Moves(MOVE_SPLASH, MOVE_RECOVER); }
        OPPONENT(SPECIES_PIKACHU) { Level(50); Speed(50); Attack(80); SpAttack(80); Moves(attack); }
        OPPONENT(SPECIES_MACHAMP) { Level(100); Speed(60); Moves(MOVE_SEISMIC_TOSS); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_SPLASH);
            if (stalled)
                EXPECT_SWITCH(opponent, 1);
            else
                EXPECT_MOVE(opponent, attack);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Known recovery raises wall pressure only with a better replacement and no close finish")
{
    u64 flags = AI_FLAG_MOVE_OMNISCIENCE;
    u32 level = 80, hp = 96;
    bool32 stalled = FALSE;
    PARAMETRIZE { flags = 0; }
    PARAMETRIZE { stalled = TRUE; }
    PARAMETRIZE { level = 25; }
    PARAMETRIZE { hp = 45; }
    PASSES_RANDOMLY(stalled ? 50 : 100, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | flags);
        PLAYER(SPECIES_BLISSEY) { Speed(100); SpDefense(100); MaxHP(96); HP(hp); Moves(MOVE_SPLASH, MOVE_RECOVER); }
        OPPONENT(SPECIES_PIKACHU) { Level(50); Speed(50); SpAttack(100); Moves(MOVE_SWIFT); }
        OPPONENT(SPECIES_MACHAMP) { Level(level); Speed(60); Moves(MOVE_SEISMIC_TOSS); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_SPLASH);
            if (stalled)
                EXPECT_SWITCH(opponent, 1);
            else
                EXPECT_MOVE(opponent, MOVE_SWIFT);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Mega Slowbro allows physical attackers to stay with an effective armor bypass")
{
    enum Ability ability = ABILITY_MOLD_BREAKER;
    enum Move utility = MOVE_SPLASH;
    enum Item item = ITEM_NONE;
    bool32 stalled = FALSE;
    PARAMETRIZE { ability = ABILITY_MOLD_BREAKER; }
    PARAMETRIZE { ability = ABILITY_RIVALRY; utility = MOVE_GASTRO_ACID; }
    PARAMETRIZE { item = ITEM_ABILITY_SHIELD; stalled = TRUE; }
    PASSES_RANDOMLY(stalled ? 75 : 100, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_SLOWBRO_MEGA) { Ability(ABILITY_SHELL_ARMOR); Item(item); Speed(100); Defense(200); MaxHP(240); HP(240); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_AXEW) { Ability(ability); Level(50); Speed(50); Attack(80); Moves(MOVE_TACKLE, utility); }
        OPPONENT(SPECIES_MACHAMP) { Level(100); Speed(60); Moves(MOVE_SEISMIC_TOSS); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_SPLASH);
            if (stalled)
                EXPECT_SWITCH(opponent, 1);
            else
                EXPECT_MOVES(opponent, MOVE_TACKLE, utility);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Shell Armor and Battle Armor can turn Charm into a wall while Lucky Chant alone cannot")
{
    enum Species species = SPECIES_CLOYSTER;
    enum Ability ability = ABILITY_NONE;
    PARAMETRIZE { ability = ABILITY_SHELL_ARMOR; }
    PARAMETRIZE { ability = ABILITY_SKILL_LINK; }
    PARAMETRIZE { species = SPECIES_ARMALDO; ability = ABILITY_BATTLE_ARMOR; }
    if (ability != ABILITY_SKILL_LINK)
        PASSES_RANDOMLY(SHOULD_SWITCH_STALLED_PERCENTAGE, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_ABILITY_OMNISCIENCE);
        PLAYER(species) { Ability(ability); Speed(100); Defense(100); MaxHP(96); HP(96); Moves(MOVE_LUCKY_CHANT, MOVE_CHARM, MOVE_SPLASH); }
        OPPONENT(SPECIES_PIKACHU) { Level(50); Speed(50); Attack(100); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_MACHAMP) { Level(60); Speed(60); Moves(MOVE_SEISMIC_TOSS); }
    } WHEN {
        TURN { MOVE(player, MOVE_LUCKY_CHANT); EXPECT_MOVE(opponent, MOVE_TACKLE); }
        TURN { MOVE(player, MOVE_CHARM); EXPECT_MOVE(opponent, MOVE_TACKLE); }
        TURN {
            MOVE(player, MOVE_SPLASH);
            if (ability != ABILITY_SKILL_LINK)
                EXPECT_SWITCH(opponent, 1);
            else
                EXPECT_MOVE(opponent, MOVE_TACKLE);
        }
    } THEN {
        enum BattlerId user = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        EXPECT_EQ(gBattleMons[user].statStages[STAT_ATK], ability != ABILITY_SKILL_LINK ? DEFAULT_STAT_STAGE : DEFAULT_STAT_STAGE - 2);
        EXPECT(gSideStatuses[B_SIDE_PLAYER] & SIDE_STATUS_LUCKY_CHANT);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Overheat and repeated Superpower allow resets only after two matching stages")
{
    enum Move attack;
    bool32 reset;
    PARAMETRIZE { attack = MOVE_OVERHEAT; reset = FALSE; }
    PARAMETRIZE { attack = MOVE_OVERHEAT; reset = TRUE; }
    PARAMETRIZE { attack = MOVE_SUPERPOWER; reset = FALSE; }
    PARAMETRIZE { attack = MOVE_SUPERPOWER; reset = TRUE; }
    if (reset)
        PASSES_RANDOMLY(SHOULD_SWITCH_ATTACKING_STAT_MINUS_TWO_PERCENTAGE, 100, RNG_AI_SWITCH_STATS_LOWERED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); Speed(100); Defense(100); SpDefense(100); MaxHP(240); HP(240); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_PIKACHU) { Level(50); Speed(50); Attack(100); SpAttack(100); Moves(attack); }
        OPPONENT(SPECIES_MACHAMP) { Level(100); Speed(60); Moves(MOVE_SEISMIC_TOSS); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_MOVE(opponent, attack); }
        if (attack == MOVE_SUPERPOWER) {
            TURN { MOVE(player, MOVE_SPLASH); EXPECT_MOVE(opponent, attack); }
        }
        if (reset) {
            TURN { MOVE(player, MOVE_SPLASH); EXPECT_SWITCH(opponent, 1); }
        }
    } THEN {
        enum BattlerId user = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        enum Stat stat = attack == MOVE_SUPERPOWER ? STAT_ATK : STAT_SPATK;
        EXPECT_EQ(gBattleMons[user].statStages[stat], reset ? DEFAULT_STAT_STAGE : DEFAULT_STAT_STAGE - 2);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Revealing Recover changes the switch decision against Blissey")
{
    PASSES_RANDOMLY(50, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING);
        PLAYER(SPECIES_BLISSEY) { Speed(100); SpDefense(100); MaxHP(96); HP(96); Moves(MOVE_RECOVER, MOVE_SPLASH); }
        OPPONENT(SPECIES_PIKACHU) { Level(50); Speed(50); SpAttack(100); Moves(MOVE_SWIFT); }
        OPPONENT(SPECIES_MACHAMP) { Level(80); Speed(60); Moves(MOVE_SEISMIC_TOSS); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_MOVE(opponent, MOVE_SWIFT); }
        TURN { MOVE(player, MOVE_RECOVER); EXPECT_MOVE(opponent, MOVE_SWIFT); }
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_SWITCH(opponent, 1); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Effective Fake Tears or Toxic keeps a special attacker in against Chansey")
{
    enum Move utility;
    PARAMETRIZE { utility = MOVE_FAKE_TEARS; }
    PARAMETRIZE { utility = MOVE_TOXIC; }
    PASSES_RANDOMLY(100, 100, RNG_AI_SWITCH_STALLED);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_CHANSEY) { Speed(100); SpDefense(100); MaxHP(160); HP(160); Moves(MOVE_SPLASH); }
        OPPONENT(SPECIES_PIKACHU) { Level(50); Speed(50); SpAttack(100); Moves(MOVE_SWIFT, utility); }
        OPPONENT(SPECIES_MACHAMP) { Level(80); Speed(60); Moves(MOVE_SEISMIC_TOSS); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPLASH); EXPECT_MOVES(opponent, MOVE_SWIFT, utility); }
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
