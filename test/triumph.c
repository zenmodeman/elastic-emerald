#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "event_data.h"
#include "test/test.h"

static void SetUpTriumphBattle(u8 playerLevel, u8 opponentLevel)
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, playerLevel, 0, OTID_STRUCT_PLAYER_ID);
    memset(gBattleMons, 0, sizeof(gBattleMons));
    memset(gBattlerPartyIndexes, 0, sizeof(gBattlerPartyIndexes));
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    gBattlersCount = 2;
    gAbsentBattlerFlags = 0;
    gBattleTriumphPartyMask = 0;
    gBattleTriumphEligible = TRUE;
    gBattlerPositions[0] = B_POSITION_PLAYER_LEFT;
    gBattlerPositions[1] = B_POSITION_OPPONENT_LEFT;
    gBattlerPositions[2] = B_POSITION_PLAYER_RIGHT;
    gBattlerPositions[3] = B_POSITION_OPPONENT_RIGHT;
    gBattleMons[0].species = SPECIES_WOBBUFFET;
    gBattleMons[0].level = playerLevel;
    gBattleMons[1].species = SPECIES_ZIGZAGOON;
    gBattleMons[1].level = opponentLevel;
}

static void SetUpTriumphAward(u32 triumph)
{
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 20, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH, &triumph);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    gBattleTriumphEligible = TRUE;
    gBattleTriumphPartyMask = 1;
    TRAINER_BATTLE_PARAM.opponentA = TRAINER_CALVIN_1;
    TRAINER_BATTLE_PARAM.opponentB = TRAINER_NONE;
}

TEST("Elastic-tests: Triumph credits Huey KO to a level 23 singles battler")
{
    SetUpTriumphBattle(23, 20);
    // Preserve the four-slot layout used by the battle engine while retaining
    // a singles battle. Inactive slots must not make attribution ambiguous.
    gBattlersCount = MAX_BATTLERS_COUNT;
    gAbsentBattlerFlags = (1u << 2) | (1u << 3);

    TryMarkBattleTriumph(0, 1, gBattlerPartyIndexes[0]);
    gBattleMons[1].level = 21;
    TryMarkBattleTriumph(0, 1, gBattlerPartyIndexes[0]);

    EXPECT_EQ(gBattleTriumphPartyMask, 1);
}

TEST("Elastic-tests: Triumph rejects opponents more than five levels lower")
{
    SetUpTriumphBattle(21, 15);

    TryMarkBattleTriumph(0, 1, gBattlerPartyIndexes[0]);

    EXPECT_EQ(gBattleTriumphPartyMask, 0);
}

TEST("Elastic-tests: Triumph doubles credit follows the direct attacker")
{
    SetUpTriumphBattle(20, 20);
    gBattlersCount = 4;
    gBattleTypeFlags |= BATTLE_TYPE_DOUBLE;
    gBattleMons[2].species = SPECIES_WOBBUFFET;
    gBattleMons[2].level = 20;
    gBattlerPartyIndexes[2] = 1;

    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_WOBBUFFET, 20, 0, OTID_STRUCT_PLAYER_ID);
    TryMarkBattleTriumph(2, 1, gBattlerPartyIndexes[2]);
    EXPECT_EQ(gBattleTriumphPartyMask, 1 << 1);
}

TEST("Elastic-tests: Triumph direct attacker earns credit against a higher-level opponent")
{
    SetUpTriumphBattle(20, 22);
    gBattlersCount = 4;
    gBattleTypeFlags |= BATTLE_TYPE_DOUBLE;
    gBattleMons[2].species = SPECIES_WOBBUFFET;
    gBattleMons[2].level = 20;
    gBattlerPartyIndexes[2] = 1;

    TryMarkBattleTriumph(0, 1, gBattlerPartyIndexes[0]);

    EXPECT_EQ(gBattleTriumphPartyMask, 1);
}

TEST("Elastic-tests: Triumph awards marked Pokemon after a first trainer victory")
{
    SetUpTriumphAward(0);

    AwardBattleTriumphs();

    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), 1);
    EXPECT_EQ(gBattleTriumphPartyMask, 0);
    EXPECT_EQ(gBattleTriumphEligible, FALSE);
}

TEST("Elastic-tests: Triumph persists after eligibility marking and victory award")
{
    SetUpTriumphBattle(20, 20);
    TRAINER_BATTLE_PARAM.opponentA = TRAINER_CALVIN_1;
    TRAINER_BATTLE_PARAM.opponentB = TRAINER_NONE;

    TryMarkBattleTriumph(0, 1, gBattlerPartyIndexes[0]);
    EXPECT_EQ(gBattleTriumphPartyMask, 1);
    AwardBattleTriumphs();

    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), 1);
}

TEST("Elastic-tests: Triumph uses first-time eligibility captured before victory flags change")
{
    SetUpTriumphAward(0);
    FlagSet(TRAINER_FLAGS_START + TRAINER_CALVIN_1);

    AwardBattleTriumphs();

    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), 1);
}

TEST("Elastic-tests: Triumph cannot be farmed from defeated trainers")
{
    SetUpTriumphAward(4);
    FlagSet(TRAINER_FLAGS_START + TRAINER_CALVIN_1);
    gBattleTriumphEligible = FALSE;

    AwardBattleTriumphs();

    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), 4);
    EXPECT_EQ(gBattleTriumphPartyMask, 0);
    EXPECT_EQ(gBattleTriumphEligible, FALSE);
}

TEST("Elastic-tests: Triumph excludes facilities and caps ordinary counts at thirty")
{
    SetUpTriumphAward(MAX_TRIUMPH_COUNT);
    AwardBattleTriumphs();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), MAX_TRIUMPH_COUNT);

    SetUpTriumphAward(9);
    gBattleTypeFlags |= BATTLE_TYPE_FRONTIER;
    AwardBattleTriumphs();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), 9);
}

TEST("Elastic-tests: Triumph catch-up requires both exclusive thresholds and awards once per victory")
{
    static const u8 thresholds[][2] = {TRIUMPH_CATCH_UP_THRESHOLDS};
    for (u32 i = 0; i < ARRAY_COUNT(thresholds); i++)
    {
        u32 level = thresholds[i][0];
        u32 triumph = thresholds[i][1];

        PARAMETRIZE
        {
            SetUpTriumphBattle(level, level);
            u32 before = triumph - 1;
            SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH, &before);
            TryMarkBattleTriumph(0, 1, 0);
            AwardBattleTriumphs();
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), before + 1);
        }

        PARAMETRIZE
        {
            SetUpTriumphBattle(level, level + 1);
            SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH, &triumph);
            TryMarkBattleTriumph(0, 1, 0);
            AwardBattleTriumphs();
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), triumph + 1);
        }

        PARAMETRIZE
        {
            SetUpTriumphBattle(level, level + 1);
            u32 before = triumph - 1;
            SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH, &before);
            TryMarkBattleTriumph(0, 1, 0);
            gBattleMons[1].level = level;
            TryMarkBattleTriumph(0, 1, 0);
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), before);
            AwardBattleTriumphs();
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), before + 2);
        }
    }
}
