#include "global.h"
#include "test/battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"
#include "battle_gimmick.h"

AI_SINGLE_BATTLE_TEST("Elastic-tests: singles may rescore Thunderbolt against a predicted player Tera")
{
    enum Type type;
    u32 chance;
    PARAMETRIZE { type = TYPE_GROUND; chance = PREDICT_PLAYER_IMMUNITY_CHANCE; }
    PARAMETRIZE { type = TYPE_GRASS; chance = PREDICT_PLAYER_RESIST_CHANCE; }
    PASSES_RANDOMLY(chance, 100, RNG_AI_PREDICT_GIMMICK_ATTACK);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ITEM_OMNISCIENCE);
        PLAYER(SPECIES_BLASTOISE) { TeraType(type); HP(200); MaxHP(200); SpDefense(100); Speed(10); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(50); SpAttack(100); Speed(20); Moves(MOVE_THUNDERBOLT, MOVE_ICE_BEAM); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_ICE_BEAM); }
    } THEN {
        EXPECT_EQ(GetActiveGimmick(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)), GIMMICK_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: predicted Tera Fighting adds hidden Drain Punch only inside the damage preview")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_ITEM_OMNISCIENCE | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_HYPNO) { Level(100); Attack(300); Speed(100); TeraType(TYPE_FIGHTING); Moves(MOVE_CELEBRATE, MOVE_DRAIN_PUNCH, MOVE_TERA_BLAST); }
        OPPONENT(SPECIES_SNORLAX) { HP(100); MaxHP(100); Defense(100); Speed(10); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        enum BattlerId foe = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        enum BattlerId user = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        enum Move moves[MAX_MON_MOVES];
        GetDamageMoves(foe, moves);
        EXPECT_EQ(moves[1], MOVE_NONE);
        EXPECT_EQ(moves[2], MOVE_NONE);
        EXPECT_EQ(AI_GetDamage(foe, user, 1, AI_DEFENDING, gAiLogicData), 0);
        struct PlayerGimmickPreview *saved = AI_BeginPlayerGimmickPreview(user);
        EXPECT(saved != NULL);
        GetDamageMoves(foe, moves);
        EXPECT_EQ(moves[1], MOVE_DRAIN_PUNCH);
        EXPECT_EQ(moves[2], MOVE_TERA_BLAST);
        EXPECT_EQ(GetMovesArray(foe)[1], MOVE_NONE);
        EXPECT_EQ(GetNoOfHitsToKOBattler(foe, user, 1, AI_DEFENDING, CONSIDER_ENDURE), 1);
        AI_EndPlayerGimmickPreview(user, saved);
        EXPECT_EQ(GetActiveGimmick(foe), GIMMICK_NONE);
        EXPECT_EQ(AI_GetDamage(foe, user, 1, AI_DEFENDING, gAiLogicData), 0);
        GetDamageMoves(foe, moves);
        EXPECT_EQ(moves[1], MOVE_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: predicted Mega Pinsir infers Aerilate STAB and restores its base form")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_ITEM_OMNISCIENCE | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_PINSIR) { Item(ITEM_PINSIRITE); Moves(MOVE_CELEBRATE, MOVE_BODY_SLAM, MOVE_GIGA_IMPACT); }
        OPPONENT(SPECIES_GENGAR) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        enum BattlerId foe = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        enum BattlerId user = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        enum Ability original = gAiLogicData->abilities[foe];
        u32 speed = gAiLogicData->speedStats[foe];
        enum Move moves[MAX_MON_MOVES];
        struct PlayerGimmickPreview *saved = AI_BeginPlayerGimmickPreview(user);
        EXPECT(saved != NULL);
        EXPECT_EQ(gBattleMons[foe].species, SPECIES_PINSIR_MEGA);
        EXPECT_EQ(gAiLogicData->abilities[foe], ABILITY_AERILATE);
        GetDamageMoves(foe, moves);
        EXPECT_EQ(moves[1], MOVE_BODY_SLAM);
        EXPECT_EQ(moves[2], MOVE_NONE);
        EXPECT_EQ(GetMovesArray(foe)[1], MOVE_NONE);
        EXPECT(AI_GetDamage(foe, user, 1, AI_DEFENDING, gAiLogicData) > 0);
        AI_EndPlayerGimmickPreview(user, saved);
        EXPECT_EQ(gBattleMons[foe].species, SPECIES_PINSIR);
        EXPECT_EQ(gAiLogicData->abilities[foe], original);
        EXPECT_EQ(gAiLogicData->speedStats[foe], speed);
        EXPECT_EQ(GetActiveGimmick(foe), GIMMICK_NONE);
        GetDamageMoves(foe, moves);
        EXPECT_EQ(moves[1], MOVE_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: fast-KO gimmick previews respect projected turn order and restore state")
{
    u32 playerSpeed;
    bool32 trickRoom, faster;
    PARAMETRIZE { playerSpeed = 10; trickRoom = FALSE; faster = FALSE; }
    PARAMETRIZE { playerSpeed = 20; trickRoom = FALSE; faster = FALSE; }
    PARAMETRIZE { playerSpeed = 30; trickRoom = FALSE; faster = TRUE; }
    PARAMETRIZE { playerSpeed = 10; trickRoom = TRUE;  faster = TRUE; }
    PARAMETRIZE { playerSpeed = 30; trickRoom = TRUE;  faster = FALSE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_ITEM_OMNISCIENCE);
        PLAYER(SPECIES_BLASTOISE) { HP(999); MaxHP(999); SpDefense(300); Speed(playerSpeed); TeraType(TYPE_GROUND); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(20); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        enum BattlerId playerId = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        enum BattlerId opponentId = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        u32 playerSpeedBefore = gAiLogicData->speedStats[playerId];
        u32 opponentSpeedBefore = gAiLogicData->speedStats[opponentId];
        u32 damageBefore = AI_GetDamage(opponentId, playerId, 0, AI_ATTACKING, gAiLogicData);
        EXPECT_EQ(playerSpeedBefore, playerSpeed);
        EXPECT_EQ(opponentSpeedBefore, 20);
        if (trickRoom)
            gFieldStatuses |= STATUS_FIELD_TRICK_ROOM;
        struct PlayerGimmickPreview *saved = AI_BeginFastKoPlayerGimmickPreview(opponentId);
        EXPECT_EQ(saved != NULL, faster);
        if (saved != NULL)
            AI_EndPlayerGimmickPreview(opponentId, saved);
        EXPECT_EQ(GetActiveGimmick(playerId), GIMMICK_NONE);
        EXPECT_EQ(gAiLogicData->speedStats[playerId], playerSpeedBefore);
        EXPECT_EQ(gAiLogicData->speedStats[opponentId], opponentSpeedBefore);
        EXPECT_EQ(AI_GetDamage(opponentId, playerId, 0, AI_ATTACKING, gAiLogicData), damageBefore);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: rejected fast-KO Mega preview restores form and ability")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_ITEM_OMNISCIENCE);
        PLAYER(SPECIES_PINSIR) { Level(5); Speed(10); Item(ITEM_PINSIRITE); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(1000); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        enum BattlerId playerId = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        enum BattlerId opponentId = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        enum Ability ability = gAiLogicData->abilities[playerId];
        u32 speed = gAiLogicData->speedStats[playerId];
        EXPECT(AI_BeginFastKoPlayerGimmickPreview(opponentId) == NULL);
        EXPECT_EQ(gBattleMons[playerId].species, SPECIES_PINSIR);
        EXPECT_EQ(gAiLogicData->abilities[playerId], ability);
        EXPECT_EQ(gAiLogicData->speedStats[playerId], speed);
        EXPECT_EQ(GetActiveGimmick(playerId), GIMMICK_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: predicting Tera Ground Slaking sends a Ground immunity past an unsafe replacement")
{
    PASSES_RANDOMLY(PREDICT_PLAYER_FAST_KO_CHANCE, 100, RNG_AI_PREDICT_GIMMICK_KO);
    GIVEN {
        WITH_CONFIG(SHOULD_SWITCH_HASBADODDS_PERCENTAGE, 100);
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_ITEM_OMNISCIENCE | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_SLAKING) { Level(100); Attack(300); Speed(100); HP(500); MaxHP(500); Defense(100); TeraType(TYPE_GROUND); Moves(MOVE_CELEBRATE, MOVE_EARTHQUAKE); }
        OPPONENT(SPECIES_SNORLAX) { Level(100); Attack(300); HP(100); MaxHP(100); Defense(100); Speed(10); Moves(MOVE_BODY_SLAM); }
        OPPONENT(SPECIES_AGGRON) { HP(100); MaxHP(100); Defense(100); Speed(10); Moves(MOVE_BRICK_BREAK); }
        OPPONENT(SPECIES_SWELLOW) { Speed(150); Moves(MOVE_AERIAL_ACE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_SWITCH(opponent, 2); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: a predicted fast KO does not escape below the HP threshold")
{
    PASSES_RANDOMLY(100, 100, RNG_AI_PREDICT_GIMMICK_KO);
    GIVEN {
        WITH_CONFIG(SHOULD_SWITCH_HASBADODDS_PERCENTAGE, 100);
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_ITEM_OMNISCIENCE | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_SLAKING) { Level(100); Attack(300); Speed(100); HP(500); MaxHP(500); Defense(100); TeraType(TYPE_GROUND); Moves(MOVE_CELEBRATE, MOVE_EARTHQUAKE); }
        OPPONENT(SPECIES_SNORLAX) { Level(100); Attack(300); HP(79); MaxHP(100); Defense(100); Speed(10); Moves(MOVE_BODY_SLAM); }
        OPPONENT(SPECIES_SWELLOW) { Speed(150); Moves(MOVE_AERIAL_ACE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_BODY_SLAM); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: a predicted fast KO can escape at the exact HP threshold")
{
    PASSES_RANDOMLY(PREDICT_PLAYER_FAST_KO_CHANCE, 100, RNG_AI_PREDICT_GIMMICK_KO);
    GIVEN {
        WITH_CONFIG(SHOULD_SWITCH_HASBADODDS_PERCENTAGE, 100);
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_SWITCHING | AI_FLAG_ITEM_OMNISCIENCE | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_SLAKING) { Level(100); Attack(300); Speed(100); HP(500); MaxHP(500); Defense(100); TeraType(TYPE_GROUND); Moves(MOVE_CELEBRATE, MOVE_EARTHQUAKE); }
        OPPONENT(SPECIES_SNORLAX) { Level(100); Attack(300); HP(80); MaxHP(100); Defense(100); Speed(10); Moves(MOVE_BODY_SLAM); }
        OPPONENT(SPECIES_SWELLOW) { Speed(150); Moves(MOVE_AERIAL_ACE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_SWITCH(opponent, 1); }
    }
}
