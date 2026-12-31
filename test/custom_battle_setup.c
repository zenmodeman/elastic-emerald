#include "global.h"
#include "battle_setup.h"
#include "battle.h"
#include "data.h"
#include "event_scripts.h"
#include "test/test.h"

extern u32 CalculateWhiteoutLoss(u32 baseLoss, u32 payDay, u32 wallet, bool32 happyHour);
extern u32 CalculateTrainerPartyMoney(const struct Trainer *trainer, u32 multiplier, bool32 isDoubleBattle, bool32 hasTwoOpponents);

extern bool32 Test_ShouldContinueAfterTrainerLoss(void);

TEST("Elastic-tests: AI demonstration continues after a trainer loss")
{
    u32 savedBattleTypeFlags = gBattleTypeFlags;
    bool32 savedEarlyRival = TRAINER_BATTLE_PARAM.earlyRival;

    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_AI_VS_AI;
    TRAINER_BATTLE_PARAM.earlyRival = FALSE;
    bool32 continues = Test_ShouldContinueAfterTrainerLoss();
    bool32 earlyRival = TRAINER_BATTLE_PARAM.earlyRival;

    gBattleTypeFlags = savedBattleTypeFlags;
    TRAINER_BATTLE_PARAM.earlyRival = savedEarlyRival;
    EXPECT(continues);
    EXPECT(!earlyRival);
}

TEST("Elastic-tests: ordinary and early rival battles retain their own loss handling")
{
    u32 savedBattleTypeFlags = gBattleTypeFlags;
    bool32 savedEarlyRival = TRAINER_BATTLE_PARAM.earlyRival;

    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    TRAINER_BATTLE_PARAM.earlyRival = FALSE;
    bool32 continuesOrdinary = Test_ShouldContinueAfterTrainerLoss();
    TRAINER_BATTLE_PARAM.earlyRival = TRUE;
    bool32 continuesEarlyRival = Test_ShouldContinueAfterTrainerLoss();

    gBattleTypeFlags = savedBattleTypeFlags;
    TRAINER_BATTLE_PARAM.earlyRival = savedEarlyRival;
    EXPECT(!continuesOrdinary);
    EXPECT(!continuesEarlyRival);
}

TEST("Elastic-tests: Youngster James rematches always reuse his custom opening team")
{
    u32 i;

    for (i = 0; i < REMATCHES_COUNT; i++)
        EXPECT_EQ(gRematchTable[REMATCH_JAMES].trainerIds[i], TRAINER_JAMES_1);
    EXPECT_EQ(gRematchTable[REMATCH_JAMES].mapGroup, MAP_GROUP(MAP_PETALBURG_WOODS));
    EXPECT_EQ(gRematchTable[REMATCH_JAMES].mapNum, MAP_NUM(MAP_PETALBURG_WOODS));
}

TEST("Elastic-tests: trainer prize money uses the sum of every party level")
{
    static const struct TrainerMon party[] = {{.lvl = 7}, {.lvl = 11}, {.lvl = 13}};
    static const struct Trainer trainer = {
        .trainerClass = TRAINER_CLASS_YOUNGSTER,
        .partySize = ARRAY_COUNT(party),
        .party = party,
    };
    u32 trainerMoney = gTrainerClasses[trainer.trainerClass].money ?: 5;
    u32 totalLevels = 7 + 11 + 13;

    EXPECT_EQ(CalculateTrainerPartyMoney(&trainer, 1, FALSE, FALSE), 4 * totalLevels * trainerMoney);
    EXPECT_NE(CalculateTrainerPartyMoney(&trainer, 1, FALSE, FALSE), 4 * party[ARRAY_COUNT(party) - 1].lvl * trainerMoney);
}

TEST("Elastic-tests: trainer prize money doubles for one double-battle opponent only")
{
    static const struct TrainerMon party[] = {{.lvl = 10}, {.lvl = 12}};
    static const struct Trainer trainer = {
        .trainerClass = TRAINER_CLASS_YOUNGSTER,
        .partySize = ARRAY_COUNT(party),
        .party = party,
    };
    u32 singlesMoney = CalculateTrainerPartyMoney(&trainer, 1, FALSE, FALSE);

    EXPECT_EQ(CalculateTrainerPartyMoney(&trainer, 1, TRUE, FALSE), 2 * singlesMoney);
    EXPECT_EQ(CalculateTrainerPartyMoney(&trainer, 1, TRUE, TRUE), singlesMoney);
    EXPECT_EQ(CalculateTrainerPartyMoney(&trainer, 3, FALSE, FALSE), 3 * singlesMoney);
}

TEST("Elastic-tests: Happy Hour doubles the normal whiteout loss up to the available balance")
{
    EXPECT_EQ(CalculateWhiteoutLoss(80, 0, 500, FALSE), 80);
    EXPECT_EQ(CalculateWhiteoutLoss(80, 0, 500, TRUE), 160);
    EXPECT_EQ(CalculateWhiteoutLoss(80, 0, 100, TRUE), 100);
    EXPECT_EQ(CalculateWhiteoutLoss(80, 0, 0, TRUE), 0);
}

TEST("Elastic-tests: Pay Day adds coins before Happy Hour doubles the whiteout loss and the wallet caps it")
{
    EXPECT_EQ(CalculateWhiteoutLoss(80, 40, 500, FALSE), 120);
    EXPECT_EQ(CalculateWhiteoutLoss(80, 40, 500, TRUE), 240);
    EXPECT_EQ(CalculateWhiteoutLoss(80, 40, 190, TRUE), 190);
    EXPECT_EQ(CalculateWhiteoutLoss(80, 65535, 500000, TRUE), 131230);
}
