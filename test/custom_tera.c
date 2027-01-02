#include "global.h"
#include "battle_terastal.h"
#include "config/battle.h"
#include "event_data.h"
#include "pokemon.h"
#include "test/test.h"

static void SetMonotype(enum Type type)
{
    if (type == TYPE_NONE)
        VarSet(VAR_MONOTYPE, 0);
    else if (type > TYPE_MYSTERY)
        VarSet(VAR_MONOTYPE, type - 1);
    else
        VarSet(VAR_MONOTYPE, type);
}

TEST("Elastic-tests: Tera Orb charging remains intentionally cost free")
{
    EXPECT_EQ(B_FLAG_TERA_ORB_CHARGED, FLAG_TERA_CHARGED);
    EXPECT_EQ(B_FLAG_TERA_ORB_NO_COST, FLAG_TERA_CHARGED);
}

TEST("Elastic-tests: Random Tera assignment spans non-native types")
{
    EXPECT_EQ(GetCustomTeraType(SPECIES_JOLTEON, TYPE_WATER - 1), TYPE_WATER);
    EXPECT_EQ(GetCustomTeraType(SPECIES_JOLTEON, TYPE_MYSTERY - 1), TYPE_STELLAR);
}

TEST("Elastic-tests: Curated Tera assigns the latest electric-species types")
{
    FlagSet(FLAG_CURATED_TERA);

    EXPECT_EQ(GetCustomTeraType(SPECIES_JOLTEON, 0), TYPE_FIRE);
    EXPECT_EQ(GetCustomTeraType(SPECIES_VIKAVOLT, 0), TYPE_GRASS);
    EXPECT_EQ(GetCustomTeraType(SPECIES_RAICHU_ALOLA, 0), TYPE_NORMAL);
}

TEST("Elastic-tests: Curated Tera retains the surviving early Water-species adjustments")
{
    FlagSet(FLAG_CURATED_TERA);

    EXPECT_EQ(GetCustomTeraType(SPECIES_KRABBY, 0), TYPE_ROCK);
    EXPECT_EQ(GetCustomTeraType(SPECIES_KINGLER, 0), TYPE_ROCK);
    EXPECT_EQ(GetCustomTeraType(SPECIES_STARYU, 0), TYPE_NORMAL);
}

TEST("Elastic-tests: Monotype-compatible random Tera bypasses a curated type")
{
    FlagSet(FLAG_CURATED_TERA);
    SetMonotype(TYPE_WATER);

    EXPECT_EQ(GetCustomTeraType(SPECIES_JOLTEON, TYPE_WATER - 1), TYPE_WATER);
}

TEST("Elastic-tests: Pokemon creation stores its custom Tera assignment")
{
    struct Pokemon mon;

    FlagSet(FLAG_CURATED_TERA);
    CreateMonWithIVsPersonality(&mon, SPECIES_JOLTEON, 5, 0, 1);

    EXPECT_EQ(GetMonData(&mon, MON_DATA_TERA_TYPE), TYPE_FIRE);
}

TEST("Elastic-tests: Unset stored Tera type uses curated and monotype-aware assignment")
{
    struct Pokemon mon;
    enum Type typeNone = TYPE_NONE;

    CreateMonWithIVsPersonality(&mon, SPECIES_JOLTEON, 5, 0, TYPE_WATER - 1);
    SetMonData(&mon, MON_DATA_TERA_TYPE, &typeNone);

    FlagSet(FLAG_CURATED_TERA);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_TERA_TYPE), TYPE_FIRE);

    SetMonotype(TYPE_WATER);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_TERA_TYPE), TYPE_WATER);
}

TEST("Elastic-tests: Restricted Tera uses the current Tier Points at the three to four boundary")
{
    struct Pokemon mon;

    CreateMonWithIVsPersonality(&mon, SPECIES_JOLTEON, 50, 0, 1);
    EXPECT_EQ(GetMonTierPoints(&mon), 3);
    EXPECT(!IsRestrictedModeTeraBanned(&mon));

    CreateMonWithIVsPersonality(&mon, SPECIES_SWAMPERT, 50, 0, 1);
    EXPECT_EQ(GetMonTierPoints(&mon), 4);
    EXPECT(IsRestrictedModeTeraBanned(&mon));
}

TEST("Elastic-tests: Gigalith without Sand Stream clears the Restricted Tera cutoff after badge six")
{
    static const u8 sandStream[] = {6, 6, 6, 6, 6, 6, 5, 5, 4};
    static const u8 other[] = {4, 4, 4, 4, 4, 4, 3, 3, 3};
    struct Pokemon mon;

    CreateMonWithIVsPersonality(&mon, SPECIES_GIGALITH, 50, 0, 1);
    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        if (badges > 0)
            FlagSet(gBadgeFlags[badges - 1]);
        for (u8 slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
        {
            enum Ability ability = GetSpeciesAbility(SPECIES_GIGALITH, slot);
            if (ability == ABILITY_NONE)
                continue;

            u8 expected = ability == ABILITY_SAND_STREAM ? sandStream[badges] : other[badges];
            SetMonData(&mon, MON_DATA_ABILITY_NUM, &slot);
            EXPECT_EQ(GetMonTierPoints(&mon), expected);
            EXPECT_EQ(GetTierPointsAtBadgeCount(SPECIES_GIGALITH, ability, badges), expected);
            EXPECT_EQ(GetMonMaxTierPoints(&mon), sandStream[badges]);
            EXPECT_EQ(IsRestrictedModeTeraBanned(&mon), ability == ABILITY_SAND_STREAM || badges < 6);
        }
    }
}

TEST("Elastic-tests: Speed Boost evolution costs and Restricted Tera follow each ability's badge schedule")
{
    static const struct {
        enum Species species;
        u8 speedBoost[NUM_BADGES + 1];
        u8 other[NUM_BADGES + 1];
    } cases[] = {
        {SPECIES_BLAZIKEN,  {6, 6, 6, 6, 6, 5, 5, 5, 5}, {4, 4, 4, 4, 4, 3, 3, 3, 3}},
        {SPECIES_SHARPEDO,  {4, 4, 4, 4, 4, 4, 4, 4, 4}, {3, 3, 3, 3, 3, 3, 3, 3, 3}},
        {SPECIES_SCOLIPEDE, {5, 5, 5, 5, 5, 4, 4, 4, 4}, {4, 4, 4, 4, 4, 3, 3, 3, 3}},
        {SPECIES_YANMEGA,   {5, 5, 5, 5, 5, 5, 4, 4, 4}, {4, 4, 4, 4, 4, 4, 3, 3, 3}},
        {SPECIES_ESPATHRA,  {5, 5, 5, 5, 5, 5, 4, 4, 4}, {4, 4, 4, 4, 4, 3, 3, 3, 3}},
    };
    struct Pokemon mon;

    for (u32 badges = 0; badges <= NUM_BADGES; badges++)
    {
        if (badges > 0)
            FlagSet(gBadgeFlags[badges - 1]);
        for (u32 i = 0; i < ARRAY_COUNT(cases); i++)
        {
            enum Species species = cases[i].species;
            CreateMonWithIVsPersonality(&mon, species, 50, 0, 1);
            for (u8 slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
            {
                enum Ability ability = GetSpeciesAbility(species, slot);
                if (ability == ABILITY_NONE)
                    continue;

                u8 expected = ability == ABILITY_SPEED_BOOST ? cases[i].speedBoost[badges] : cases[i].other[badges];
                SetMonData(&mon, MON_DATA_ABILITY_NUM, &slot);
                EXPECT_EQ(GetTierPointsAtBadgeCount(species, ability, badges), expected);
                EXPECT_EQ(GetMonTierPoints(&mon), expected);
                EXPECT_EQ(IsRestrictedModeTeraBanned(&mon), expected >= 4);
            }
        }
    }
}

TEST("Elastic-tests: Former Restricted Tera exceptions use the same costs as the Tier Points preview")
{
    static const enum Species species[] = {
        SPECIES_AZUMARILL, SPECIES_DIGGERSBY, SPECIES_MEDICHAM,
        SPECIES_POLTEAGEIST_PHONY, SPECIES_POLTEAGEIST_ANTIQUE,
    };
    struct Pokemon mon;

    for (u32 i = 0; i < ARRAY_COUNT(species); i++)
    {
        CreateMonWithIVsPersonality(&mon, species[i], 50, 0, 1);
        for (u8 slot = 0; slot < NUM_ABILITY_SLOTS; slot++)
        {
            enum Ability ability = GetSpeciesAbility(species[i], slot);
            if (ability == ABILITY_NONE)
                continue;

            u8 expected = 4;
            SetMonData(&mon, MON_DATA_ABILITY_NUM, &slot);
            EXPECT_EQ(GetMonTierPoints(&mon), expected);
            EXPECT(IsRestrictedModeTeraBanned(&mon));
            for (u32 badges = 0; badges <= NUM_BADGES; badges++)
                EXPECT_EQ(GetTierPointsAtBadgeCount(species[i], ability, badges), expected);
        }
    }
}
