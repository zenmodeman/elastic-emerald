#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_specials.h"
#include "overworld.h"
#include "constants/game_stat.h"
#include "script_pokemon_util.h"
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

TEST("Elastic-tests: Triumph rewards maximize distinct IVs once according to Max Tier Points")
{
    u16 species;
    u32 expected;
    bool32 fifthBadge = FALSE;
    PARAMETRIZE { species = SPECIES_DELIBIRD; fifthBadge = TRUE; expected = 6; }
    PARAMETRIZE { species = SPECIES_DELIBIRD; expected = 5; }
    PARAMETRIZE { species = SPECIES_NINCADA; expected = 4; }
    PARAMETRIZE { species = SPECIES_EEVEE; expected = 3; }
    PARAMETRIZE { species = SPECIES_DRAGONITE; expected = 2; }
    PARAMETRIZE { species = SPECIES_SHEDINJA; expected = 1; }

    SetUpTriumphAward(MAX_TRIUMPH_COUNT);
    FlagSet(FLAG_BADGE04_GET);
    if (fifthBadge)
        FlagSet(FLAG_BADGE05_GET);
    else
        FlagClear(FLAG_BADGE05_GET);

    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][1];
    u8 points = MAX_TRIUMPH_COUNT;
    CreateMonWithIVs(mon, species, 50, 0, OTID_STRUCT_PLAYER_ID, 0);
    SetMonData(mon, MON_DATA_TRIUMPH, &points);
    gSpecialVar_0x8004 = 1;

    EXPECT_EQ(Script_ClaimTriumphReward(), expected);
    EXPECT_EQ(GetMonData(mon, MON_DATA_TRIUMPH), TRIUMPH_REWARD_CLAIMED);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), MAX_TRIUMPH_COUNT);
    EXPECT_EQ(Script_ClaimTriumphReward(), 0);

    u32 maxed = 0;
    for (u32 i = 0; i < NUM_STATS; i++)
    {
        u32 iv = GetMonData(mon, MON_DATA_HP_IV + i);
        EXPECT(iv == 0 || iv == MAX_PER_STAT_IVS);
        if (iv == MAX_PER_STAT_IVS)
            maxed++;
    }
    EXPECT_EQ(maxed, expected);
}

TEST("Elastic-tests: Triumph rewards skip perfect IVs and preserve points until an IV improves")
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    u8 points = MAX_TRIUMPH_COUNT - 1;
    u8 perfect = MAX_PER_STAT_IVS;
    u8 imperfect = 1;
    CreateMonWithIVs(mon, SPECIES_EEVEE, 50, 0, OTID_STRUCT_PLAYER_ID, MAX_PER_STAT_IVS);
    gSpecialVar_0x8004 = 0;
    SetMonData(mon, MON_DATA_HP_IV, &imperfect);
    SetMonData(mon, MON_DATA_TRIUMPH, &points);
    EXPECT_EQ(Script_ClaimTriumphReward(), 0);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP_IV), imperfect);
    EXPECT_EQ(GetMonData(mon, MON_DATA_TRIUMPH), points);

    points = MAX_TRIUMPH_COUNT;
    SetMonData(mon, MON_DATA_TRIUMPH, &points);
    SetMonData(mon, MON_DATA_HP_IV, &perfect);
    EXPECT_EQ(Script_ClaimTriumphReward(), 0);
    EXPECT_EQ(GetMonData(mon, MON_DATA_TRIUMPH), points);

    SetMonData(mon, MON_DATA_HP_IV, &imperfect);
    CalculateMonStats(mon);
    u32 oldMaxHP = GetMonData(mon, MON_DATA_MAX_HP);
    EXPECT_EQ(Script_ClaimTriumphReward(), 1);
    EXPECT(GetMonData(mon, MON_DATA_MAX_HP) > oldMaxHP);
    for (u32 i = 0; i < NUM_STATS; i++)
        EXPECT_EQ(GetMonData(mon, MON_DATA_HP_IV + i), MAX_PER_STAT_IVS);
}

TEST("Elastic-tests: Triumph awards the Effort Ribbon at the cap and claiming preserves it")
{
    u32 points = MAX_TRIUMPH_COUNT - 1;
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][1];

    SetUpTriumphAward(MAX_TRIUMPH_COUNT - 2);
    CreateMonWithIVs(mon, SPECIES_ZIGZAGOON, 20, 0, OTID_STRUCT_PLAYER_ID, 0);
    SetMonData(mon, MON_DATA_TRIUMPH, &points);
    gBattleTriumphPartyMask = 3;
    u32 ribbons = GetGameStat(GAME_STAT_RECEIVED_RIBBONS);
    AwardBattleTriumphs();

    EXPECT_EQ(GetMonData(mon, MON_DATA_TRIUMPH), MAX_TRIUMPH_COUNT);
    EXPECT(GetMonData(mon, MON_DATA_RIBBON_SCENE_PENDING));
    EXPECT(!GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_RIBBON_SCENE_PENDING));
    EXPECT_EQ(GetGameStat(GAME_STAT_RECEIVED_RIBBONS), ribbons + 1);
    EXPECT(FlagGet(FLAG_SYS_RIBBON_GET));
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(ChosenMonHasEffortRibbon(), FALSE);
    gSpecialVar_0x8004 = 1;
    EXPECT_EQ(ChosenMonHasEffortRibbon(), TRUE);
    EXPECT(Script_ClaimTriumphReward() > 0);
    EXPECT_EQ(ChosenMonHasEffortRibbon(), TRUE);
    gSpecialVar_0x8004 = PARTY_SIZE;
    EXPECT_EQ(ChosenMonHasEffortRibbon(), FALSE);
}

TEST("Elastic-tests: Triumph does not count an existing Effort Ribbon twice")
{
    SetUpTriumphAward(MAX_TRIUMPH_COUNT - 1);
    GiveMonEffortRibbon(&gParties[B_TRAINER_PLAYER][0]);
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(ChosenMonHasEffortRibbon(), TRUE);
    u32 ribbons = GetGameStat(GAME_STAT_RECEIVED_RIBBONS);
    AwardBattleTriumphs();
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_TRIUMPH), MAX_TRIUMPH_COUNT);
    EXPECT_EQ(ChosenMonHasEffortRibbon(), TRUE);
    EXPECT_EQ(GetGameStat(GAME_STAT_RECEIVED_RIBBONS), ribbons);
}

TEST("Elastic-tests: Follower Draco Meteor requires a compatible Dragon at or above its minimum level")
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    FlagClear(FLAG_RESTRICTED_MODE);
    CreateMon(mon, SPECIES_WOBBUFFET, MAX_LEVEL, 0, OTID_STRUCT_PLAYER_ID);
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
        SetMonMoveSlot(mon, MOVE_NONE, slot);

    for (enum Species species = SPECIES_NONE + 1; species < NUM_SPECIES; species++)
    {
        if (!IsSpeciesEnabled(species))
            continue;

        u32 level = GetFollowerDracoMeteorLevel(species);
        if (!IsSpeciesOfType(species, TYPE_DRAGON) || !CanLearnTeachableMove(species, MOVE_DRACO_METEOR))
        {
            EXPECT_EQ(level, 0);
            continue;
        }

        EXPECT(level > 0 && level <= MAX_LEVEL);
        SetMonData(mon, MON_DATA_SPECIES, &species);
        SetMonData(mon, MON_DATA_DRACO_UNLOCKED, &(u8){FALSE});
        SetMonData(mon, MON_DATA_EFFORT_RIBBON, &(u8){TRUE});
        SetMonData(mon, MON_DATA_LEVEL, &(u8){level - 1});
        EXPECT(!CanOfferFollowerDracoMeteor(mon));
        SetMonData(mon, MON_DATA_LEVEL, &level);
        EXPECT(CanOfferFollowerDracoMeteor(mon));
        SetMonData(mon, MON_DATA_EFFORT_RIBBON, &(u8){FALSE});
        EXPECT(!CanOfferFollowerDracoMeteor(mon));
        SetMonData(mon, MON_DATA_EFFORT_RIBBON, &(u8){TRUE});
        SetMonMoveSlot(mon, MOVE_DRACO_METEOR, 0);
        EXPECT(!CanOfferFollowerDracoMeteor(mon));
        SetMonMoveSlot(mon, MOVE_NONE, 0);
        SetMonData(mon, MON_DATA_DRACO_UNLOCKED, &(u8){TRUE});
        EXPECT(!CanOfferFollowerDracoMeteor(mon));
    }
}
