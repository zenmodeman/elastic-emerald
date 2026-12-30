#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Elastic-tests: Punishment ignores Defense stages unless Big Pecks protects them", s16 damage)
{
    enum Ability ability;
    enum Move setup;

    PARAMETRIZE { ability = ABILITY_KEEN_EYE; setup = MOVE_CELEBRATE; }
    PARAMETRIZE { ability = ABILITY_KEEN_EYE; setup = MOVE_IRON_DEFENSE; }
    PARAMETRIZE { ability = ABILITY_BIG_PECKS; setup = MOVE_CELEBRATE; }
    PARAMETRIZE { ability = ABILITY_BIG_PECKS; setup = MOVE_IRON_DEFENSE; }
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_PUNISHMENT) == EFFECT_PUNISHMENT);
        ASSUME_STAT_CHANGE(MOVE_IRON_DEFENSE, defense: +2);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ability); MaxHP(1000); HP(1000); }
    } WHEN {
        TURN { MOVE(opponent, setup); }
        TURN { MOVE(player, MOVE_PUNISHMENT, criticalHit: FALSE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[2].damage);
        EXPECT_GT(results[1].damage, results[0].damage);
        EXPECT_GT(results[1].damage, results[3].damage);
        EXPECT_GT(results[2].damage, results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Punishment ignores negative Defense stages", s16 damage)
{
    enum Move setup;
    PARAMETRIZE { setup = MOVE_CELEBRATE; }
    PARAMETRIZE { setup = MOVE_LEER; }
    GIVEN {
        ASSUME_STAT_CHANGE(MOVE_LEER, defense: -1);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(1000); HP(1000); }
    } WHEN {
        TURN { MOVE(player, setup); }
        TURN { MOVE(player, MOVE_PUNISHMENT, criticalHit: FALSE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}
