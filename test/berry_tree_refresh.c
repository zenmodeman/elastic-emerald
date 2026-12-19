#include "global.h"
#include "berry.h"
#include "item.h"
#include "constants/event_object_movement.h"
#include "test/test.h"
#include "../src/data/berry_trees.h"

static void RefreshTestPlot(u16 id)
{
    const struct ObjectEventTemplate object = {
        .movementType = MOVEMENT_TYPE_BERRY_TREE_GROWTH,
        .trainerRange_berryTreeId = id,
    };
    const struct MapEvents events = { .objectEventCount = 1, .objectEvents = &object };
    RefreshUnseenBerryTrees(&events);
}

TEST("Elastic-tests: Unseen trees pick up changed berries and out-of-range yields only")
{
    u32 id = 0;
    for (u32 i = 0; i < ARRAY_COUNT(sBerryTreeItems); i++)
        if (sBerryTreeItems[i] != ITEM_NONE)
            PARAMETRIZE_LABEL("plot %d", i) { id = i; }

    ClearBerryTrees();
    InitDefaultBerryTrees();
    struct BerryTree *tree = GetBerryTreeInfo(id);
    enum BerryId berry = ItemIdToBerryType(sBerryTreeItems[id]);
    const struct BerryInfo *info = GetBerryInfo(berry);
    EXPECT_EQ((u32)tree->berry, berry);
    EXPECT_EQ((u32)tree->stage, BERRY_STAGE_BERRIES);
    EXPECT(tree->stopGrowth);
    EXPECT_GE((u32)tree->berryYield, (u32)info->minYield);
    EXPECT_LE((u32)tree->berryYield, (u32)info->maxYield);

    tree->berry = berry == BERRY_ID_CHERI ? BERRY_ID_ORAN : BERRY_ID_CHERI;
    tree->berryYield = info->minYield;
    RefreshTestPlot(id);
    EXPECT_EQ((u32)tree->berry, berry);
    EXPECT(tree->stopGrowth);
    EXPECT_EQ((u32)tree->stage, BERRY_STAGE_BERRIES);

    for (u32 yield = 0; yield <= 31; yield++)
    {
        tree->berryYield = yield;
        tree->minutesUntilNextStage = 1;
        struct BerryTree before = *tree;
        RefreshTestPlot(id);
        EXPECT_GE((u32)tree->berryYield, (u32)info->minYield);
        EXPECT_LE((u32)tree->berryYield, (u32)info->maxYield);
        if (yield >= info->minYield && yield <= info->maxYield)
            EXPECT_EQ(memcmp(tree, &before, sizeof(before)), 0);
    }

    tree->stopGrowth = FALSE;
    tree->berryYield = 0;
    struct BerryTree seen = *tree;
    RefreshTestPlot(id);
    EXPECT_EQ(memcmp(tree, &seen, sizeof(seen)), 0);

    RemoveBerryTree(id);
    RefreshTestPlot(id);
    EXPECT_EQ((u32)tree->stage, BERRY_STAGE_NO_BERRY);
    EXPECT_EQ((u32)tree->berry, BERRY_ID_NONE);

    PlantBerryTree(id, berry, BERRY_STAGE_PLANTED, TRUE);
    struct BerryTree planted = *tree;
    RefreshTestPlot(id);
    EXPECT_EQ(memcmp(tree, &planted, sizeof(planted)), 0);
}

TEST("Elastic-tests: Map refresh ignores unconfigured plots and non-tree objects")
{
    ClearBerryTrees();
    for (u32 id = 0; id < ARRAY_COUNT(sBerryTreeItems); id++)
    {
        PlantBerryTree(id, BERRY_ID_CHERI, BERRY_STAGE_BERRIES, FALSE);
        GetBerryTreeInfo(id)->berryYield = 0;
        if (sBerryTreeItems[id] == ITEM_NONE)
            RefreshTestPlot(id);
    }

    struct ObjectEventTemplate object = { .movementType = MOVEMENT_TYPE_NONE };
    const struct MapEvents events = { .objectEventCount = 1, .objectEvents = &object };
    for (u32 id = 0; id < ARRAY_COUNT(sBerryTreeItems); id++)
    {
        object.trainerRange_berryTreeId = id;
        RefreshUnseenBerryTrees(&events);
        EXPECT_EQ((u32)GetBerryTreeInfo(id)->berryYield, 0);
    }
}
