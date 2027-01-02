#include "global.h"
#include "battle_setup.h"
#include "caps.h"
#include "event_data.h"
#include "field_specials.h"
#include "item.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "test/test.h"

void PopulateMonotypeResistBerriesInPC(void);

static u8 FindAbilitySlot(u16 species, u16 ability)
{
    u8 slot;

    for (slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
    {
        if (GetSpeciesAbility(species, slot) == ability)
            return slot;
    }

    return NUM_ABILITY_SLOTS;
}

TEST("Elastic-tests: Merge guard: EV Mode restores badge-based per-stat caps")
{
    EXPECT_EQ(GetEVStatCap(), 0);

    FlagSet(FLAG_EV_MODE);
    EXPECT_EQ(GetEVStatCap(), 36);
    FlagSet(FLAG_BADGE01_GET);
    EXPECT_EQ(GetEVStatCap(), 48);
    FlagSet(FLAG_BADGE02_GET);
    EXPECT_EQ(GetEVStatCap(), 84);
    FlagSet(FLAG_BADGE03_GET);
    EXPECT_EQ(GetEVStatCap(), 120);
    FlagSet(FLAG_BADGE04_GET);
    EXPECT_EQ(GetEVStatCap(), 156);
    FlagSet(FLAG_BADGE05_GET);
    EXPECT_EQ(GetEVStatCap(), 192);
    FlagSet(FLAG_BADGE06_GET);
    EXPECT_EQ(GetEVStatCap(), 228);
    FlagSet(FLAG_BADGE07_GET);
    EXPECT_EQ(GetEVStatCap(), MAX_PER_STAT_EVS);
}

TEST("Elastic-tests: Merge guard: Pokemon gain EVs only in EV Mode")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_WOBBUFFET, 5, 0, OTID_STRUCT_PLAYER_ID);
    MonGainEVs(&mon, SPECIES_CATERPIE);
    EXPECT_EQ(GetMonEVCount(&mon), 0);

    FlagSet(FLAG_EV_MODE);
    MonGainEVs(&mon, SPECIES_CATERPIE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV), gSpeciesInfo[SPECIES_CATERPIE].evYield_HP);
}

TEST("Elastic-tests: Merge guard: EV items work only in EV Mode")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_WOBBUFFET, 5, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(PokemonUseItemEffects(&mon, ITEM_HP_UP, 0, 0, FALSE));
    EXPECT_EQ(GetMonEVCount(&mon), 0);

    FlagSet(FLAG_EV_MODE);
    EXPECT(!PokemonUseItemEffects(&mon, ITEM_HP_UP, 0, 0, FALSE));
    EXPECT_GT(GetMonData(&mon, MON_DATA_HP_EV), 0);
    EXPECT_LE(GetMonData(&mon, MON_DATA_HP_EV), GetEVStatCap());
}

TEST("Elastic-tests: Merge guard: EV Mode enforces per-stat and derived total caps")
{
    struct Pokemon mon;
    u32 ev;

    FlagSet(FLAG_EV_MODE);
    CreateMon(&mon, SPECIES_WOBBUFFET, 5, 0, OTID_STRUCT_PLAYER_ID);

    ev = GetEVStatCap();
    SetMonData(&mon, MON_DATA_HP_EV, &ev);
    MonGainEVs(&mon, SPECIES_CATERPIE);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_EV), GetEVStatCap());

    ev = GetEVStatCap();
    SetMonData(&mon, MON_DATA_ATK_EV, &ev);
    ev = 6;
    SetMonData(&mon, MON_DATA_DEF_EV, &ev);
    MonGainEVs(&mon, SPECIES_CATERPIE);
    EXPECT_EQ(GetMonEVCount(&mon), GetEVStatCap() * 2 + 6);
}

TEST("Elastic-tests: Merge guard: Monotype save values decode across the Fairy type gap")
{
    VarSet(VAR_MONOTYPE, TYPE_FIRE - 1);
    EXPECT_EQ(GetMonoType(), TYPE_FIRE);

    VarSet(VAR_MONOTYPE, TYPE_FAIRY - 1);
    EXPECT_EQ(GetMonoType(), TYPE_FAIRY);

    VarSet(VAR_MONOTYPE, 0);
    EXPECT_EQ(GetMonoType(), TYPE_NONE);
}

TEST("Elastic-tests: Merge guard: Monotype startup seeds only super-effective resist berries")
{
    VarSet(VAR_MONOTYPE, TYPE_FIRE - 1);
    PopulateMonotypeResistBerriesInPC();

    EXPECT(CheckPCHasItem(ITEM_PASSHO_BERRY, 12));
    EXPECT(CheckPCHasItem(ITEM_SHUCA_BERRY, 12));
    EXPECT(CheckPCHasItem(ITEM_CHARTI_BERRY, 12));
    EXPECT(!CheckPCHasItem(ITEM_OCCA_BERRY, 1));
}

TEST("Elastic-tests: Merge guard: Tier Points treat eggs as zero points")
{
    struct Pokemon mon;
    u8 isEgg = TRUE;

    CreateMon(&mon, SPECIES_CHANSEY, 5, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&mon), 6);
    SetMonData(&mon, MON_DATA_IS_EGG, &isEgg);
    EXPECT_EQ(GetMonTierPoints(&mon), 0);
}

TEST("Elastic-tests: Merge guard: Tier Points account for a weather-setting ability")
{
    struct Pokemon mon;
    u8 abilitySlot = FindAbilitySlot(SPECIES_POLITOED, ABILITY_DRIZZLE);

    EXPECT_NE(abilitySlot, NUM_ABILITY_SLOTS);
    CreateMon(&mon, SPECIES_POLITOED, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilitySlot);
    EXPECT_EQ(GetMonTierPoints(&mon), 6);
}

TEST("Elastic-tests: Tyranitar costs six with Sand Stream and four otherwise at every badge count")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_TYRANITAR, 55, 0, OTID_STRUCT_PLAYER_ID);
    for (u8 slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
    {
        enum Ability ability = GetSpeciesAbility(SPECIES_TYRANITAR, slot);
        if (ability == ABILITY_NONE)
            continue;
        u8 expected = ability == ABILITY_SAND_STREAM ? 6 : 4;
        SetMonData(&mon, MON_DATA_ABILITY_NUM, &slot);
        EXPECT_EQ(GetMonTierPoints(&mon), expected);
        EXPECT_EQ(GetMonMaxTierPoints(&mon), 6);
        for (u32 badges = 0; badges <= NUM_BADGES; badges++)
            EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_TYRANITAR, ability, badges), expected);
    }
}

TEST("Elastic-tests: Klawf discounts Anger Shell before Shell Armor and keeps Regenerator highest")
{
    static const u8 angerShell[] = {4, 4, 4, 4, 4, 3, 3, 3, 3};
    static const u8 shellArmor[] = {4, 4, 4, 4, 4, 4, 4, 3, 3};
    static const u8 regenerator[] = {5, 5, 5, 5, 5, 5, 4, 4, 4};
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_KLAWF, 30, 0, OTID_STRUCT_PLAYER_ID);
    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        if (badges > 0)
            FlagSet(gBadgeFlags[badges - 1]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_KLAWF, ABILITY_ANGER_SHELL, badges), angerShell[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_KLAWF, ABILITY_SHELL_ARMOR, badges), shellArmor[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_KLAWF, ABILITY_REGENERATOR, badges), regenerator[badges]);
        EXPECT_EQ(GetMonMaxTierPoints(&mon), regenerator[badges]);
    }
}

TEST("Elastic-tests: Corsola, Reuniclus and Gossifleur use distinct Regenerator discounts")
{
    static const u8 corsola[] = {5, 5, 5, 4, 4, 4, 3, 3, 3};
    static const u8 reuniclus[] = {5, 5, 5, 5, 5, 5, 5, 4, 4};
    static const u8 gossifleur[] = {6, 6, 6, 6, 6, 5, 5, 5, 4};

    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_CORSOLA, ABILITY_REGENERATOR, badges), corsola[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_REUNICLUS, ABILITY_REGENERATOR, badges), reuniclus[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_REUNICLUS, ABILITY_MAGIC_GUARD, badges), 4);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_GOSSIFLEUR, ABILITY_REGENERATOR, badges), gossifleur[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_GOSSIFLEUR, ABILITY_COTTON_DOWN, badges), gossifleur[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_GOSSIFLEUR, ABILITY_EFFECT_SPORE, badges), badges < 4 ? 3 : 2);
    }
}

TEST("Elastic-tests: Eldegoss values Cotton Down and Regenerator equally")
{
    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_ELDEGOSS, ABILITY_COTTON_DOWN, badges), 4);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_ELDEGOSS, ABILITY_REGENERATOR, badges), 4);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_ELDEGOSS, ABILITY_EFFECT_SPORE, badges), 3);
    }
}

static void CheckTierPointSchedules(enum Ability premiumAbility)
{
    for (enum Species species = SPECIES_NONE + 1; species < NUM_SPECIES; species++)
    {
        if (!IsSpeciesEnabled(species) || FindAbilitySlot(species, premiumAbility) == NUM_ABILITY_SLOTS)
            continue;

        for (u8 slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
        {
            enum Ability ability = GetSpeciesAbility(species, slot);
            if (ability == ABILITY_NONE)
                continue;

            u8 previous = 6;
            for (u32 badges = 0; badges <= NUM_BADGES; badges++)
            {
                u8 points = GetTierPointsAtBadgeCount(species, ability, badges);
                EXPECT(points > 0 && points <= previous);
                EXPECT(points <= GetTierPointsAtBadgeCount(species, premiumAbility, badges));
                if (premiumAbility == ABILITY_SPEED_BOOST)
                {
                    if (species == SPECIES_NINJASK)
                        EXPECT_EQ(points, 3);
                    else if (badges == 0 && ability != premiumAbility)
                        EXPECT(points < GetTierPointsAtBadgeCount(species, premiumAbility, badges));
                }
                previous = points;
            }
        }
    }
}

TEST("Elastic-tests: Regenerator schedules never increase or cost less than another available ability")
{
    CheckTierPointSchedules(ABILITY_REGENERATOR);
}

TEST("Elastic-tests: Speed Boost raises initial costs except on Ninjask and never increases with badges")
{
    CheckTierPointSchedules(ABILITY_SPEED_BOOST);
}

TEST("Elastic-tests: Mareanie and Toxapex costs follow Regenerator and badge progression")
{
    static const u8 mareanieRegen[] = {6, 6, 6, 6, 6, 6, 5, 5, 4};
    static const u8 mareanieOther[] = {3, 3, 3, 3, 3, 3, 2, 2, 2};
    enum Species species;
    struct Pokemon mon;

    PARAMETRIZE { species = SPECIES_MAREANIE; }
    PARAMETRIZE { species = SPECIES_TOXAPEX; }

    EXPECT_EQ(GetSpeciesAbility(species, 2), ABILITY_REGENERATOR);
    CreateMon(&mon, species, 40, 0, OTID_STRUCT_PLAYER_ID);
    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        if (badges > 0)
            FlagSet(gBadgeFlags[badges - 1]);
        for (u8 slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
        {
            enum Ability ability = GetSpeciesAbility(species, slot);
            u8 expected;
            if (ability == ABILITY_NONE)
                continue;
            if (species == SPECIES_MAREANIE)
                expected = ability == ABILITY_REGENERATOR ? mareanieRegen[badges] : mareanieOther[badges];
            else
                expected = ability == ABILITY_REGENERATOR ? 6 : 4;

            SetMonData(&mon, MON_DATA_ABILITY_NUM, &slot);
            EXPECT_EQ(GetMonTierPoints(&mon), expected);
            EXPECT_EQ(GetTierPointsAtBadgeCount(species, ability, badges), expected);
            EXPECT_EQ(GetMonMaxTierPoints(&mon), 6);
        }
    }
}

TEST("Elastic-tests: Merge guard: Tier Points account for badge progression")
{
    struct Pokemon mon;
    u8 abilitySlot = FindAbilitySlot(SPECIES_VULPIX, ABILITY_FLASH_FIRE);

    EXPECT_NE(abilitySlot, NUM_ABILITY_SLOTS);
    CreateMon(&mon, SPECIES_VULPIX, 20, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilitySlot);
    EXPECT_EQ(GetMonTierPoints(&mon), 3);

    FlagSet(FLAG_BADGE04_GET);
    EXPECT_EQ(GetMonTierPoints(&mon), 1);
}

//Having one test like this for sanity sake, but it's not worthwhile to have this for everything.
TEST("Elastic-tests: Torchic Tier Points follow distinct Blaze and Speed Boost schedules")
{
    static const u8 blaze[] = {3, 3, 3, 2, 1, 1, 1, 1, 1};
    static const u8 speedBoost[] = {5, 5, 4, 3, 2, 2, 2, 1, 1};

    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_TORCHIC, ABILITY_BLAZE, badges), blaze[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_TORCHIC, ABILITY_SPEED_BOOST, badges), speedBoost[badges]);
    }
}

TEST("Elastic-tests: Lake guardians follow their badge schedules in gameplay and the Pokedex")
{
    static const u8 mespritPoints[] = {6, 6, 6, 6, 5, 5, 4, 4, 3};
    static const u8 azelfPoints[] = {6, 6, 6, 6, 6, 6, 5, 5, 4};
    struct Pokemon mesprit, azelf;

    CreateMon(&mesprit, SPECIES_MESPRIT, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&azelf, SPECIES_AZELF, 50, 0, OTID_STRUCT_PLAYER_ID);
    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        if (badges > 0)
            FlagSet(gBadgeFlags[badges - 1]);

        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_UXIE, ABILITY_LEVITATE, badges), mespritPoints[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_MESPRIT, ABILITY_LEVITATE, badges), mespritPoints[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_AZELF, ABILITY_LEVITATE, badges), azelfPoints[badges]);
        EXPECT_EQ(GetMonTierPoints(&mesprit), mespritPoints[badges]);
        EXPECT_EQ(GetMonTierPoints(&azelf), azelfPoints[badges]);
        EXPECT_EQ(GetMonMaxTierPoints(&mesprit), mespritPoints[badges]);
        EXPECT_EQ(GetMonMaxTierPoints(&azelf), azelfPoints[badges]);
    }
}

TEST("Elastic-tests: Post-game Mewtwo and Arceus keep six points through the eighth badge")
{
    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_MEWTWO, ABILITY_PRESSURE, badges), 6);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_ARCEUS, ABILITY_MULTITYPE, badges), 6);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_ARCEUS_FAIRY, ABILITY_MULTITYPE, badges), 6);
    }
}

TEST("Elastic-tests: Standalone regional forms do not raise the cost of their evolving counterparts")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_QWILFISH_HISUI, 30, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&mon), 3);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 3);
    EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_QWILFISH, ABILITY_POISON_POINT, 0), 4);
    EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_QWILFISH, ABILITY_POISON_POINT, 5), 1);
}

TEST("Elastic-tests: Vulpix and Ninetales preview weather schedules without changing badge flags")
{
    static const u8 vulpix[] = {3, 3, 3, 2, 1, 1, 1, 1, 1};
    static const u8 ninetales[] = {6, 6, 5, 4, 3, 3, 3, 3, 3};

    FlagSet(FLAG_BADGE04_GET);
    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_VULPIX, ABILITY_FLASH_FIRE, badges), vulpix[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_VULPIX_ALOLA, ABILITY_SNOW_CLOAK, badges), vulpix[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_VULPIX_ALOLA, ABILITY_SNOW_WARNING, badges), badges < 8 ? 6 : 5);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_VULPIX, ABILITY_DROUGHT, badges), badges < 8 ? 6 : 5);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_NINETALES, ABILITY_FLASH_FIRE, badges), ninetales[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_NINETALES, ABILITY_DROUGHT, badges), 6);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_NINETALES_ALOLA, ABILITY_SNOW_CLOAK, badges), ninetales[badges]);
        EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_NINETALES_ALOLA, ABILITY_SNOW_WARNING, badges), badges < 8 ? 6 : 5);
    }
    for (u32 i = 0; i < NUM_BADGES; i++)
        EXPECT_EQ(FlagGet(gBadgeFlags[i]), gBadgeFlags[i] == FLAG_BADGE04_GET);
}

TEST("Elastic-tests: Darmanitan Tier Points depend on region and ability across forms, modes and badges")
{
    for (u32 restricted = 0; restricted < 2; restricted++)
    {
        if (restricted)
            FlagSet(FLAG_RESTRICTED_MODE);
        else
            FlagClear(FLAG_RESTRICTED_MODE);

        for (u32 badges = 0; badges <= NUM_BADGES; badges++)
        {
            EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_DARMANITAN_GALAR, ABILITY_GORILLA_TACTICS, badges), 6);
            EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_DARMANITAN_GALAR_ZEN, ABILITY_GORILLA_TACTICS, badges), 6);
            EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_DARMANITAN_GALAR, ABILITY_ZEN_MODE, badges), 5);
            EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_DARMANITAN_GALAR_ZEN, ABILITY_ZEN_MODE, badges), 5);
            EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_DARMANITAN, ABILITY_SHEER_FORCE, badges), 5);
            EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_DARMANITAN_ZEN, ABILITY_SHEER_FORCE, badges), 5);
            EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_DARMANITAN, ABILITY_ZEN_MODE, badges), 3);
            EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_DARMANITAN_ZEN, ABILITY_ZEN_MODE, badges), 3);
        }
    }
}

TEST("Elastic-tests: Merge guard: Tier Points preserve the default value for a null candidate")
{
    EXPECT_EQ(GetMonTierPoints(NULL), 3);
}

TEST("Elastic-tests: Original expanded Tier Points preserve representative four five and six point species")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_CHARIZARD, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&mon), 4);
    CreateMon(&mon, SPECIES_SNORLAX, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&mon), 5);
    CreateMon(&mon, SPECIES_SHEDINJA, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&mon), 6);
}

TEST("Elastic-tests: Merge guard: Party Tier Points exclude eggs and empty slots")
{
    u8 isEgg = TRUE;

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_CHANSEY, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_DRAGAPULT, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    EXPECT_EQ(CountPartyTierPoints(), 6);
}

TEST("Elastic-tests: Tiered PC placement computes the party budget around the destination slot")
{
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_SNORLAX, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_CHARIZARD, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[2], SPECIES_SHEDINJA, 50, 0, OTID_STRUCT_PLAYER_ID);

    EXPECT_EQ(CountPartyPointsExcept(1), 11);
    EXPECT_EQ(CountPartyPointsExcept(2), 9);
    EXPECT_EQ(CountPartyPointsExcept(5), 15);
}

TEST("Elastic-tests: Tiered egg hatch detects current-party excess only after the egg becomes a Pokemon")
{
    u8 isEgg = TRUE;

    FlagSet(FLAG_TIERED);
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_CHANSEY, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_CHANSEY, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[2], SPECIES_CHANSEY, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[3], SPECIES_CHARIZARD, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[3], MON_DATA_IS_EGG, &isEgg);

    EXPECT_EQ(GetCurrentPartyTierPointExcess(), 0);
    isEgg = FALSE;
    SetMonData(&gPlayerParty[3], MON_DATA_IS_EGG, &isEgg);
    EXPECT_EQ(GetCurrentPartyTierPointExcess(), 2);

    FlagClear(FLAG_TIERED);
    EXPECT_EQ(GetCurrentPartyTierPointExcess(), 0);
}

TEST("Elastic-tests: Merge guard: Evolution Tier Point projection does not mutate the party")
{
    u16 originalSpecies;

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_HAPPINY, 30, 0, OTID_STRUCT_PLAYER_ID);
    gPlayerPartyCount = 1;
    originalSpecies = GetMonData(&gPlayerParty[0], MON_DATA_SPECIES);

    EXPECT_EQ(CalcTierPointsAfterEvolution(0, SPECIES_CHANSEY), 6);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_SPECIES), originalSpecies);
}

TEST("Elastic-tests: Merge guard: Ability Tier Point projection does not mutate the party")
{
    u8 originalAbility;
    u8 drizzleSlot = FindAbilitySlot(SPECIES_POLITOED, ABILITY_DRIZZLE);

    EXPECT_NE(drizzleSlot, NUM_ABILITY_SLOTS);
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_POLITOED, 50, 0, OTID_STRUCT_PLAYER_ID);
    gPlayerPartyCount = 1;
    originalAbility = GetMonData(&gPlayerParty[0], MON_DATA_ABILITY_NUM);

    EXPECT_EQ(CalcTierPointsAfterAbilityChange(0, drizzleSlot), 6);
    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_ABILITY_NUM), originalAbility);
}

TEST("Elastic-tests: Merge guard: Restricted Mode item clause bags duplicate party items")
{
    u16 leftovers = ITEM_LEFTOVERS;

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_WYNAUT, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &leftovers);
    SetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM, &leftovers);
    FlagSet(FLAG_RESTRICTED_MODE);

    BattleSetup_EnforceRestrictedModeItemClause();

    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT(CheckBagHasItem(ITEM_LEFTOVERS, 1));
}

TEST("Elastic-tests: Merge guard: Invalid monotype save values decode as no monotype")
{
    VarSet(VAR_MONOTYPE, NUMBER_OF_MON_TYPES);
    EXPECT_EQ(GetMonoType(), TYPE_NONE);
    VarSet(VAR_MONOTYPE, 255);
    EXPECT_EQ(GetMonoType(), TYPE_NONE);
}

TEST("Elastic-tests: Merge guard: Item clause is inactive outside Restricted Mode")
{
    u16 item = ITEM_LEFTOVERS;

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_WYNAUT, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &item);
    SetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM, &item);

    BattleSetup_EnforceRestrictedModeItemClause();

    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
}

TEST("Elastic-tests: Merge guard: Restricted Mode item clause preserves unique held items")
{
    u16 leftovers = ITEM_LEFTOVERS;
    u16 blackSludge = ITEM_BLACK_SLUDGE;

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_WYNAUT, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &leftovers);
    SetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM, &blackSludge);
    FlagSet(FLAG_RESTRICTED_MODE);

    BattleSetup_EnforceRestrictedModeItemClause();

    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM), ITEM_BLACK_SLUDGE);
}

TEST("Elastic-tests: Merge guard: Item clause keeps the first of three duplicate items")
{
    u16 item = ITEM_LEFTOVERS;

    ZeroPlayerPartyMons();
    for (u32 i = 0; i < 3; i++)
    {
        CreateMon(&gPlayerParty[i], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
        SetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM, &item);
    }
    FlagSet(FLAG_RESTRICTED_MODE);

    BattleSetup_EnforceRestrictedModeItemClause();

    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT_EQ(GetMonData(&gPlayerParty[2], MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT(CheckBagHasItem(ITEM_LEFTOVERS, 2));
}

TEST("Elastic-tests: Merge guard: Item clause ignores held items on eggs")
{
    u16 item = ITEM_LEFTOVERS;
    u8 isEgg = TRUE;

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_WYNAUT, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &item);
    SetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM, &item);
    SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    FlagSet(FLAG_RESTRICTED_MODE);

    BattleSetup_EnforceRestrictedModeItemClause();

    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
}

TEST("Elastic-tests: Merge guard: Reapplying item clause does not bag items twice")
{
    u16 item = ITEM_LEFTOVERS;

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_WYNAUT, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &item);
    SetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM, &item);
    FlagSet(FLAG_RESTRICTED_MODE);

    BattleSetup_EnforceRestrictedModeItemClause();
    BattleSetup_EnforceRestrictedModeItemClause();

    EXPECT(CheckBagHasItem(ITEM_LEFTOVERS, 1));
    EXPECT(!CheckBagHasItem(ITEM_LEFTOVERS, 2));
}

TEST("Elastic-tests: Merge guard: Party Tier Points equal the sum of member values")
{
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_CHANSEY, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);

    EXPECT_EQ(CountPartyTierPoints(), GetMonTierPoints(&gPlayerParty[0]) + GetMonTierPoints(&gPlayerParty[1]));
}

TEST("Elastic-tests: Merge guard: Evolution Tier Point projection includes the rest of the party")
{
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_HAPPINY, 30, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_WOBBUFFET, 30, 0, OTID_STRUCT_PLAYER_ID);
    gPlayerPartyCount = 2;

    EXPECT_EQ(CalcTierPointsAfterEvolution(0, SPECIES_CHANSEY),
              6 + GetMonTierPoints(&gPlayerParty[1]));
}

TEST("Elastic-tests: Merge guard: Ability Tier Point projection includes the rest of the party")
{
    u8 drizzleSlot = FindAbilitySlot(SPECIES_POLITOED, ABILITY_DRIZZLE);

    EXPECT_NE(drizzleSlot, NUM_ABILITY_SLOTS);
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_POLITOED, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    gPlayerPartyCount = 2;

    EXPECT_EQ(CalcTierPointsAfterAbilityChange(0, drizzleSlot),
              6 + GetMonTierPoints(&gPlayerParty[1]));
}

TEST("Elastic-tests: Merge guard: Empty parties have zero projected Tier Points")
{
    ZeroPlayerPartyMons();
    gPlayerPartyCount = 0;

    EXPECT_EQ(CountPartyTierPoints(), 0);
    EXPECT_EQ(CalcTierPointsAfterEvolution(0, SPECIES_CHANSEY), 0);
    EXPECT_EQ(CalcTierPointsAfterAbilityChange(0, 0), 0);
}

TEST("Elastic-tests: Merge guard: Sawsbuck seasonal forms share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_SAWSBUCK, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_SAWSBUCK_WINTER, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: Vivillon patterns share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_VIVILLON, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_VIVILLON_POKEBALL, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: Silvally type forms share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_SILVALLY, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_SILVALLY_FAIRY, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: Minior core forms share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_MINIOR, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_MINIOR_CORE_VIOLET, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: Alcremie decorations share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_ALCREMIE, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_ALCREMIE_STRAWBERRY_RAINBOW_SWIRL, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: No monotype does not seed resist berries")
{
    VarSet(VAR_MONOTYPE, 0);
    PopulateMonotypeResistBerriesInPC();

    EXPECT(!CheckPCHasItem(ITEM_OCCA_BERRY, 1));
    EXPECT(!CheckPCHasItem(ITEM_PASSHO_BERRY, 1));
    EXPECT(!CheckPCHasItem(ITEM_CHOPLE_BERRY, 1));
}

TEST("Elastic-tests: Merge guard: Evolution projection ignores egg teammates")
{
    u8 isEgg = TRUE;

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_HAPPINY, 30, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_CHANSEY, 30, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    gPlayerPartyCount = 2;

    EXPECT_EQ(CalcTierPointsAfterEvolution(0, SPECIES_CHANSEY), 6);
}

TEST("Elastic-tests: Merge guard: Ability projection ignores egg teammates")
{
    u8 isEgg = TRUE;
    u8 drizzleSlot = FindAbilitySlot(SPECIES_POLITOED, ABILITY_DRIZZLE);

    EXPECT_NE(drizzleSlot, NUM_ABILITY_SLOTS);
    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_POLITOED, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gPlayerParty[1], SPECIES_CHANSEY, 30, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[1], MON_DATA_IS_EGG, &isEgg);
    gPlayerPartyCount = 2;

    EXPECT_EQ(CalcTierPointsAfterAbilityChange(0, drizzleSlot), 6);
}

TEST("Elastic-tests: Merge guard: Item clause ignores empty party slots")
{
    u16 item = ITEM_LEFTOVERS;

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &item);
    SetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM, &item);
    FlagSet(FLAG_RESTRICTED_MODE);

    BattleSetup_EnforceRestrictedModeItemClause();

    EXPECT_EQ(GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
}

TEST("Elastic-tests: Merge guard: Egg items do not reserve an item-clause slot")
{
    u16 item = ITEM_LEFTOVERS;
    u8 isEgg = TRUE;

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_WYNAUT, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_IS_EGG, &isEgg);
    SetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM, &item);
    CreateMon(&gPlayerParty[1], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM, &item);
    FlagSet(FLAG_RESTRICTED_MODE);

    BattleSetup_EnforceRestrictedModeItemClause();

    EXPECT_EQ(GetMonData(&gPlayerParty[1], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
}

TEST("Elastic-tests: Merge guard: Scatterbug patterns share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_SCATTERBUG, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_SCATTERBUG_POKEBALL, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: Spewpa patterns share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_SPEWPA, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_SPEWPA_POKEBALL, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: Squawkabilly colors share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_SQUAWKABILLY, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_SQUAWKABILLY_WHITE, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: Pumpkaboo sizes share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_PUMPKABOO, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_PUMPKABOO_SUPER, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: Gourgeist sizes share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_GOURGEIST, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_GOURGEIST_SUPER, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: Flabebe colors share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_FLABEBE, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_FLABEBE_WHITE, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: Floette colors share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_FLOETTE, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_FLOETTE_WHITE, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Merge guard: Florges colors share Tier Points")
{
    struct Pokemon base;
    struct Pokemon form;

    CreateMon(&base, SPECIES_FLORGES, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&form, SPECIES_FLORGES_WHITE, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&base), GetMonTierPoints(&form));
}

TEST("Elastic-tests: Snow Warning costs for the Snover and Amaura lines and Vanilluxe at every badge")
{
    static const u8 firstStage[] = {5, 5, 4, 3, 3, 3, 3, 3, 3};
    static const u8 evolved[] = {5, 5, 5, 5, 5, 5, 5, 5, 4};
    enum Species species;
    const u8 *snow;
    u32 discountBadge;
    struct Pokemon mon;

    PARAMETRIZE { species = SPECIES_SNOVER;    snow = firstStage; discountBadge = 4; }
    PARAMETRIZE { species = SPECIES_ABOMASNOW; snow = evolved;    discountBadge = 5; }
    PARAMETRIZE { species = SPECIES_VANILLUXE; snow = evolved;    discountBadge = 5; }
    PARAMETRIZE { species = SPECIES_AMAURA;    snow = firstStage; discountBadge = 5; }
    PARAMETRIZE { species = SPECIES_AURORUS;   snow = evolved;    discountBadge = 6; }

    CreateMon(&mon, species, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_NE(FindAbilitySlot(species, ABILITY_SNOW_WARNING), NUM_ABILITY_SLOTS);
    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        if (badges > 0)
            FlagSet(gBadgeFlags[badges - 1]);
        for (u8 slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
        {
            enum Ability ability = GetSpeciesAbility(species, slot);
            if (ability == ABILITY_NONE)
                continue;
            u8 expected = ability == ABILITY_SNOW_WARNING ? snow[badges] : (badges < discountBadge ? 3 : 2);
            SetMonData(&mon, MON_DATA_ABILITY_NUM, &slot);
            EXPECT_EQ(GetTierPointsAtBadgeCount(species, ability, badges), expected);
            EXPECT_EQ(GetMonTierPoints(&mon), expected);
            EXPECT_EQ(GetMonMaxTierPoints(&mon), evolved[badges]);
        }
    }
}

TEST("Elastic-tests: Weather setters keep six points while their other abilities follow species schedules")
{
    static const u8 politoed[] = {3, 3, 3, 3, 3, 3, 3, 3, 3};
    static const u8 pelipper[] = {3, 3, 3, 3, 3, 2, 2, 2, 2};
    static const u8 torkoal[] = {5, 5, 5, 4, 4, 4, 3, 3, 3};
    enum Species species;
    enum Ability weather;
    const u8 *other;
    struct Pokemon mon;

    PARAMETRIZE { species = SPECIES_POLITOED; weather = ABILITY_DRIZZLE; other = politoed; }
    PARAMETRIZE { species = SPECIES_PELIPPER; weather = ABILITY_DRIZZLE; other = pelipper; }
    PARAMETRIZE { species = SPECIES_TORKOAL; weather = ABILITY_DROUGHT; other = torkoal; }

    CreateMon(&mon, species, 50, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_NE(FindAbilitySlot(species, weather), NUM_ABILITY_SLOTS);
    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        if (badges > 0)
            FlagSet(gBadgeFlags[badges - 1]);
        for (u8 slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
        {
            enum Ability ability = GetSpeciesAbility(species, slot);
            if (ability == ABILITY_NONE)
                continue;
            u8 expected = ability == weather ? 6 : other[badges];
            SetMonData(&mon, MON_DATA_ABILITY_NUM, &slot);
            EXPECT_EQ(GetTierPointsAtBadgeCount(species, ability, badges), expected);
            EXPECT_EQ(GetMonTierPoints(&mon), expected);
        }
    }
}

TEST("Elastic-tests: Merge guard: Vulpix with Drought drops after badge eight")
{
    struct Pokemon mon;
    u8 abilitySlot = FindAbilitySlot(SPECIES_VULPIX, ABILITY_DROUGHT);

    EXPECT_NE(abilitySlot, NUM_ABILITY_SLOTS);
    CreateMon(&mon, SPECIES_VULPIX, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilitySlot);
    EXPECT_EQ(GetMonTierPoints(&mon), 6);
    FlagSet(FLAG_BADGE08_GET);
    EXPECT_EQ(GetMonTierPoints(&mon), 5);
}

TEST("Elastic-tests: Merge guard: EV cap uses the highest earned badge without requiring earlier flags")
{
    FlagSet(FLAG_EV_MODE);
    FlagSet(FLAG_BADGE06_GET);
    EXPECT_EQ(GetEVStatCap(), 228);
}

TEST("Elastic-tests: Merge guard: Electric monotype seeds only its Ground resist berry")
{
    VarSet(VAR_MONOTYPE, TYPE_ELECTRIC - 1);
    PopulateMonotypeResistBerriesInPC();

    EXPECT(CheckPCHasItem(ITEM_SHUCA_BERRY, 12));
    EXPECT(!CheckPCHasItem(ITEM_CHOPLE_BERRY, 1));
    EXPECT(!CheckPCHasItem(ITEM_YACHE_BERRY, 1));
}

TEST("Elastic-tests: Merge guard: Normal monotype seeds only its Fighting resist berry")
{
    VarSet(VAR_MONOTYPE, TYPE_NORMAL);
    PopulateMonotypeResistBerriesInPC();

    EXPECT(CheckPCHasItem(ITEM_CHOPLE_BERRY, 12));
    EXPECT(!CheckPCHasItem(ITEM_COLBUR_BERRY, 1));
}

TEST("Elastic-tests: Merge guard: Dragon monotype seeds Ice Dragon and Fairy resist berries")
{
    VarSet(VAR_MONOTYPE, TYPE_DRAGON - 1);
    PopulateMonotypeResistBerriesInPC();

    EXPECT(CheckPCHasItem(ITEM_YACHE_BERRY, 12));
    EXPECT(CheckPCHasItem(ITEM_HABAN_BERRY, 12));
    EXPECT(CheckPCHasItem(ITEM_ROSELI_BERRY, 12));
    EXPECT(!CheckPCHasItem(ITEM_CHOPLE_BERRY, 1));
}

TEST("Elastic-tests: Merge guard: Ghost monotype seeds Ghost and Dark resist berries")
{
    VarSet(VAR_MONOTYPE, TYPE_GHOST);
    PopulateMonotypeResistBerriesInPC();

    EXPECT(CheckPCHasItem(ITEM_KASIB_BERRY, 12));
    EXPECT(CheckPCHasItem(ITEM_COLBUR_BERRY, 12));
    EXPECT(!CheckPCHasItem(ITEM_CHOPLE_BERRY, 1));
}

TEST("Elastic-tests: Merge guard: Restricted item clause handles two duplicate groups independently")
{
    u16 leftovers = ITEM_LEFTOVERS;
    u16 blackSludge = ITEM_BLACK_SLUDGE;

    ZeroPlayerPartyMons();
    for (u32 i = 0; i < 4; i++)
        CreateMon(&gParties[B_TRAINER_PLAYER][i], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM, &leftovers);
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM, &blackSludge);
    SetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_HELD_ITEM, &leftovers);
    SetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_HELD_ITEM, &blackSludge);
    FlagSet(FLAG_RESTRICTED_MODE);

    BattleSetup_EnforceRestrictedModeItemClause();

    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_BLACK_SLUDGE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][3], MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT(CheckBagHasItem(ITEM_LEFTOVERS, 1));
    EXPECT(CheckBagHasItem(ITEM_BLACK_SLUDGE, 1));
}

TEST("Elastic-tests: Merge guard: Restricted item clause detects duplicates separated by an egg")
{
    u16 item = ITEM_LEFTOVERS;
    u8 isEgg = TRUE;

    ZeroPlayerPartyMons();
    for (u32 i = 0; i < 3; i++)
        CreateMon(&gParties[B_TRAINER_PLAYER][i], SPECIES_WOBBUFFET, 50, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM, &item);
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_IS_EGG, &isEgg);
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM, &item);
    SetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_HELD_ITEM, &item);
    FlagSet(FLAG_RESTRICTED_MODE);

    BattleSetup_EnforceRestrictedModeItemClause();

    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT(CheckBagHasItem(ITEM_LEFTOVERS, 1));
}

TEST("Elastic-tests: Merge guard: Free tutor eligibility rejects null Pokemon")
{
    EXPECT(!IsMonWithinMaxTierPoints(NULL, CENTER_TUTOR_MAX_TIER_POINTS));
    EXPECT(!IsMonWithinMaxTierPoints(NULL, MOVE_RELEARNER_MAX_TIER_POINTS));
}

TEST("Elastic-tests: Merge guard: Free tutor eligibility rejects eggs")
{
    struct Pokemon mon;
    u8 isEgg = TRUE;

    CreateMon(&mon, SPECIES_CATERPIE, 5, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_IS_EGG, &isEgg);
    EXPECT(!IsMonWithinMaxTierPoints(&mon, CENTER_TUTOR_MAX_TIER_POINTS));
    EXPECT(!IsMonWithinMaxTierPoints(&mon, MOVE_RELEARNER_MAX_TIER_POINTS));
}

TEST("Elastic-tests: Ability tutor offers and applies either distinct niche ability")
{
    u16 choice = 0;
    PARAMETRIZE { choice = 0; }
    PARAMETRIZE { choice = 1; }
    u8 abilitySlot = FindAbilitySlot(SPECIES_LITLEO, ABILITY_UNNERVE);

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_LITLEO, 20, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_ABILITY_NUM, &abilitySlot);
    gSpecialVar_0x8004 = 0;

    EXPECT_EQ(GetTutorAbility(), 2);
    EXPECT_EQ(StringCompare(gStringVar2, gAbilitiesInfo[ABILITY_RIVALRY].name), 0);
    EXPECT_EQ(StringCompare(gStringVar3, gAbilitiesInfo[ABILITY_MOXIE].name), 0);

    gSpecialVar_Result = choice;
    SetTutorAbility();
    EXPECT_EQ(GetMonAbility(&gPlayerParty[0]), choice ? ABILITY_MOXIE : ABILITY_RIVALRY);
}

TEST("Elastic-tests: Ability tutor applies its only option regardless of stale menu result")
{
    u8 abilitySlot = FindAbilitySlot(SPECIES_FLETCHLING, ABILITY_GALE_WINGS);

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_FLETCHLING, 20, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_ABILITY_NUM, &abilitySlot);
    gSpecialVar_0x8004 = 0;

    EXPECT_EQ(GetTutorAbility(), 1);
    EXPECT_EQ(StringCompare(gStringVar2, gAbilitiesInfo[ABILITY_BIG_PECKS].name), 0);

    gSpecialVar_Result = 99;
    SetTutorAbility();
    EXPECT_EQ(GetMonAbility(&gPlayerParty[0]), ABILITY_BIG_PECKS);
}

TEST("Elastic-tests: Ability tutor leaves Pokemon with no niche option unchanged")
{
    u8 abilitySlot = FindAbilitySlot(SPECIES_BULBASAUR, ABILITY_OVERGROW);

    ZeroPlayerPartyMons();
    CreateMon(&gPlayerParty[0], SPECIES_BULBASAUR, 20, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&gPlayerParty[0], MON_DATA_ABILITY_NUM, &abilitySlot);
    gSpecialVar_0x8004 = 0;

    EXPECT_EQ(GetTutorAbility(), 0);
    gSpecialVar_Result = 0;
    SetTutorAbility();
    EXPECT_EQ(GetMonAbility(&gPlayerParty[0]), ABILITY_OVERGROW);
}

TEST("Elastic-tests: Resource free tutors account for Beedrill's Mega potential")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_BEEDRILL, 20, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(!IsMonWithinMaxTierPoints(&mon, CENTER_TUTOR_MAX_TIER_POINTS));
    EXPECT(!IsMonWithinMaxTierPoints(&mon, MOVE_RELEARNER_MAX_TIER_POINTS));
    FlagSet(FLAG_BADGE05_GET);
    EXPECT(!IsMonWithinMaxTierPoints(&mon, CENTER_TUTOR_MAX_TIER_POINTS));
    EXPECT(!IsMonWithinMaxTierPoints(&mon, MOVE_RELEARNER_MAX_TIER_POINTS));
}

TEST("Elastic-tests: Resource free tutors inspect stronger future evolutions")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_CATERPIE, 5, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(!IsMonWithinMaxTierPoints(&mon, CENTER_TUTOR_MAX_TIER_POINTS));
    EXPECT(!IsMonWithinMaxTierPoints(&mon, MOVE_RELEARNER_MAX_TIER_POINTS));
    EXPECT_EQ(GetMonTierPoints(&mon), 1);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 4);
    FlagSet(FLAG_BADGE04_GET);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 2);
    EXPECT(IsMonWithinMaxTierPoints(&mon, CENTER_TUTOR_MAX_TIER_POINTS));
    EXPECT(IsMonWithinMaxTierPoints(&mon, MOVE_RELEARNER_MAX_TIER_POINTS));
    EXPECT(IsMonWithinMaxTierPoints(&mon, TM_REIMBURSEMENT_MAX_TIER_POINTS));
    EXPECT(!IsMonWithinMaxTierPoints(&mon, 1));
}

TEST("Elastic-tests: MaxTierPoints checks hidden abilities without changing the Pokemon")
{
    struct Pokemon mon;
    struct Pokemon original;
    u8 abilitySlot = FindAbilitySlot(SPECIES_VULPIX, ABILITY_FLASH_FIRE);

    CreateMon(&mon, SPECIES_VULPIX, 5, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_ABILITY_NUM, &abilitySlot);
    FlagSet(FLAG_BADGE04_GET);
    EXPECT_EQ(GetMonTierPoints(&mon), 1);
    original = mon;
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 6);
    EXPECT_EQ(memcmp(&mon, &original, sizeof(mon)), 0);
}

TEST("Elastic-tests: MaxTierPoints checks every evolution branch")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_EEVEE, 5, 0, OTID_STRUCT_PLAYER_ID);
    // Vaporeon costs four, while several other branches cost three.
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 4);
}

TEST("Elastic-tests: MaxTierPoints cannot be lower than current Tier Points")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_PIDGEOTTO, 23, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&mon), 3);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 4);
}

TEST("Elastic-tests: MaxTierPoints includes terminal Mega Evolutions")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_PIDGEOT, 36, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&mon), 2);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 4);
}

TEST("Elastic-tests: Restricted teaching unlocks at the first level and agrees for boxed Pokemon")
{
    struct Pokemon mon;
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(SPECIES_VULPIX);
    u8 firstLevel = MAX_LEVEL;

    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
        if (learnset[i].move == MOVE_FLAMETHROWER)
            firstLevel = min(firstLevel, learnset[i].level);
    EXPECT(firstLevel > 1);
    CreateMon(&mon, SPECIES_VULPIX, firstLevel - 1, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(DoesMonMeetRestrictedTeachableMoveLevelCheck(&mon, MOVE_FLAMETHROWER));
    FlagSet(FLAG_RESTRICTED_MODE);
    EXPECT(!DoesMonMeetRestrictedTeachableMoveLevelCheck(&mon, MOVE_FLAMETHROWER));
    EXPECT(!DoesBoxMonMeetRestrictedTeachableMoveLevelCheck(&mon.box, MOVE_FLAMETHROWER));
    EXPECT(DoesMonMeetRestrictedTeachableMoveLevelCheck(&mon, MOVE_ENERGY_BALL));
    CreateMon(&mon, SPECIES_VULPIX, firstLevel, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(DoesMonMeetRestrictedTeachableMoveLevelCheck(&mon, MOVE_FLAMETHROWER));
    EXPECT(DoesBoxMonMeetRestrictedTeachableMoveLevelCheck(&mon.box, MOVE_FLAMETHROWER));
}

TEST("Elastic-tests: Restricted teaching leaves low MaxTierPoints Pokemon unrestricted")
{
    struct Pokemon mon;

    FlagSet(FLAG_RESTRICTED_MODE);
    CreateMon(&mon, SPECIES_BUTTERFREE, 1, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(DoesMonMeetRestrictedTeachableMoveLevelCheck(&mon, MOVE_PSYCHIC));
}

TEST("Elastic-tests: Item clause spends the final use, discards excess finds and keeps ordinary duplicates")
{
    enum Item honey = ITEM_HONEY;
    enum Item herb = ITEM_POWER_HERB;
    u8 gather = ITEM_SOURCE_HONEY_GATHER;
    u8 pickup = ITEM_SOURCE_PICKUP;
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    ZeroPlayerPartyMons();
    FlagSet(FLAG_RESTRICTED_MODE);
    FlagSet(FLAG_RESOURCE_MODE);
    VarSet(VAR_HONEY_GATHER_TAKEN, GENERATED_ITEM_LIMIT - 1);
    for (u32 i = 0; i < 6; i++)
    {
        CreateMon(&party[i], SPECIES_COMBEE, 50, 0, OTID_STRUCT_PLAYER_ID);
        SetMonData(&party[i], MON_DATA_HELD_ITEM, i < 4 ? &honey : &herb);
    }
    SetMonData(&party[1], MON_DATA_ITEM_SOURCE, &gather);
    SetMonData(&party[2], MON_DATA_ITEM_SOURCE, &gather);
    SetMonData(&party[5], MON_DATA_ITEM_SOURCE, &pickup);

    BattleSetup_EnforceRestrictedModeItemClause();
    BattleSetup_EnforceRestrictedModeItemClause();

    EXPECT_EQ(GetMonData(&party[0], MON_DATA_HELD_ITEM), ITEM_HONEY);
    EXPECT_EQ(GetMonData(&party[4], MON_DATA_HELD_ITEM), ITEM_POWER_HERB);
    for (u32 i = 1; i < 6; i++)
    {
        if (i == 4)
            continue;
        EXPECT_EQ(GetMonData(&party[i], MON_DATA_HELD_ITEM), ITEM_NONE);
        EXPECT_EQ(GetMonData(&party[i], MON_DATA_ITEM_SOURCE), ITEM_SOURCE_NONE);
    }
    EXPECT_EQ(VarGet(VAR_HONEY_GATHER_TAKEN), GENERATED_ITEM_LIMIT);
    EXPECT_EQ(VarGet(VAR_PICKUP_TAKEN), 1);
    EXPECT(CheckBagHasItem(ITEM_HONEY, 2));
    EXPECT(!CheckBagHasItem(ITEM_HONEY, 3));
    EXPECT(!CheckPCHasItem(ITEM_HONEY, 1));
    EXPECT(CheckBagHasItem(ITEM_POWER_HERB, 1));
}
