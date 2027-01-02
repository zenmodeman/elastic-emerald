#include "global.h"
#include "battle.h"
#include "battle_util.h"
#include "event_data.h"
#include "party_menu.h"
#include "pokemon.h"
#include "test/test.h"

TEST("Elastic-tests: Restricted Mode disables the Bag only in trainer battles")
{
    u32 savedFlags = gBattleTypeFlags;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    bool32 normal = IsAllowedToUseBag();
    FlagSet(FLAG_RESTRICTED_MODE);
    bool32 trainer = IsAllowedToUseBag();
    gBattleTypeFlags = 0;
    bool32 wild = IsAllowedToUseBag();
    gBattleTypeFlags = savedFlags;

    EXPECT(normal);
    EXPECT(!trainer);
    EXPECT(wild);
}

TEST("Elastic-tests: Restricted Ability Patches gate only Hidden Abilities at badges seven and eight")
{
    for (enum Species species = SPECIES_NONE + 1; species < NUM_SPECIES; species++)
    {
        if (!IsSpeciesEnabled(species))
            continue;
        enum Ability hidden = GetSpeciesAbility(species, 2);
        if (hidden == ABILITY_NONE || hidden == GetSpeciesAbility(species, 0))
            continue;

        bool32 badgeSeven = hidden == ABILITY_ELECTRIC_SURGE || hidden == ABILITY_PSYCHIC_SURGE;
        bool32 badgeEight = hidden == ABILITY_DRIZZLE || hidden == ABILITY_DROUGHT || hidden == ABILITY_GRASSY_SURGE
            || species == SPECIES_WINGULL || species == SPECIES_POLIWAG || species == SPECIES_POLIWHIRL
            || species == SPECIES_VULPIX_ALOLA || species == SPECIES_NINETALES_ALOLA
            || species == SPECIES_MAREANIE || species == SPECIES_TOXAPEX;

        FlagClear(FLAG_BADGE07_GET);
        FlagClear(FLAG_BADGE08_GET);
        FlagClear(FLAG_RESTRICTED_MODE);
        EXPECT(!IsAbilityPatchRestricted(species, 2));
        FlagSet(FLAG_RESTRICTED_MODE);
        EXPECT(!IsAbilityPatchRestricted(species, 0));
        EXPECT_EQ(IsAbilityPatchRestricted(species, 2), badgeSeven || badgeEight);
        FlagSet(FLAG_BADGE07_GET);
        EXPECT_EQ(IsAbilityPatchRestricted(species, 2), badgeEight);
        FlagSet(FLAG_BADGE08_GET);
        EXPECT(!IsAbilityPatchRestricted(species, 2));
    }
}

TEST("Elastic-tests: Wild Chansey always holds Lucky Punch or a rare Lucky Egg")
{
    struct Pokemon *lead = &gParties[B_TRAINER_PLAYER][0];
    u8 abilitySlot = 0;

    CreateMon(lead, SPECIES_CHANSEY, 20, 0, OTID_STRUCT_PLAYER_ID);
    for (u32 roll = 0; roll < 100; roll++)
        EXPECT_EQ(GetWildChanseyHeldItem(roll), roll < 95 ? ITEM_LUCKY_PUNCH : ITEM_LUCKY_EGG);

    CreateMon(lead, SPECIES_BUTTERFREE, 20, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(lead, MON_DATA_ABILITY_NUM, &abilitySlot);
    EXPECT_EQ(GetMonAbility(lead), ABILITY_COMPOUND_EYES);
    for (u32 roll = 0; roll < 100; roll++)
        EXPECT_EQ(GetWildChanseyHeldItem(roll), roll < 80 ? ITEM_LUCKY_PUNCH : ITEM_LUCKY_EGG);
}
