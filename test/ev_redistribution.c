#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "test/test.h"

static void EnableEvMode(void)
{
    FlagSet(FLAG_EV_MODE);
}

TEST("Elastic-tests: EV redistribution accepts a conserved spread within the current stat cap")
{
    const u8 evs[NUM_STATS] = {36, 36, 0, 0, 0, 0};

    EnableEvMode();
    EXPECT(IsValidEvRedistribution(evs, 72));
}

TEST("Elastic-tests: EV redistribution rejects creation or loss of EVs")
{
    const u8 evs[NUM_STATS] = {36, 32, 0, 0, 0, 0};

    EnableEvMode();
    EXPECT(!IsValidEvRedistribution(evs, 72));
    EXPECT(!IsValidEvRedistribution(evs, 64));
}

TEST("Elastic-tests: EV redistribution enforces the current badge based per stat cap")
{
    const u8 evs[NUM_STATS] = {40, 32, 0, 0, 0, 0};

    EnableEvMode();
    EXPECT(!IsValidEvRedistribution(evs, 72));

    FlagSet(FLAG_BADGE01_GET);
    EXPECT(IsValidEvRedistribution(evs, 72));
}

TEST("Elastic-tests: EV redistribution rejects all positive EVs when EV Mode is disabled")
{
    const u8 evs[NUM_STATS] = {4, 0, 0, 0, 0, 0};

    EXPECT(!IsValidEvRedistribution(evs, 4));
}

TEST("Elastic-tests: EV redistribution saves a transfer from the Summary Screen")
{
    u16 saveButton;
    PARAMETRIZE { saveButton = A_BUTTON; }
    PARAMETRIZE { saveButton = START_BUTTON; }

    const u16 keys[] = {
        A_BUTTON, A_BUTTON, START_BUTTON, DPAD_LEFT, saveButton,
        DPAD_DOWN, DPAD_RIGHT, saveButton,
    };
    struct Pokemon mon;
    u8 hpEvs = 12;

    EnableEvMode();
    CreateMon(&mon, SPECIES_WOBBUFFET, 100, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_HP_EV, &hpEvs);
    CalculateMonStats(&mon);
    u32 originalMaxHp = GetMonData(&mon, MON_DATA_MAX_HP);

    Test_RunSummaryEvInputs(&mon, keys, ARRAY_COUNT(keys));

    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV), 8);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK_EV), 4);
    EXPECT_EQ(GetMonEVCount(&mon), 12);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MAX_HP), originalMaxHp - 1);
}

TEST("Elastic-tests: EV redistribution discards a staged transfer on cancel")
{
    const u16 keys[] = {
        A_BUTTON, A_BUTTON, START_BUTTON, DPAD_LEFT,
        DPAD_UP, DPAD_RIGHT, B_BUTTON,
    };
    struct Pokemon mon;
    u8 hpEvs = 12;

    EnableEvMode();
    CreateMon(&mon, SPECIES_WOBBUFFET, 100, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_HP_EV, &hpEvs);
    CalculateMonStats(&mon);
    u32 originalMaxHp = GetMonData(&mon, MON_DATA_MAX_HP);

    Test_RunSummaryEvInputs(&mon, keys, ARRAY_COUNT(keys));

    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV), 12);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPEED_EV), 0);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_MAX_HP), originalMaxHp);
}
