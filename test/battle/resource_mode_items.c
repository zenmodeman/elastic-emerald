#include "global.h"
#include "battle_util.h"
#include "event_data.h"
#include "item.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Elastic-tests: Non-Resource Mode restores a consumed held item after battle")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(100); HP(51); Item(ITEM_SITRUS_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        TryRestoreHeldItems();
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_SITRUS_BERRY);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Resource Mode spends a normally consumed held item")
{
    GIVEN {
        FLAG_SET(FLAG_RESOURCE_MODE);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(100); HP(51); Item(ITEM_SITRUS_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        TryRestoreHeldItems();
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_NONE);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Resource Mode restores a Flinged held item after battle")
{
    GIVEN {
        FLAG_SET(FLAG_RESOURCE_MODE);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_POISON_BARB); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FLING); }
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        TryRestoreHeldItems();
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_POISON_BARB);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Resource Mode restores a Knocked Off held item after battle")
{
    GIVEN {
        FLAG_SET(FLAG_RESOURCE_MODE);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_SITRUS_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_KNOCK_OFF); }
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        TryRestoreHeldItems();
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_SITRUS_BERRY);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Honey Gather still generates Honey after the third Bag use")
{
    GIVEN {
        FLAG_SET(FLAG_RESOURCE_MODE);
        VAR_SET(VAR_HONEY_GATHER_TAKEN, GENERATED_ITEM_LIMIT);
        PLAYER(SPECIES_COMBEE) { Ability(ABILITY_HONEY_GATHER); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
        EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), ITEM_HONEY);
        EXPECT_EQ(GetMonData(mon, MON_DATA_ITEM_SOURCE), ITEM_SOURCE_HONEY_GATHER);
        EXPECT_EQ(TryBagHeldItem(ITEM_HONEY, GetMonData(mon, MON_DATA_ITEM_SOURCE)), FALSE);
        EXPECT_EQ(VarGet(VAR_HONEY_GATHER_TAKEN), GENERATED_ITEM_LIMIT);
        EXPECT_EQ(CheckBagHasItem(ITEM_HONEY, 1), FALSE);
        EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), ITEM_HONEY);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Consuming generated Honey clears its source without using a Bag allowance")
{
    GIVEN {
        FLAG_SET(FLAG_RESOURCE_MODE);
        PLAYER(SPECIES_COMBEE) { MaxHP(100); HP(75); Ability(ABILITY_HONEY_GATHER); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } THEN {
        EXPECT_GT(player->hp, 75);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_NONE);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_ITEM_SOURCE), ITEM_SOURCE_NONE);
        EXPECT_EQ(VarGet(VAR_HONEY_GATHER_TAKEN), 0);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Pickup shares three Bag uses across items independently of Honey Gather")
{
    GIVEN {
        FLAG_SET(FLAG_RESOURCE_MODE);
        PLAYER(SPECIES_ZIGZAGOON) { Ability(ABILITY_PICKUP); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(100); HP(51); Item(ITEM_SITRUS_BERRY); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_ITEM_SOURCE), ITEM_SOURCE_PICKUP);
        EXPECT_EQ(VarGet(VAR_PICKUP_TAKEN), 0);
        EXPECT_EQ(TryBagHeldItem(ITEM_NONE, ITEM_SOURCE_PICKUP), FALSE);
        EXPECT_EQ(VarGet(VAR_PICKUP_TAKEN), 0);
        EXPECT(TryBagHeldItem(ITEM_SITRUS_BERRY, ITEM_SOURCE_PICKUP));
        EXPECT(TryBagHeldItem(ITEM_POWER_HERB, ITEM_SOURCE_PICKUP));
        EXPECT(TryBagHeldItem(ITEM_BERRY_JUICE, ITEM_SOURCE_PICKUP));
        EXPECT_EQ(TryBagHeldItem(ITEM_POWER_HERB, ITEM_SOURCE_PICKUP), FALSE);
        EXPECT_EQ(CheckBagHasItem(ITEM_POWER_HERB, 2), FALSE);
        EXPECT_EQ(VarGet(VAR_PICKUP_TAKEN), 3);
        EXPECT_EQ(VarGet(VAR_HONEY_GATHER_TAKEN), 0);
        EXPECT(TryBagHeldItem(ITEM_HONEY, ITEM_SOURCE_HONEY_GATHER));
        EXPECT(TryBagHeldItem(ITEM_HONEY, ITEM_SOURCE_NONE));
        EXPECT_EQ(VarGet(VAR_HONEY_GATHER_TAKEN), 1);
        EXPECT_EQ(CheckBagHasItem(ITEM_HONEY, 2), TRUE);
        VarSet(VAR_PICKUP_TAKEN, 0);
        VarSet(VAR_HONEY_GATHER_TAKEN, 0);
    }
}
