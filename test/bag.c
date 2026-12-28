#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "item_menu.h"
#include "pokemon.h"
#include "test/overworld_script.h"
#include "test/test.h"


TEST("Elastic-tests: Non-resource mode preserves hidden quantities for reusable TMs")
{
    EXPECT(GetItemImportance(ITEM_TM_TERA_BLAST));
    EXPECT(AddBagItem(ITEM_TM_TERA_BLAST, 6));
    EXPECT(CheckBagHasItem(ITEM_TM_TERA_BLAST, 6));
    EXPECT_EQ(GetItemDisplayQuantity(ITEM_TM_TERA_BLAST, 6), 1);

    FlagSet(FLAG_RESOURCE_MODE);
    EXPECT(!GetItemImportance(ITEM_TM_TERA_BLAST));
    EXPECT(CheckBagHasItem(ITEM_TM_TERA_BLAST, 6));
    EXPECT_EQ(GetItemDisplayQuantity(ITEM_TM_TERA_BLAST, 6), 6);
}

TEST("Elastic-tests: Resource mode stores and consumes multi-copy TM rewards")
{
    FlagSet(FLAG_RESOURCE_MODE);

    EXPECT(!GetItemImportance(ITEM_TM_TERA_BLAST));
    EXPECT(AddBagItem(ITEM_TM_TERA_BLAST, 6));
    EXPECT(CheckBagHasItem(ITEM_TM_TERA_BLAST, 6));
    EXPECT(RemoveBagItem(ITEM_TM_TERA_BLAST, 1));
    EXPECT(CheckBagHasItem(ITEM_TM_TERA_BLAST, 5));
}

TEST("Elastic-tests: Former HMs follow ordinary TM rules")
{
    static const enum Move moves[] = {MOVE_SURF, MOVE_CUT, MOVE_FLASH, MOVE_ROCK_SMASH};
    for (u32 i = 0; i < ARRAY_COUNT(moves); i++)
    {
        enum Item item = GetTMHMItemIdFromMoveId(moves[i]);
        EXPECT(!IsMoveHM(moves[i]));
        EXPECT(GetItemImportance(item));
        FlagSet(FLAG_RESOURCE_MODE);
        EXPECT(!GetItemImportance(item));
        EXPECT(AddBagItem(item, 2));
        EXPECT(RemoveBagItem(item, 1));
        EXPECT(CheckBagHasItem(item, 1));
        EXPECT(!CheckBagHasItem(item, 2));
        FlagClear(FLAG_RESOURCE_MODE);
    }
}

TEST("Elastic-tests: TMs are sorted correctly in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_TM_HM];

    ASSUME(GetItemPocket(ITEM_TM_RETURN) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM_HELPING_HAND) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM_LOW_KICK) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM_ICE_BEAM) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM_FLASH) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM_CHILLING_WATER) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM_DRAGON_CLAW) == POCKET_TM_HM);
    ASSUME(GetItemPocket(ITEM_TM_LIGHT_SCREEN) == POCKET_TM_HM);

    /*
     * Note: I would add a test to make sure that TMs are sorted correctly by move name,
     * but downstream users are likely to rearrange TMs so this would just be a nuisance.
     */

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_TM_RETURN;
        additem ITEM_TM_HELPING_HAND;
        additem ITEM_TM_LOW_KICK;
        additem ITEM_TM_ICE_BEAM;
        additem ITEM_TM_FLASH;
        additem ITEM_TM_CHILLING_WATER;
        additem ITEM_TM_DRAGON_CLAW;
        additem ITEM_TM_LIGHT_SCREEN;
    );

    SortItemsInBag(&gBagPockets[POCKET_TM_HM], SORT_BY_INDEX);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_TM_DRAGON_CLAW);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_TM_CHILLING_WATER);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TM_LOW_KICK);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_TM_HELPING_HAND);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_TM_ICE_BEAM);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_TM_LIGHT_SCREEN);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_TM_RETURN);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_TM_FLASH);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);
}

TEST("Berries are sorted correctly in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_BERRIES];

    ASSUME(GetItemPocket(ITEM_POMEG_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_MAGOST_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_KELPSY_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_MICLE_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_CHARTI_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_GANLON_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_ORAN_BERRY) == POCKET_BERRIES);
    ASSUME(GetItemPocket(ITEM_CHERI_BERRY) == POCKET_BERRIES);

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_POMEG_BERRY;
        additem ITEM_MAGOST_BERRY;
        additem ITEM_KELPSY_BERRY;
        additem ITEM_MICLE_BERRY;
        additem ITEM_CHARTI_BERRY;
        additem ITEM_GANLON_BERRY;
        additem ITEM_ORAN_BERRY;
        additem ITEM_CHERI_BERRY;
    );

    SortItemsInBag(&gBagPockets[POCKET_BERRIES], SORT_BY_INDEX);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_CHERI_BERRY);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_ORAN_BERRY);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_POMEG_BERRY);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_KELPSY_BERRY);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_MAGOST_BERRY);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_CHARTI_BERRY);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_GANLON_BERRY);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_MICLE_BERRY);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);

    SortItemsInBag(&gBagPockets[POCKET_BERRIES], SORT_ALPHABETICALLY);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_CHARTI_BERRY);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_CHERI_BERRY);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_GANLON_BERRY);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_KELPSY_BERRY);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_MAGOST_BERRY);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_MICLE_BERRY);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_ORAN_BERRY);
    EXPECT_EQ(pocket->itemSlots[7].itemId, ITEM_POMEG_BERRY);
    EXPECT_EQ(pocket->itemSlots[8].itemId, ITEM_NONE);
}

TEST("Items are correctly sorted and compacted in the bag")
{
    struct BagPocket *pocket = &gBagPockets[POCKET_ITEMS];
    memset(pocket->itemSlots, 0, sizeof(gSaveBlock1Ptr->bag.items));

    ASSUME(GetItemPocket(ITEM_NUGGET) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_BIG_NUGGET) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_TINY_MUSHROOM) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_BIG_MUSHROOM) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_PEARL) == POCKET_ITEMS);
    ASSUME(GetItemPocket(ITEM_BIG_PEARL) == POCKET_ITEMS);

    RUN_OVERWORLD_SCRIPT(
        additem ITEM_NUGGET;
        additem ITEM_BIG_NUGGET;
        additem ITEM_TINY_MUSHROOM;
        additem ITEM_BIG_MUSHROOM;
        additem ITEM_PEARL;
        additem ITEM_BIG_PEARL;
    );

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[0].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_BIG_NUGGET);
    EXPECT_EQ(pocket->itemSlots[1].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[2].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_BIG_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[3].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[4].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_BIG_PEARL);
    EXPECT_EQ(pocket->itemSlots[5].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);

    SortItemsInBag(&gBagPockets[POCKET_ITEMS], SORT_ALPHABETICALLY);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_BIG_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_BIG_NUGGET);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_BIG_PEARL);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);

    // Try removing the big items, check that everything is compacted correctly

    RUN_OVERWORLD_SCRIPT(
        removeitem ITEM_BIG_NUGGET;
        removeitem ITEM_BIG_MUSHROOM;
        removeitem ITEM_BIG_PEARL;
    );

    CompactItemsInBagPocket(POCKET_ITEMS);

    EXPECT_EQ(pocket->itemSlots[0].itemId, ITEM_NUGGET);
    EXPECT_EQ(pocket->itemSlots[0].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[1].itemId, ITEM_PEARL);
    EXPECT_EQ(pocket->itemSlots[1].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[2].itemId, ITEM_TINY_MUSHROOM);
    EXPECT_EQ(pocket->itemSlots[2].quantity, 1);
    EXPECT_EQ(pocket->itemSlots[3].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[4].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[5].itemId, ITEM_NONE);
    EXPECT_EQ(pocket->itemSlots[6].itemId, ITEM_NONE);
}

static bool32 IsMedicineForBagTest(enum Item item)
{
    switch (gItemsInfo[item].sortType)
    {
    case ITEM_TYPE_STATUS_RECOVERY:
        return item != ITEM_HONEY;
    case ITEM_TYPE_HEALTH_RECOVERY:
    case ITEM_TYPE_PP_RECOVERY:
    case ITEM_TYPE_STAT_BOOST_DRINK:
    case ITEM_TYPE_STAT_BOOST_FEATHER:
    case ITEM_TYPE_STAT_BOOST_MOCHI:
    case ITEM_TYPE_NATURE_MINT:
    case ITEM_TYPE_LEVEL_UP_ITEM:
        return TRUE;
    default:
        return FALSE;
    }
}

TEST("Elastic-tests: Medicine uses its own bag capacity")
{
    u32 inserted = 0;
    bool32 checkedOverflow = FALSE;

    EXPECT_EQ((u32)gBagPockets[POCKET_MEDICINE].capacity, BAG_MEDICINE_COUNT);
    EXPECT(AddBagItem(ITEM_HONEY, 1));
    for (enum Item item = ITEM_NONE + 1; item < ITEMS_COUNT; item++)
    {
        if (!IsMedicineForBagTest(item))
            continue;

        EXPECT_EQ(GetItemPocket(item), POCKET_MEDICINE);
        if (inserted < BAG_MEDICINE_COUNT)
        {
            EXPECT(AddBagItem(item, 1));
            EXPECT_EQ(GetBagItemId(POCKET_MEDICINE, inserted), item);
            inserted++;
        }
        else if (!checkedOverflow)
        {
            EXPECT(!AddBagItem(item, 1));
            EXPECT(!CheckBagHasItem(item, 1));
            EXPECT(AddPCItem(item, 1));
            EXPECT(CheckPCHasItem(item, 1));
            checkedOverflow = TRUE;
        }
    }
    EXPECT_EQ(inserted, BAG_MEDICINE_COUNT);
    EXPECT(checkedOverflow);
    EXPECT_EQ(GetBagItemId(POCKET_ITEMS, 0), ITEM_HONEY);
    EXPECT_EQ(GetBagItemId(POCKET_MEGA_STONES, 0), ITEM_NONE);
}

TEST("Elastic-tests: All configured Mega Stones fit in their own pocket")
{
    u32 inserted = 0;

    EXPECT_EQ((u32)gBagPockets[POCKET_MEGA_STONES].capacity, BAG_MEGA_STONES_COUNT);
    for (enum Item item = ITEM_NONE + 1; item < ITEMS_COUNT; item++)
    {
        if (gItemsInfo[item].sortType != ITEM_TYPE_MEGA_STONE)
            continue;

        EXPECT_EQ(GetItemPocket(item), POCKET_MEGA_STONES);
        EXPECT(AddBagItem(item, 1));
        EXPECT_EQ(GetBagItemId(POCKET_MEGA_STONES, inserted), item);
        inserted++;
    }
    EXPECT_GT(inserted, 0);
    EXPECT_EQ(GetBagItemId(POCKET_ITEMS, 0), ITEM_NONE);
    EXPECT_EQ(GetBagItemId(POCKET_MEDICINE, 0), ITEM_NONE);
}

#define EXTENDED_TM_ITEM(n) CAT(ITEM_TM, n),
static const enum Item sExtendedTMs[] =
{
    FOREACH_EXTENDED_TM_NUMBER(EXTENDED_TM_ITEM)
};
#undef EXTENDED_TM_ITEM

TEST("Elastic-tests: Extended numbered TMs have item metadata and fit in the TM pocket")
{
    EXPECT_EQ((u32)gBagPockets[POCKET_TM_HM].capacity, BAG_TMHM_COUNT);
    EXPECT_EQ((u32)gBagPockets[POCKET_KEY_ITEMS].capacity, BAG_KEYITEMS_COUNT);
    for (u32 i = 0; i < ARRAY_COUNT(sExtendedTMs); i++)
    {
        enum Item item = sExtendedTMs[i];

        EXPECT_EQ(GetItemPocket(item), POCKET_TM_HM);
        EXPECT(AddBagItem(item, 1));
        EXPECT_EQ(GetBagItemId(POCKET_TM_HM, i), item);
        EXPECT_EQ(GetBagItemQuantity(POCKET_TM_HM, i), 1);
    }
    EXPECT_EQ(GetBagItemId(POCKET_ITEMS, 0), ITEM_NONE);
}
