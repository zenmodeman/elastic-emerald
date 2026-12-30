#include "global.h"
#include "test/battle.h"

TO_DO_BATTLE_TEST("TODO: Write Figy Berry (Hold Effect) test titles")

SINGLE_BATTLE_TEST("Elastic-tests: flavor Berries restore 40 percent of HP, doubled by Ripen")
{
    enum Item item = ITEM_NONE;
    enum Ability ability = ABILITY_NONE;

    for (enum Item candidate = ITEM_NONE + 1; candidate < ITEMS_COUNT; candidate++)
    {
        if (gItemsInfo[candidate].holdEffect == HOLD_EFFECT_CONFUSE_FLAVOR)
        {
            PARAMETRIZE { item = candidate; ability = ABILITY_SHADOW_TAG; }
            PARAMETRIZE { item = candidate; ability = ABILITY_RIPEN; }
        }
    }

    GIVEN {
        ASSUME(B_CONFUSE_BERRIES_HEAL >= GEN_7);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(20); Item(item); Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_BERRY, player);
        HP_BAR(player, damage: ability == ABILITY_RIPEN ? -160 : -80);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: flavor Berries retain their configured activation threshold")
{
    u32 hp;
    PARAMETRIZE { hp = 50; }
    PARAMETRIZE { hp = 51; }

    GIVEN {
        ASSUME(B_CONFUSE_BERRIES_HEAL >= GEN_7);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(hp); Item(ITEM_FIGY_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        if (hp == 50) {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_BERRY, player);
            HP_BAR(player, damage: -80);
        } else {
            NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_BERRY, player);
        }
    } THEN {
        EXPECT_EQ(player->item, hp == 50 ? ITEM_NONE : ITEM_FIGY_BERRY);
    }
}
