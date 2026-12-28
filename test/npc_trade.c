#include "global.h"
#include "constants/trade.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/test.h"

u16 PrepareInGameTrade(void);
bool8 TryBoxInGameTrade(void);

static void SetTradeSlot(u8 slot, enum Species species)
{
    CreateMon(&gParties[B_TRAINER_PLAYER][slot], species, 10, 0, OTID_STRUCT_PLAYER_ID);
    gPartiesCount[B_TRAINER_PLAYER] = slot + 1;
}

TEST("Elastic-tests: NPC trades protect current and future Monotype matches")
{
    ZeroPlayerPartyMons();
    SetTradeSlot(0, SPECIES_RALTS);
    gSpecialVar_0x8004 = 0;
    gSpecialVar_0x8005 = INGAME_TRADE_SEEDOT;
    VarSet(VAR_MONOTYPE, TYPE_PSYCHIC - 1);
    EXPECT_EQ(PrepareInGameTrade(), NPC_TRADE_MONOTYPE);
    VarSet(VAR_MONOTYPE, TYPE_FIGHTING);
    EXPECT_EQ(PrepareInGameTrade(), NPC_TRADE_MONOTYPE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_RALTS);
    VarSet(VAR_MONOTYPE, TYPE_GRASS - 1);
    EXPECT_EQ(PrepareInGameTrade(), NPC_TRADE_READY);
    VarSet(VAR_MONOTYPE, 0);
    EXPECT_EQ(PrepareInGameTrade(), NPC_TRADE_READY);

    SetTradeSlot(0, SPECIES_BAGON);
    gSpecialVar_0x8005 = INGAME_TRADE_HORSEA;
    VarSet(VAR_MONOTYPE, TYPE_FLYING);
    EXPECT_EQ(PrepareInGameTrade(), NPC_TRADE_MONOTYPE);
    VarSet(VAR_MONOTYPE, TYPE_DRAGON - 1);
    EXPECT_EQ(PrepareInGameTrade(), NPC_TRADE_READY);
}

TEST("Elastic-tests: Tiered NPC trades box only the received slot above the cap")
{
    ZeroPlayerPartyMons();
    SetTradeSlot(0, SPECIES_CHANSEY);
    SetTradeSlot(1, SPECIES_RALTS);
    SetTradeSlot(2, SPECIES_CHANSEY);
    SetTradeSlot(3, SPECIES_CHANSEY);
    gSpecialVar_0x8004 = 1;
    gSpecialVar_0x8005 = INGAME_TRADE_SEEDOT;
    FlagSet(FLAG_TIERED);
    EXPECT_EQ(CountPartyTierPoints(), TIER_POINTS_CAP);
    EXPECT(!TryBoxInGameTrade());
    u16 fainted = 0;
    for (u32 i = 0; i < 4; i++)
        if (i != 1)
            SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HP, &fainted);
    EXPECT_EQ(PrepareInGameTrade(), NPC_TRADE_LAST_USABLE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_RALTS);
    u16 alive = 1;
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP, &alive);
    EXPECT_EQ(PrepareInGameTrade(), NPC_TRADE_READY);
    CopyMon(&gParties[B_TRAINER_PLAYER][1], &gParties[B_TRAINER_OPPONENT_A][0], sizeof(struct Pokemon));
    EXPECT_EQ(CountPartyTierPoints(), TIER_POINTS_CAP + 1);

    FlagClear(FLAG_TIERED);
    EXPECT(!TryBoxInGameTrade());
    FlagSet(FLAG_TIERED);
    gSpecialVar_0x8004 = PC_MON_CHOSEN;
    EXPECT(!TryBoxInGameTrade());
    gSpecialVar_0x8004 = 1;
    EXPECT(TryBoxInGameTrade());
    EXPECT_EQ(GetBoxMonDataAt(gSpecialVar_MonBoxId, gSpecialVar_MonBoxPos, MON_DATA_SPECIES), SPECIES_SEEDOT);
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], 3);
    EXPECT_EQ(CountPartyTierPoints(), 18);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_CHANSEY);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_SPECIES), SPECIES_NONE);
}
