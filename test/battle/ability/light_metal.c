#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Elastic-tests: Light Metal and Heavy Metal affect the power of Low Kick", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_LIGHT_METAL; } //  10.0 - 24.9 kg  (40 power)
    PARAMETRIZE { ability = ABILITY_STALWART;    } //  25.0 - 49.9 kg  (60 power)
    PARAMETRIZE { ability = ABILITY_HEAVY_METAL; } // 200 kg minimum (120 power)

    GIVEN {
        ASSUME(GetMoveEffect(MOVE_SOAK) == EFFECT_OVERWRITE_TYPE);
        ASSUME(GetMoveArgType(MOVE_SOAK) == TYPE_WATER);
        ASSUME(GetSpeciesWeight(SPECIES_DURALUDON) == 400);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_DURALUDON) { Ability(ability); }
    } WHEN {
        TURN { MOVE(player, MOVE_SOAK); } // To remove super-effectiveness, as it was messing with calculations.
        TURN { MOVE(player, MOVE_LOW_KICK); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LOW_KICK, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } THEN {
        if (ability == ABILITY_STALWART)
            EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[i].damage);
        if (ability == ABILITY_HEAVY_METAL)
            EXPECT_MUL_EQ(results[0].damage, Q_4_12(3.0), results[i].damage);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Heavy Metal has a minimum effective weight of 200kg", s16 damage)
{
    u32 species;
    enum Ability ability;

    PARAMETRIZE { species = SPECIES_ARON;      ability = ABILITY_HEAVY_METAL; }
    PARAMETRIZE { species = SPECIES_HIPPOWDON; ability = ABILITY_NONE; }

    GIVEN {
        ASSUME(GetSpeciesWeight(SPECIES_ARON) == 600);
        ASSUME(GetSpeciesWeight(SPECIES_HIPPOWDON) == 3000);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Ability(ability); Defense(170); }
    } WHEN {
        TURN { MOVE(player, MOVE_SOAK); }
        TURN { MOVE(player, MOVE_LOW_KICK); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LOW_KICK, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Light Metal has a maximum effective weight of 40kg", s16 damage)
{
    u32 species;
    enum Ability ability;

    PARAMETRIZE { species = SPECIES_COPPERAJAH; ability = ABILITY_LIGHT_METAL; }
    PARAMETRIZE { species = SPECIES_LATIAS; ability = ABILITY_NONE; }

    GIVEN {
        ASSUME(GetSpeciesWeight(SPECIES_COPPERAJAH) == 6500);
        ASSUME(GetSpeciesWeight(SPECIES_LATIAS) == 400);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Ability(ability); Defense(170); }
    } WHEN {
        TURN { MOVE(player, MOVE_SOAK); }
        TURN { MOVE(player, MOVE_LOW_KICK); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LOW_KICK, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Light Metal still halves weights below its 40kg cap", s16 damage)
{
    u32 species;
    enum Ability ability;

    PARAMETRIZE { species = SPECIES_BIDOOF;  ability = ABILITY_LIGHT_METAL; }
    PARAMETRIZE { species = SPECIES_SILCOON; ability = ABILITY_NONE; }

    GIVEN {
        ASSUME(GetSpeciesWeight(SPECIES_BIDOOF) == 200);
        ASSUME(GetSpeciesWeight(SPECIES_SILCOON) == 100);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Ability(ability); Defense(170); }
    } WHEN {
        TURN { MOVE(player, MOVE_SOAK); }
        TURN { MOVE(player, MOVE_LOW_KICK); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

TO_DO_BATTLE_TEST("Light Metal and Heavy Metal don't affect Heavy Ball's multiplier")
