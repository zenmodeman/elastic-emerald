#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Elastic-tests: Heart Scale removes the gender check from Luvdisc's Attract and Captivate")
{
    enum Move move;
    enum Species user, target;
    enum Item userItem, targetItem;
    bool32 succeeds;

    PARAMETRIZE { move = MOVE_ATTRACT; user = SPECIES_LUVDISC; target = SPECIES_WOBBUFFET; userItem = ITEM_HEART_SCALE; targetItem = ITEM_NONE; succeeds = TRUE; }
    PARAMETRIZE { move = MOVE_ATTRACT; user = SPECIES_WOBBUFFET; target = SPECIES_LUVDISC; userItem = ITEM_NONE; targetItem = ITEM_HEART_SCALE; succeeds = FALSE; }
    PARAMETRIZE { move = MOVE_ATTRACT; user = SPECIES_LUVDISC; target = SPECIES_PORYGON; userItem = ITEM_HEART_SCALE; targetItem = ITEM_NONE; succeeds = TRUE; }
    PARAMETRIZE { move = MOVE_ATTRACT; user = SPECIES_LUVDISC; target = SPECIES_WOBBUFFET; userItem = ITEM_NONE; targetItem = ITEM_HEART_SCALE; succeeds = FALSE; }
    PARAMETRIZE { move = MOVE_CAPTIVATE; user = SPECIES_LUVDISC; target = SPECIES_WOBBUFFET; userItem = ITEM_HEART_SCALE; targetItem = ITEM_NONE; succeeds = TRUE; }
    PARAMETRIZE { move = MOVE_CAPTIVATE; user = SPECIES_WOBBUFFET; target = SPECIES_LUVDISC; userItem = ITEM_NONE; targetItem = ITEM_HEART_SCALE; succeeds = FALSE; }
    PARAMETRIZE { move = MOVE_CAPTIVATE; user = SPECIES_LUVDISC; target = SPECIES_PORYGON; userItem = ITEM_HEART_SCALE; targetItem = ITEM_NONE; succeeds = TRUE; }
    PARAMETRIZE { move = MOVE_CAPTIVATE; user = SPECIES_LUVDISC; target = SPECIES_WOBBUFFET; userItem = ITEM_NONE; targetItem = ITEM_NONE; succeeds = FALSE; }

    GIVEN {
        PLAYER(user) {
            Gender(user == SPECIES_PORYGON ? MON_GENDERLESS : MON_FEMALE);
            Item(userItem);
            if (user == SPECIES_LUVDISC)
                Ability(ABILITY_HYDRATION);
        }
        OPPONENT(target) {
            Gender(target == SPECIES_PORYGON ? MON_GENDERLESS : MON_FEMALE);
            Item(targetItem);
            if (target == SPECIES_LUVDISC)
                Ability(ABILITY_HYDRATION);
        }
    } WHEN {
        TURN { MOVE(player, move); }
    } THEN {
        if (move == MOVE_ATTRACT)
            EXPECT_EQ(opponent->volatiles.infatuation != 0, succeeds);
        else
            EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE - (succeeds ? 2 : 0));
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Heart Scale bypasses the gender check for Luvdisc's Cute Charm on contact")
{
    bool32 holderHasCuteCharm;

    PARAMETRIZE { holderHasCuteCharm = TRUE; }
    PARAMETRIZE { holderHasCuteCharm = FALSE; }

    GIVEN {
        if (holderHasCuteCharm) {
            PLAYER(SPECIES_PORYGON);
            OPPONENT(SPECIES_LUVDISC) { Item(ITEM_HEART_SCALE); Ability(ABILITY_CUTE_CHARM); }
        } else {
            PLAYER(SPECIES_LUVDISC) { Gender(MON_FEMALE); Item(ITEM_HEART_SCALE); }
            OPPONENT(SPECIES_CLEFAIRY) { Gender(MON_FEMALE); Ability(ABILITY_CUTE_CHARM); }
        }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, WITH_RNG(RNG_CUTE_CHARM, TRUE)); }
    } THEN {
        EXPECT_EQ(player->volatiles.infatuation != 0, holderHasCuteCharm);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Heart Scale lets Luvdisc's Cute Charm strengthen enticing debuffs regardless of gender")
{
    bool32 luvdiscUsesCharm;
    enum Item item;

    PARAMETRIZE { luvdiscUsesCharm = TRUE; item = ITEM_NONE; }
    PARAMETRIZE { luvdiscUsesCharm = TRUE; item = ITEM_HEART_SCALE; }
    PARAMETRIZE { luvdiscUsesCharm = FALSE; item = ITEM_NONE; }
    PARAMETRIZE { luvdiscUsesCharm = FALSE; item = ITEM_HEART_SCALE; }

    GIVEN {
        if (luvdiscUsesCharm) {
            PLAYER(SPECIES_LUVDISC) { Gender(MON_FEMALE); Ability(ABILITY_CUTE_CHARM); Item(item); }
            OPPONENT(SPECIES_PORYGON);
        } else {
            PLAYER(SPECIES_CLEFAIRY) { Gender(MON_FEMALE); Ability(ABILITY_CUTE_CHARM); }
            OPPONENT(SPECIES_LUVDISC) { Gender(MON_FEMALE); Item(item); }
        }
    } WHEN {
        TURN { MOVE(player, MOVE_CHARM); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE - (luvdiscUsesCharm && item == ITEM_HEART_SCALE ? 3 : 2));
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Heart Scale preserves ordinary Rivalry damage", s16 damage)
{
    enum Gender gender;
    enum Item item;

    PARAMETRIZE { gender = MON_MALE; item = ITEM_NONE; }
    PARAMETRIZE { gender = MON_MALE; item = ITEM_HEART_SCALE; }
    PARAMETRIZE { gender = MON_FEMALE; item = ITEM_NONE; }
    PARAMETRIZE { gender = MON_FEMALE; item = ITEM_HEART_SCALE; }

    GIVEN {
        PLAYER(SPECIES_NIDOKING) { Ability(ABILITY_RIVALRY); }
        OPPONENT(SPECIES_LUVDISC) { Gender(gender); Item(item); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
        EXPECT_GT(results[1].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Magic Room suppresses Luvdisc's Heart Scale")
{
    GIVEN {
        PLAYER(SPECIES_LUVDISC) { Gender(MON_FEMALE); Item(ITEM_HEART_SCALE); }
        OPPONENT(SPECIES_WOBBUFFET) { Gender(MON_FEMALE); }
    } WHEN {
        TURN { MOVE(player, MOVE_MAGIC_ROOM); }
        TURN { MOVE(player, MOVE_ATTRACT); }
    } THEN {
        EXPECT(!opponent->volatiles.infatuation);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: AI accounts for Heart Scale on the user of gender-dependent moves")
{
    enum Move move;
    bool32 luvdiscUsesMove;

    PARAMETRIZE { move = MOVE_ATTRACT; luvdiscUsesMove = TRUE; }
    PARAMETRIZE { move = MOVE_ATTRACT; luvdiscUsesMove = FALSE; }
    PARAMETRIZE { move = MOVE_CAPTIVATE; luvdiscUsesMove = TRUE; }
    PARAMETRIZE { move = MOVE_CAPTIVATE; luvdiscUsesMove = FALSE; }

    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_ITEM_OMNISCIENCE);
        if (luvdiscUsesMove) {
            PLAYER(SPECIES_WOBBUFFET) { Gender(MON_FEMALE); }
            OPPONENT(SPECIES_LUVDISC) { Gender(MON_FEMALE); Item(ITEM_HEART_SCALE); Moves(move, MOVE_CELEBRATE); }
        } else {
            PLAYER(SPECIES_LUVDISC) { Gender(MON_FEMALE); Item(ITEM_HEART_SCALE); }
            OPPONENT(SPECIES_WOBBUFFET) { Gender(MON_FEMALE); Moves(move, MOVE_CELEBRATE); }
        }
    } WHEN {
        TURN {
            if (luvdiscUsesMove)
                SCORE_GT(opponent, move, MOVE_CELEBRATE);
            else
                SCORE_EQ(opponent, move, MOVE_CELEBRATE);
        }
    }
}
