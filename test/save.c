#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "item.h"
#include "load_save.h"
#include "pokemon_storage_system.h"
#include "save.h"
#include "test/test.h"

// Pin the sizes for the current main save signature to catch unintended layout changes.
#define T_SAVEBLOCK1_SIZE 15844
#define T_SAVEBLOCK2_SIZE 3628
#define T_SAVEBLOCK3_SIZE 16
#define T_POKEMONSTORAGE_SIZE 34144

TEST("Elastic-tests: SaveBlock1 has its expected layout size")
{
    EXPECT_EQ(sizeof(struct SaveBlock1), T_SAVEBLOCK1_SIZE);
}

TEST("Elastic-tests: SaveBlock2 has its expected layout size")
{
    EXPECT_EQ(sizeof(struct SaveBlock2), T_SAVEBLOCK2_SIZE);
}

TEST("Elastic-tests: SaveBlock3 has its expected layout size")
{
    EXPECT_EQ(sizeof(struct SaveBlock3), T_SAVEBLOCK3_SIZE);
}

TEST("Elastic-tests: PokemonStorage has its expected layout size")
{
    EXPECT_EQ(sizeof(struct PokemonStorage), T_POKEMONSTORAGE_SIZE);
}

TEST("Elastic-tests: Oldale pickup and trade migrate independently on Continue")
{
    u32 state = 0;
    for (u32 i = 0; i < 4; i++)
        PARAMETRIZE { state = i; }

    FlagClear(FLAG_ITEM_OLDALE_RUINS_1F_TM_TORMENT);
    FlagClear(FLAG_OLDALE_ZIGZAGOON_TRADED);
    FlagClear(CUSTOM_FLAGS_START);
    FlagClear(CUSTOM_FLAGS_START + 1);
    if (state & 1)
        FlagSet(CUSTOM_FLAGS_START);
    if (state & 2)
        FlagSet(CUSTOM_FLAGS_START + 1);
    gSaveBlock1Ptr->objectEventTemplates[0].flagId = CUSTOM_FLAGS_START;
    gSaveBlock1Ptr->objectEventTemplates[1].flagId = FLAG_ITEM_OLDALE_RUINS_1F_ABILITY_CAPSULE;

    MigrateOldaleFlags();
    EXPECT(!FlagGet(CUSTOM_FLAGS_START));
    EXPECT(!FlagGet(CUSTOM_FLAGS_START + 1));
    MigrateOldaleFlags();
    EXPECT_EQ(FlagGet(FLAG_ITEM_OLDALE_RUINS_1F_TM_TORMENT), !!(state & 1));
    EXPECT_EQ(FlagGet(FLAG_OLDALE_ZIGZAGOON_TRADED), !!(state & 2));
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[0].flagId, FLAG_ITEM_OLDALE_RUINS_1F_TM_TORMENT);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[1].flagId, FLAG_ITEM_OLDALE_RUINS_1F_ABILITY_CAPSULE);
}

TEST("Elastic-tests: Persistent flags and vars survive map and daily resets")
{
    for (u16 flag = CUSTOM_FLAGS_START; flag <= CUSTOM_FLAGS_END; flag++)
        FlagSet(flag);
    for (u16 var = CUSTOM_VARS_START; var <= CUSTOM_VARS_END; var++)
        VarSet(var, var);

    FlagClear(FLAG_RESOURCE_MODE);
    FlagSet(FLAG_DAILY_SECRET_BASE);
    FlagSet(FLAG_TEMP_1);
    VarSet(VAR_TEMP_0, 1);
    VarSet(CUSTOM_VARS_START - 1, 0x1234);
    ClearTempFieldEventData();
    ClearDailyFlags();

    EXPECT(!FlagGet(FLAG_DAILY_SECRET_BASE));
    EXPECT(!FlagGet(FLAG_TEMP_1));
    EXPECT_EQ(VarGet(VAR_TEMP_0), 0);
    EXPECT_EQ(VarGet(CUSTOM_VARS_START - 1), 0x1234);
    for (u16 flag = CUSTOM_FLAGS_START; flag <= CUSTOM_FLAGS_END; flag++)
        EXPECT(FlagGet(flag));
    for (u16 var = CUSTOM_VARS_START; var <= CUSTOM_VARS_END; var++)
        EXPECT_EQ(VarGet(var), var);
}

TEST("Elastic-tests: The trainer defeat reserve ends before the system flags")
{
    u16 lastTrainerId = MAX_TRAINERS_COUNT - 1;

    SetTrainerFlag(lastTrainerId);
    EXPECT(HasTrainerBeenFought(lastTrainerId));
    EXPECT(!HasTrainerBeenFought(lastTrainerId - 1));
    EXPECT(!FlagGet(SYSTEM_FLAGS));

    FlagSet(SYSTEM_FLAGS);
    FlagClear(TRAINER_FLAGS_END);
    EXPECT(!HasTrainerBeenFought(lastTrainerId));
    EXPECT(FlagGet(SYSTEM_FLAGS));
}

TEST("Elastic-tests: Expanded bag and script state survive a flash save and reload")
{
    EXPECT(AddBagItem(ITEM_PROTEIN, 4));
    FlagSet(CUSTOM_FLAGS_END);
    VarSet(CUSTOM_VARS_END, 0x1234);
    gSaveBlock3Ptr->dexNavChain = 3;

    EXPECT_EQ(TrySavingData(SAVE_NORMAL), SAVE_STATUS_OK);
    ClearSav1();
    ClearSav2();
    ClearSav3();
    EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);

    EXPECT_EQ(GetBagItemId(POCKET_MEDICINE, 0), ITEM_PROTEIN);
    EXPECT_EQ(GetBagItemQuantity(POCKET_MEDICINE, 0), 4);
    EXPECT(FlagGet(CUSTOM_FLAGS_END));
    EXPECT_EQ(VarGet(CUSTOM_VARS_END), 0x1234);
    EXPECT_EQ(gSaveBlock3Ptr->dexNavChain, 3);
}

#undef T_SAVEBLOCK1_SIZE
#undef T_SAVEBLOCK2_SIZE
#undef T_SAVEBLOCK3_SIZE
#undef T_POKEMONSTORAGE_SIZE
