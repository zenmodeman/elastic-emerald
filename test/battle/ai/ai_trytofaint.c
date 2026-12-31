#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"

AI_SINGLE_BATTLE_TEST("Elastic-tests: AI estimates ordinary multi-hit attacks without assuming five hits")
{
    enum Ability ability;
    enum Item item;
    u64 flags;
    u32 roll, expectedHitsTimesTwo;
    PARAMETRIZE { ability = ABILITY_SAND_VEIL; item = ITEM_NORMAL_GEM; flags = 0;                    roll = AI_ROLL_MAX;    expectedHitsTimesTwo = 6; }
    PARAMETRIZE { ability = ABILITY_SAND_VEIL; item = ITEM_LOADED_DICE; flags = 0;                  roll = AI_ROLL_MAX;    expectedHitsTimesTwo = 9; }
    PARAMETRIZE { ability = ABILITY_SKILL_LINK; item = ITEM_NONE; flags = 0;                        roll = AI_ROLL_MAX;    expectedHitsTimesTwo = 10; }
    PARAMETRIZE { ability = ABILITY_SAND_VEIL; item = ITEM_NORMAL_GEM; flags = AI_FLAG_RISKY;       roll = AI_ROLL_MAX;    expectedHitsTimesTwo = 10; }
    PARAMETRIZE { ability = ABILITY_SAND_VEIL; item = ITEM_NORMAL_GEM; flags = AI_FLAG_CONSERVATIVE; roll = AI_ROLL_MAX;   expectedHitsTimesTwo = 0; }
    PARAMETRIZE { ability = ABILITY_SAND_VEIL; item = ITEM_NORMAL_GEM; flags = 0;                    roll = AI_ROLL_MEDIAN; expectedHitsTimesTwo = 0; }
    GIVEN {
        WITH_CONFIG(AI_ROLL_ATTACKING, roll);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | flags);
        PLAYER(SPECIES_DUSTOX) {
            Level(10); Speed(10); MaxHP(11); HP(11); Defense(40); Ability(ABILITY_SHIELD_DUST);
            Moves(MOVE_PROTECT);
        }
        OPPONENT(SPECIES_SANDSHREW) {
            Level(10); Speed(20); Attack(20); Ability(ability); Item(item); Moves(MOVE_FURY_SWIPES);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_PROTECT); }
    } THEN {
        enum BattlerId atk = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        enum BattlerId def = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        struct SimulatedDamage damage = gAiLogicData->simulatedDmg[atk][def][0];
        u32 estimate = AI_GetDamage(atk, def, 0, AI_ATTACKING, gAiLogicData);

        EXPECT_GT(damage.maximum, 0);
        if (flags == AI_FLAG_CONSERVATIVE)
            EXPECT_EQ(estimate, damage.minimum);
        else if (roll == AI_ROLL_MEDIAN)
            EXPECT_EQ(estimate, damage.median);
        else
            EXPECT_EQ(estimate, (damage.maximum / 5) * expectedHitsTimesTwo / 2);
        if (ability == ABILITY_SAND_VEIL && item == ITEM_NORMAL_GEM && !flags && roll == AI_ROLL_MAX)
        {
            EXPECT_GT(damage.maximum, gBattleMons[def].hp);
            EXPECT_LT(estimate, gBattleMons[def].hp);
            EXPECT(!CanAIFaintTarget(atk, def, 1));
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: AI retains the maximum roll for single and fixed-hit attacks")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SCRATCH; }
    PARAMETRIZE { move = MOVE_DOUBLE_KICK; }
    GIVEN {
        WITH_CONFIG(AI_ROLL_ATTACKING, AI_ROLL_MAX);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_DUSTOX) { Speed(10); MaxHP(200); HP(200); Ability(ABILITY_SHIELD_DUST); Moves(MOVE_PROTECT); }
        OPPONENT(SPECIES_SANDSHREW) { Speed(20); Ability(ABILITY_SAND_VEIL); Moves(move); }
    } WHEN {
        TURN { MOVE(player, MOVE_PROTECT); }
    } THEN {
        enum BattlerId atk = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        enum BattlerId def = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        u32 maximum = gAiLogicData->simulatedDmg[atk][def][0].maximum;
        EXPECT_GT(maximum, 0);
        EXPECT_EQ(AI_GetDamage(atk, def, 0, AI_ATTACKING, gAiLogicData), maximum);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: multi-hit estimates respect minimum damage on every hit")
{
    GIVEN {
        WITH_CONFIG(AI_ROLL_ATTACKING, AI_ROLL_MAX);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_GEODUDE) { Speed(10); MaxHP(200); HP(200); Defense(999); Moves(MOVE_PROTECT); }
        OPPONENT(SPECIES_SANDSHREW) {
            Level(1); Speed(20); Attack(1); Status1(STATUS1_BURN);
            Ability(ABILITY_SAND_VEIL); Moves(MOVE_FURY_SWIPES);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_PROTECT); }
    } THEN {
        enum BattlerId atk = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        enum BattlerId def = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        struct SimulatedDamage damage = gAiLogicData->simulatedDmg[atk][def][0];
        EXPECT_EQ(damage.minimum, 2);
        EXPECT_EQ(damage.maximum, 5);
        EXPECT_EQ(AI_GetDamage(atk, def, 0, AI_ATTACKING, gAiLogicData), 3);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: multi-hit estimates preserve type immunity")
{
    GIVEN {
        WITH_CONFIG(AI_ROLL_ATTACKING, AI_ROLL_MAX);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_SHUPPET) { Ability(ABILITY_INSOMNIA); Speed(10); MaxHP(100); HP(100); Moves(MOVE_PROTECT); }
        OPPONENT(SPECIES_SANDSHREW) { Ability(ABILITY_SAND_VEIL); Speed(20); Moves(MOVE_FURY_SWIPES); }
    } WHEN {
        TURN { MOVE(player, MOVE_PROTECT); }
    } THEN {
        enum BattlerId atk = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        enum BattlerId def = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        EXPECT_EQ(AI_GetDamage(atk, def, 0, AI_ATTACKING, gAiLogicData), 0);
    }
}

AI_SINGLE_BATTLE_TEST("AI prefers priority moves if it's slower and can kill target")
{
    GIVEN {
        ASSUME(GetMovePriority(MOVE_QUICK_ATTACK) == 1);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Speed(100); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1); Moves(MOVE_QUICK_ATTACK, MOVE_STRENGTH); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK); SEND_OUT(player, 1); }
    } SCENE {
        MESSAGE("Wobbuffet fainted!");
    }
}

AI_SINGLE_BATTLE_TEST("AI will choose a random move if it's faster and can kill target")
{
    GIVEN {
        ASSUME(GetMovePriority(MOVE_QUICK_ATTACK) == 1);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Speed(1); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); Moves(MOVE_QUICK_ATTACK, MOVE_STRENGTH); }
    } WHEN {
        TURN { EXPECT_MOVES(opponent, MOVE_QUICK_ATTACK, MOVE_STRENGTH); SEND_OUT(player, 1); }
    } SCENE {
        MESSAGE("Wobbuffet fainted!");
    }
}

AI_SINGLE_BATTLE_TEST("AI will choose a priority move if it is slower then the target and will be killed")
{
    GIVEN {
        ASSUME(GetMovePriority(MOVE_QUICK_ATTACK) == 1);
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(60); Speed(1); Moves(MOVE_QUICK_ATTACK, MOVE_STRENGTH); }
    } WHEN {
        TURN { MOVE(player, MOVE_STRENGTH); EXPECT_MOVE(opponent, MOVE_STRENGTH); }
        TURN { MOVE(player, MOVE_STRENGTH); EXPECT_MOVE(opponent, MOVE_QUICK_ATTACK); }
    } SCENE {
        MESSAGE("The opposing Wobbuffet fainted!");
    }
}

AI_SINGLE_BATTLE_TEST("AI sees Loaded Dice damage increase from multi hit moves")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET) { HP(44); }
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_LOADED_DICE); Moves(MOVE_SEED_BOMB, MOVE_BULLET_SEED); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_BULLET_SEED); }
    } SCENE {
        MESSAGE("Wobbuffet fainted!");
    }
}

AI_SINGLE_BATTLE_TEST("AI sees Parental Bond killing through sturdy")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | AI_FLAG_CHECK_VIABILITY);
        PLAYER(SPECIES_MAGNEZONE){ Level(64); Ability(ABILITY_STURDY); Moves(MOVE_TACKLE, MOVE_LIGHT_SCREEN); }
        OPPONENT(SPECIES_KANGASKHAN_MEGA){ Level(64); Moves(MOVE_DRAIN_PUNCH, MOVE_TAUNT); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_TACKLE);
            EXPECT_MOVE(opponent, MOVE_DRAIN_PUNCH); // AI should see drain punch as a kill due to multi hit, outscoring taunt
        }
    }
}

