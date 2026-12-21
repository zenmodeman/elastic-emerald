#include "global.h"
#include "test/battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"

AI_SINGLE_BATTLE_TEST("Elastic-tests: Cute Charm lets Fake Tears save a turn only against an eligible target")
{
    u32 gender;
    PARAMETRIZE { gender = MON_MALE; }
    PARAMETRIZE { gender = MON_FEMALE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_MOVE_OMNISCIENCE | AI_FLAG_ABILITY_OMNISCIENCE);
        // Three Water Pulses, two after -2, one after -3.
        PLAYER(SPECIES_RATTATA) {
            Gender(gender); Ability(ABILITY_RUN_AWAY); Level(20); Speed(10);
            MaxHP(57); HP(57); SpDefense(100); Moves(MOVE_SEISMIC_TOSS);
        }
        OPPONENT(SPECIES_SKITTY) {
            Gender(MON_FEMALE); Ability(ABILITY_CUTE_CHARM); Level(50); Speed(20);
            MaxHP(60); HP(60); SpAttack(100); Moves(MOVE_FAKE_TEARS, MOVE_WATER_PULSE);
        }
    } WHEN {
        TURN {
            if (gender == MON_MALE) { SCORE_EQ_VAL(opponent, MOVE_FAKE_TEARS, AI_SCORE_DEFAULT + DECENT_EFFECT); }
            else { SCORE_LT_VAL(opponent, MOVE_FAKE_TEARS, AI_SCORE_DEFAULT + DECENT_EFFECT); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Cute Charm Attract competes in a long fight and yields to a two-hit finish")
{
    u32 hp, bonus;
    PARAMETRIZE { hp = 100; bonus = WEAK_EFFECT; }
    PARAMETRIZE { hp = 40; bonus = NO_INCREASE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_RATTATA) { Gender(MON_MALE); MaxHP(100); HP(hp); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SKITTY) { Gender(MON_FEMALE); Ability(ABILITY_CUTE_CHARM); Level(20); Moves(MOVE_ATTRACT, MOVE_SEISMIC_TOSS); }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_ATTRACT, AI_SCORE_DEFAULT + bonus); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Cute Charm Attract sometimes beats ordinary damage against a paralyzed foe")
{
    PASSES_RANDOMLY(50, 100, RNG_AI_ATTRACT);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_RATTATA) { Gender(MON_MALE); Status1(STATUS1_PARALYSIS); MaxHP(100); HP(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SKITTY) { Gender(MON_FEMALE); Ability(ABILITY_CUTE_CHARM); Level(20); Moves(MOVE_ATTRACT, MOVE_SEISMIC_TOSS); }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_ATTRACT, AI_SCORE_DEFAULT + DECENT_EFFECT); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Metal Sound gets only Throat Spray credit when a Ghost blocks Round")
{
    enum Item item;
    PARAMETRIZE { item = ITEM_NONE; }
    PARAMETRIZE { item = ITEM_THROAT_SPRAY; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY);
        PLAYER(SPECIES_SHUPPET) { MaxHP(200); HP(200); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_MEOWTH_GALAR) { Level(9); Item(item); Moves(MOVE_METAL_SOUND, MOVE_ROUND, MOVE_METAL_CLAW, MOVE_GROWL); }
    } WHEN {
        TURN {
            SCORE_EQ_VAL(opponent, MOVE_METAL_SOUND, AI_SCORE_DEFAULT + (item == ITEM_NONE ? 0 : WEAK_EFFECT));
            SCORE_LT_VAL(opponent, MOVE_ROUND, AI_SCORE_DEFAULT);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Sand Veil competes with damage only when there is time to set sand")
{
    u32 hp, ownHP, bonus;
    PARAMETRIZE { hp = 100; ownHP = 100; bonus = WEAK_EFFECT; }
    PARAMETRIZE { hp = 40; ownHP = 100; bonus = NO_INCREASE; }
    PARAMETRIZE { hp = 100; ownHP = 20; bonus = NO_INCREASE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_RATTATA) { Level(20); MaxHP(100); HP(hp); Moves(MOVE_SEISMIC_TOSS); }
        OPPONENT(SPECIES_SANDSHREW) {
            Level(20); MaxHP(100); HP(ownHP); Ability(ABILITY_SAND_VEIL); Moves(MOVE_SANDSTORM, MOVE_SEISMIC_TOSS);
        }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_SANDSTORM, AI_SCORE_DEFAULT + bonus); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Throat Spray adds a point to a damaging sound move")
{
    enum Item item;
    PARAMETRIZE { item = ITEM_NONE; }
    PARAMETRIZE { item = ITEM_THROAT_SPRAY; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_RATTATA) { MaxHP(200); HP(200); SpDefense(100); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_MEOWTH_GALAR) { Level(9); Item(item); Moves(MOVE_ROUND, MOVE_METAL_SOUND); }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_ROUND, AI_SCORE_DEFAULT + BEST_DAMAGE_MOVE + (item == ITEM_NONE ? 0 : WEAK_EFFECT)); }
    }
}
