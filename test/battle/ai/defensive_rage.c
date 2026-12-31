#include "global.h"
#include "test/battle.h"
#include "battle_ai_main.h"

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage assumes contact until a threatening physical move is revealed")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_SUDOWOODO) { Level(50); Attack(100); Speed(10); MaxHP(900); HP(900); Moves(MOVE_ROCK_THROW); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(20); }
        OPPONENT(SPECIES_TANGELA) {
            MaxHP(116); HP(116); Defense(100); Speed(100); Item(ITEM_ROCKY_HELMET);
            Moves(MOVE_RAGE, MOVE_ABSORB, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_ROCK_THROW, hit: TRUE); EXPECT_MOVE(opponent, MOVE_AMNESIA); }
        TURN { MOVE(player, MOVE_ROCK_THROW, hit: TRUE); SCORE_GT(opponent, MOVE_RAGE, MOVE_AMNESIA); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage discounts Helmet against known Long Reach")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_OVERGROW; }
    PARAMETRIZE { ability = ABILITY_LONG_REACH; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ASSUME_STAB | AI_FLAG_ABILITY_OMNISCIENCE);
        PLAYER(SPECIES_ROWLET) { Level(50); Ability(ability); Attack(100); Speed(10); Moves(MOVE_PECK); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(20); }
        OPPONENT(SPECIES_TANGELA) {
            MaxHP(160); HP(160); Defense(100); Speed(100); Item(ITEM_ROCKY_HELMET);
            Moves(MOVE_RAGE, MOVE_ABSORB, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        TURN {
            if (ability == ABILITY_LONG_REACH) { EXPECT_MOVE(opponent, MOVE_RAGE); }
            else { EXPECT_MOVE(opponent, MOVE_AMNESIA); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage saves Rest for status or exhausted Synthesis")
{
    u32 status, pp;
    PARAMETRIZE { status = STATUS1_POISON; pp = 5; }
    PARAMETRIZE { status = STATUS1_BURN; pp = 5; }
    PARAMETRIZE { status = STATUS1_NONE; pp = 5; }
    PARAMETRIZE { status = STATUS1_NONE; pp = 0; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_TANGELA) {
            MaxHP(200); HP(80); Status1(status); Item(ITEM_ROCKY_HELMET);
            MovesWithPP({MOVE_RAGE, 20}, {MOVE_REST, 5}, {MOVE_SYNTHESIS, pp}, {MOVE_AMNESIA, 10});
        }
    } WHEN {
        TURN {
            if (status || !pp) { EXPECT_MOVE(opponent, MOVE_REST); }
            else { EXPECT_MOVE(opponent, MOVE_SYNTHESIS); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage can heal before finishing a weak foe with reserves")
{
    bool32 reserves;
    PARAMETRIZE { reserves = TRUE; }
    PARAMETRIZE { reserves = FALSE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Speed(10); Moves(MOVE_PROTECT); }
        if (reserves) { PLAYER(SPECIES_WOBBUFFET) { Speed(20); } }
        OPPONENT(SPECIES_TANGELA) {
            MaxHP(200); HP(120); Speed(100); Item(ITEM_ROCKY_HELMET);
            Moves(MOVE_RAGE, MOVE_REST, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        TURN {
            if (reserves) { MOVE(player, MOVE_PROTECT); SCORE_EQ(opponent, MOVE_RAGE, MOVE_SYNTHESIS); }
            else { EXPECT_MOVE(opponent, MOVE_RAGE); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage continues through a safe recovery window")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_EEVEE) { Level(50); Attack(100); Speed(10); MaxHP(400); HP(400); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_TANGELA) {
            MaxHP(200); HP(150); Defense(100); Speed(100); Item(ITEM_ROCKY_HELMET);
            Moves(MOVE_RAGE, MOVE_ABSORB, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); EXPECT_MOVE(opponent, MOVE_RAGE); }
        TURN { MOVE(player, MOVE_TACKLE); SCORE_GT(opponent, MOVE_RAGE, MOVE_SYNTHESIS); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage uses Dragon Tera against inferred Fire STAB with an ineligible reserve")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_SMART_TERA | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_TORCHIC) { Level(50); SpAttack(100); Speed(10); Moves(MOVE_EMBER); }
        OPPONENT(SPECIES_TANGELA) {
            MaxHP(200); HP(200); SpDefense(100); Speed(100); TeraType(TYPE_DRAGON); Item(ITEM_ROCKY_HELMET);
            Moves(MOVE_RAGE, MOVE_ABSORB, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
        OPPONENT(SPECIES_FLABEBE) { Speed(20); TeraType(TYPE_MYSTERY); }
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER); EXPECT_MOVE(opponent, MOVE_RAGE, gimmick: GIMMICK_TERA); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage respects Leer and Heal Block after a safe first Amnesia")
{
    enum Move counter;
    PARAMETRIZE { counter = MOVE_HEAL_BLOCK; }
    PARAMETRIZE { counter = MOVE_LEER; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_WOBBUFFET) { Moves(counter, MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_TANGELA) {
            MaxHP(200); HP(180); Item(ITEM_ROCKY_HELMET);
            Moves(MOVE_RAGE, MOVE_ABSORB, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        TURN { MOVE(player, counter); EXPECT_MOVE(opponent, MOVE_AMNESIA); }
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_RAGE); SCORE_EQ_VAL(opponent, MOVE_AMNESIA, AI_SCORE_DEFAULT); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage boosts against special pressure even without reserves")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_TORCHIC) { Level(50); SpAttack(100); Speed(10); Moves(MOVE_EMBER); }
        OPPONENT(SPECIES_TANGELA) {
            MaxHP(160); HP(160); SpDefense(100); Speed(100); Item(ITEM_ROCKY_HELMET);
            Moves(MOVE_RAGE, MOVE_ABSORB, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER); EXPECT_MOVE(opponent, MOVE_AMNESIA); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage uses Synthesis against lethal hits")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_EEVEE) { Level(50); Attack(160); Speed(10); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_TANGELA) {
            MaxHP(100); HP(40); Defense(100); Speed(100); Status1(STATUS1_POISON); Item(ITEM_ROCKY_HELMET);
            Moves(MOVE_RAGE, MOVE_ABSORB, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); EXPECT_MOVE(opponent, MOVE_SYNTHESIS); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage prepares for reserves against weak contact at Tiana's level")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SMART_TRAINER);
        PLAYER(SPECIES_ZIGZAGOON) { Level(8); Speed(15); Moves(MOVE_TACKLE); }
        PLAYER(SPECIES_TORCHIC) { Level(8); Speed(13); Moves(MOVE_EMBER); }
        OPPONENT(SPECIES_TANGELA) {
            Level(8); Speed(16); Item(ITEM_ROCKY_HELMET); Ability(ABILITY_REGENERATOR); TeraType(TYPE_DRAGON);
            MovesWithPP({MOVE_RAGE, 20}, {MOVE_ABSORB, 10}, {MOVE_SYNTHESIS, 8}, {MOVE_AMNESIA, 20});
        }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); EXPECT_MOVE(opponent, MOVE_AMNESIA); }
        TURN { SWITCH(player, 1); }
        TURN { MOVE(player, MOVE_EMBER); }
    } SCENE {
        MESSAGE("The opposing Tangela used Amnesia!");
        MESSAGE("The opposing Tangela terastallized into the Dragon type!");
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage has a stronger second Amnesia preference while Helmet punishes contact")
{
    enum Item item;
    u32 chance;
    PARAMETRIZE { item = ITEM_ROCKY_HELMET; chance = 65; }
    PARAMETRIZE { item = ITEM_NONE; chance = 35; }
    PASSES_RANDOMLY(chance, 100, RNG_AI_STAT_CHANGE);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_EEVEE) { Level(50); Attack(100); Speed(10); Moves(MOVE_TACKLE); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(20); }
        OPPONENT(SPECIES_TANGELA) {
            MaxHP(200); HP(200); Defense(100); Speed(100); Item(item);
            Moves(MOVE_RAGE, MOVE_ABSORB, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); EXPECT_MOVE(opponent, MOVE_AMNESIA); }
        TURN { MOVE(player, MOVE_TACKLE); SCORE_GT(opponent, MOVE_AMNESIA, MOVE_RAGE); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage preparation requires the intact set after Monotype swaps")
{
    enum Move attack, recovery;
    PARAMETRIZE { attack = MOVE_RAGE; recovery = MOVE_REST; }
    PARAMETRIZE { attack = MOVE_RAGE; recovery = MOVE_ABSORB; }
    PARAMETRIZE { attack = MOVE_ABSORB; recovery = MOVE_LEECH_SEED; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_EEVEE) { Level(50); Attack(100); Moves(MOVE_TACKLE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_TANGELA) {
            MaxHP(200); HP(200); Defense(100); Item(ITEM_ROCKY_HELMET);
            Moves(attack, recovery, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        TURN {
            MOVE(player, MOVE_TACKLE);
            if (attack == MOVE_RAGE) { EXPECT_MOVE(opponent, MOVE_AMNESIA); }
            else { SCORE_EQ_VAL(opponent, MOVE_AMNESIA, AI_SCORE_DEFAULT); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage keeps Grass against inferred Fairy damage")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SMART_TRAINER);
        PLAYER(SPECIES_FLABEBE) { Level(8); Moves(MOVE_FAIRY_WIND); }
        OPPONENT(SPECIES_TANGELA) {
            Level(8); Item(ITEM_ROCKY_HELMET); Ability(ABILITY_REGENERATOR); TeraType(TYPE_DRAGON);
            Moves(MOVE_RAGE, MOVE_ABSORB, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_FAIRY_WIND); }
    } SCENE {
        NOT MESSAGE("The opposing Tangela terastallized into the Dragon type!");
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage holds Absorb against Rock for ten completed turns")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_GEODUDE) { MaxHP(900); HP(900); Speed(10); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_TANGELA) {
            Speed(100); Attack(20); SpAttack(100);
            Moves(MOVE_RAGE, MOVE_ABSORB, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        for (u32 i = 0; i < 10; i++)
            TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_RAGE); }
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_ABSORB); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage allows early Absorb for a KO or Rage immunity")
{
    enum Species species;
    PARAMETRIZE { species = SPECIES_GEODUDE; }
    PARAMETRIZE { species = SPECIES_DUSKULL; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(species) { HP(species == SPECIES_GEODUDE ? 30 : 100); Speed(10); SpDefense(80); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_TANGELA) {
            Level(50); Speed(100); Attack(20); SpAttack(100);
            Moves(MOVE_RAGE, MOVE_ABSORB, MOVE_SYNTHESIS, MOVE_AMNESIA);
        }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_ABSORB); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Defensive Rage drains to survive a lethal physical hit only without Synthesis")
{
    u32 pp;
    PARAMETRIZE { pp = 0; }
    PARAMETRIZE { pp = 5; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_GEODUDE) {
            Level(50); Speed(10); MaxHP(400); HP(400); SpDefense(80); Moves(MOVE_SEISMIC_TOSS);
        }
        OPPONENT(SPECIES_TANGELA) {
            Level(50); MaxHP(200); HP(40); Speed(100); SpAttack(100);
            MovesWithPP({MOVE_RAGE, 20}, {MOVE_ABSORB, 10}, {MOVE_SYNTHESIS, pp}, {MOVE_AMNESIA, 10});
        }
    } WHEN {
        TURN {
            MOVE(player, MOVE_SEISMIC_TOSS);
            if (pp) { EXPECT_MOVE(opponent, MOVE_SYNTHESIS); }
            else { EXPECT_MOVE(opponent, MOVE_ABSORB); }
        }
    }
}
