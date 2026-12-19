#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_WONDER_ROOM) == EFFECT_WONDER_ROOM);
    ASSUME(GetMoveCategory(MOVE_STRENGTH) == DAMAGE_CATEGORY_PHYSICAL);
    ASSUME(GetMoveCategory(MOVE_TRI_ATTACK) == DAMAGE_CATEGORY_SPECIAL);
    ASSUME(GetMovePower(MOVE_STRENGTH) == GetMovePower(MOVE_TRI_ATTACK));
    ASSUME(GetMoveType(MOVE_STRENGTH) == GetMoveType(MOVE_TRI_ATTACK));
}

SINGLE_BATTLE_TEST("Elastic-tests: Wonder Room swaps Defense and Sp. Def for physical and special damage", s16 damage)
{
    bool32 useWonderRoom;
    enum Move move;

    PARAMETRIZE { useWonderRoom = FALSE; move = MOVE_STRENGTH; }
    PARAMETRIZE { useWonderRoom = TRUE;  move = MOVE_STRENGTH; }
    PARAMETRIZE { useWonderRoom = FALSE; move = MOVE_TRI_ATTACK; }
    PARAMETRIZE { useWonderRoom = TRUE;  move = MOVE_TRI_ATTACK; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Attack(100); SpAttack(100); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Defense(200); SpDefense(100); Speed(50); }
    } WHEN {
        if (useWonderRoom)
            TURN { MOVE(player, MOVE_WONDER_ROOM); }
        TURN { MOVE(player, move); }
    } SCENE {
        if (useWonderRoom)
        {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_WONDER_ROOM, player);
            MESSAGE("It created a bizarre area in which Defense and Sp. Def stats are swapped!");
        }
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[3].damage);
        EXPECT_EQ(results[1].damage, results[2].damage);
        EXPECT_LT(results[0].damage, results[1].damage);
    }
}
