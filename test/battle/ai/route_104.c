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

AI_SINGLE_BATTLE_TEST("Elastic-tests: Ayumu sets prefer Attract against known noncontact attacks until a two-hit finish")
{
    u32 hp, bonus;
    enum Move fourth;
    PARAMETRIZE { hp = 200; fourth = MOVE_WATER_PULSE; bonus = DECENT_EFFECT; }
    PARAMETRIZE { hp = 200; fourth = MOVE_SWIFT;       bonus = WEAK_EFFECT; }
    PARAMETRIZE { hp = 10;  fourth = MOVE_WATER_PULSE; bonus = NO_INCREASE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_MOVE_OMNISCIENCE | AI_FLAG_ABILITY_OMNISCIENCE);
        PLAYER(SPECIES_RATTATA) { Gender(MON_MALE); Ability(ABILITY_RUN_AWAY); MaxHP(200); HP(hp); SpDefense(100); Moves(MOVE_BUBBLE); }
        OPPONENT(SPECIES_SKITTY) {
            Gender(MON_FEMALE); Ability(ABILITY_CUTE_CHARM); SpAttack(100);
            Moves(MOVE_ATTRACT, MOVE_CHARM, MOVE_FAKE_TEARS, fourth);
        }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_ATTRACT, AI_SCORE_DEFAULT + bonus); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Stufful sometimes prefers Attract even when contact can trigger Cute Charm")
{
    PASSES_RANDOMLY(75, 100, RNG_AI_ATTRACT);
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_MOVE_OMNISCIENCE | AI_FLAG_ABILITY_OMNISCIENCE);
        PLAYER(SPECIES_RATTATA) { Gender(MON_FEMALE); Ability(ABILITY_RUN_AWAY); MaxHP(200); HP(200); Defense(100); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_STUFFUL) {
            Gender(MON_MALE); Ability(ABILITY_CUTE_CHARM); Level(9);
            Moves(MOVE_ATTRACT, MOVE_BABY_DOLL_EYES, MOVE_CONFIDE, MOVE_TACKLE);
        }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_ATTRACT, AI_SCORE_DEFAULT + DECENT_EFFECT); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Skitty favors enhanced Fake Tears for partial progress without stacking rolls")
{
    enum Move support;
    u32 chance;
    PARAMETRIZE { support = MOVE_CHARM; chance = 75; }
    PARAMETRIZE { support = MOVE_CELEBRATE; chance = 50; }
    PASSES_RANDOMLY(chance, 100, RNG_AI_STAT_CHANGE);
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_MOVE_OMNISCIENCE | AI_FLAG_ABILITY_OMNISCIENCE);
        PLAYER(SPECIES_RATTATA) {
            Gender(MON_MALE); Ability(ABILITY_RUN_AWAY); Level(20); Speed(10);
            MaxHP(200); HP(200); SpDefense(100); Moves(MOVE_SEISMIC_TOSS);
        }
        OPPONENT(SPECIES_SKITTY) {
            Gender(MON_FEMALE); Ability(ABILITY_CUTE_CHARM); Level(50); Speed(20);
            MaxHP(60); HP(60); SpAttack(100); Moves(support, MOVE_FAKE_TEARS, MOVE_WATER_PULSE, MOVE_ATTRACT);
        }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_FAKE_TEARS, AI_SCORE_DEFAULT + DECENT_EFFECT); }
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
    PARAMETRIZE { hp = 100; ownHP = 40; bonus = WEAK_EFFECT; }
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

AI_SINGLE_BATTLE_TEST("Elastic-tests: Sand Veil sometimes favors sand when it survives two attacks")
{
    PASSES_RANDOMLY(75, 100, RNG_AI_SAND_VEIL);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_DUSTOX) { Ability(ABILITY_SHIELD_DUST); Level(20); Speed(10); MaxHP(100); HP(100); Moves(MOVE_SEISMIC_TOSS); }
        OPPONENT(SPECIES_SANDSHREW) {
            Level(20); Speed(20); MaxHP(100); HP(60); Ability(ABILITY_SAND_VEIL);
            Moves(MOVE_SANDSTORM, MOVE_SEISMIC_TOSS);
        }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_SANDSTORM, AI_SCORE_DEFAULT + DECENT_EFFECT); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: safe Sand Veil users sometimes choose Sandstorm over damage")
{
    PASSES_RANDOMLY(75, 100, RNG_AI_SAND_VEIL);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_MOVE_OMNISCIENCE);
        TIE_BREAK_SCORE(RNG_AI_SCORE_TIE_SINGLES, SCORE_TIE_HI, 0);
        PLAYER(SPECIES_DUSTOX) { Ability(ABILITY_SHIELD_DUST); Level(20); Speed(10); MaxHP(100); HP(100); Moves(MOVE_SEISMIC_TOSS); }
        OPPONENT(SPECIES_SANDSHREW) {
            Level(20); Speed(20); MaxHP(100); HP(60); Ability(ABILITY_SAND_VEIL);
            Moves(MOVE_SANDSTORM, MOVE_SEISMIC_TOSS);
        }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_SANDSTORM); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Sand Veil does not favor sand against evasion-ignoring abilities")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_NO_GUARD; }
    PARAMETRIZE { ability = ABILITY_ILLUMINATE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_MOVE_OMNISCIENCE | AI_FLAG_ABILITY_OMNISCIENCE);
        PLAYER(SPECIES_DUSTOX) { Ability(ability); Speed(10); MaxHP(100); HP(100); Moves(MOVE_SEISMIC_TOSS); }
        OPPONENT(SPECIES_SANDSHREW) {
            Level(20); Speed(20); MaxHP(100); HP(100); Ability(ABILITY_SAND_VEIL);
            Moves(MOVE_SANDSTORM, MOVE_SEISMIC_TOSS);
        }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_SANDSTORM, AI_SCORE_DEFAULT); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Sand Veil preserves independent weather synergy")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_DUSTOX) { Ability(ABILITY_SHIELD_DUST); Level(20); Speed(10); MaxHP(100); HP(100); Moves(MOVE_SEISMIC_TOSS); }
        OPPONENT(SPECIES_SANDSHREW) {
            Level(20); Speed(20); MaxHP(100); HP(40); Ability(ABILITY_SAND_VEIL);
            Item(ITEM_SMOOTH_ROCK); Moves(MOVE_SANDSTORM, MOVE_SEISMIC_TOSS);
        }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_SANDSTORM, AI_SCORE_DEFAULT + GOOD_EFFECT); }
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

AI_SINGLE_BATTLE_TEST("Elastic-tests: Stockpile Seel builds lasting evasion unless Sweet Scent is known")
{
    u64 flags;
    PARAMETRIZE { flags = AI_FLAG_BASIC_TRAINER; }
    PARAMETRIZE { flags = AI_FLAG_BASIC_TRAINER | AI_FLAG_MOVE_OMNISCIENCE; }
    GIVEN {
        AI_FLAGS(flags);
        PLAYER(SPECIES_ODDISH) { MaxHP(500); HP(500); Moves(MOVE_CELEBRATE, MOVE_SWEET_SCENT); }
        OPPONENT(SPECIES_SEEL) { Level(13); Moves(MOVE_STOCKPILE, MOVE_SWALLOW, MOVE_SKULL_BASH, MOVE_DOUBLE_TEAM); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_STOCKPILE); }
        TURN {
            MOVE(player, MOVE_CELEBRATE);
            if (flags & AI_FLAG_MOVE_OMNISCIENCE) { SCORE_LT_VAL(opponent, MOVE_DOUBLE_TEAM, AI_SCORE_DEFAULT); }
            else { SCORE_GT(opponent, MOVE_DOUBLE_TEAM, MOVE_SKULL_BASH); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: A lethal Skull Bash needs to survive the release turn")
{
    u32 speed;
    PARAMETRIZE { speed = 10; }
    PARAMETRIZE { speed = 30; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_ODDISH) { Speed(15); MaxHP(500); HP(500); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_RATTATA) { Level(30); Speed(20); HP(1); Moves(MOVE_SEISMIC_TOSS, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SEEL) {
            Level(13); MaxHP(120); HP(50); Speed(speed); Moves(MOVE_STOCKPILE, MOVE_SWALLOW, MOVE_SKULL_BASH, MOVE_DOUBLE_TEAM);
        }
    } WHEN {
        TURN { SWITCH(player, 1); EXPECT_MOVE(opponent, MOVE_STOCKPILE); }
        TURN {
            MOVE(player, MOVE_SEISMIC_TOSS);
            if (speed == 10) { SCORE_GT(opponent, MOVE_SWALLOW, MOVE_SKULL_BASH); EXPECT_MOVE(opponent, MOVE_SWALLOW); }
            else { SCORE_GT(opponent, MOVE_SKULL_BASH, MOVE_SWALLOW); EXPECT_MOVE(opponent, MOVE_SKULL_BASH); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Seel rebuilds after spending its last Stockpile on Swallow")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_ODDISH) { MaxHP(500); HP(500); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SEEL) {
            Level(13); MaxHP(120); HP(45); Moves(MOVE_STOCKPILE, MOVE_SWALLOW, MOVE_SKULL_BASH, MOVE_DOUBLE_TEAM);
        }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_STOCKPILE); }
        TURN { EXPECT_MOVE(opponent, MOVE_SWALLOW); }
        TURN { SCORE_GT(opponent, MOVE_STOCKPILE, MOVE_SWALLOW); EXPECT_MOVE(opponent, MOVE_STOCKPILE); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Exhausted Skull Bash retains the Stockpile plan while Chilling Water uses ordinary scoring")
{
    enum Move attack;
    PARAMETRIZE { attack = MOVE_SKULL_BASH; }
    PARAMETRIZE { attack = MOVE_CHILLING_WATER; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_ODDISH) { Moves(MOVE_SWEET_SCENT); }
        OPPONENT(SPECIES_SEEL) {
            MovesWithPP({MOVE_STOCKPILE, 10}, {MOVE_SWALLOW, 10}, {attack, 0}, {MOVE_DOUBLE_TEAM, 10});
        }
    } WHEN {
        TURN {
            if (attack == MOVE_SKULL_BASH) { SCORE_LT_VAL(opponent, MOVE_DOUBLE_TEAM, AI_SCORE_DEFAULT); }
            else { SCORE_GT_VAL(opponent, MOVE_DOUBLE_TEAM, AI_SCORE_DEFAULT - 1); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Dottler values parting confusion for a living Stockpile Seel")
{
    enum Move reserveMove;
    PARAMETRIZE { reserveMove = MOVE_STOCKPILE; }
    PARAMETRIZE { reserveMove = MOVE_CELEBRATE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_RATTATA) { Speed(10); Level(30); Moves(MOVE_SEISMIC_TOSS); }
        OPPONENT(SPECIES_DOTTLER) { HP(20); Speed(20); Moves(MOVE_SUPERSONIC); }
        OPPONENT(SPECIES_SEEL) { Speed(15); Moves(reserveMove, MOVE_SWALLOW, MOVE_CHILLING_WATER, MOVE_DOUBLE_TEAM); }
    } WHEN {
        TURN {
            if (reserveMove == MOVE_STOCKPILE) { SCORE_EQ_VAL(opponent, MOVE_SUPERSONIC, AI_SCORE_DEFAULT + GOOD_EFFECT); }
            else { SCORE_EQ_VAL(opponent, MOVE_SUPERSONIC, AI_SCORE_DEFAULT + DECENT_EFFECT); }
        }
    }
}

AI_DOUBLE_BATTLE_TEST("Elastic-tests: Sweet Scent supports a partner with imperfect accuracy")
{
    enum Move attack;
    PARAMETRIZE { attack = MOVE_SMOG; }
    PARAMETRIZE { attack = MOVE_TACKLE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY);
        PLAYER(SPECIES_RATTATA) { Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_RATTATA) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_MILCERY) { Moves(MOVE_SWEET_SCENT); }
        OPPONENT(SPECIES_STUNKY) { Moves(attack); }
    } WHEN {
        TURN {
            if (attack == MOVE_SMOG) { SCORE_GT_VAL(opponentLeft, MOVE_SWEET_SCENT, AI_SCORE_DEFAULT, target: playerLeft); }
            else { SCORE_EQ_VAL(opponentLeft, MOVE_SWEET_SCENT, AI_SCORE_DEFAULT, target: playerLeft); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: A partial Swallow leaves Seel able to charge behind the remaining boosts")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_MOVE_OMNISCIENCE);
        // Sweet Scent rules out evasion. The second pile is ready when
        // Seismic Toss takes Seel to half HP, so Gluttony saves one pile.
        PLAYER(SPECIES_GASTLY) { Level(60); Speed(10); Moves(MOVE_CELEBRATE, MOVE_SWEET_SCENT, MOVE_SEISMIC_TOSS); }
        PLAYER(SPECIES_ODDISH) { Speed(30); MaxHP(500); HP(500); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SEEL) {
            Level(13); Speed(20); MaxHP(120); HP(120); Ability(ABILITY_GLUTTONY);
            Moves(MOVE_STOCKPILE, MOVE_SWALLOW, MOVE_SKULL_BASH, MOVE_DOUBLE_TEAM);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_STOCKPILE); }
        TURN { MOVE(player, MOVE_SEISMIC_TOSS); EXPECT_MOVE(opponent, MOVE_STOCKPILE); }
        TURN { SWITCH(player, 1); EXPECT_MOVE(opponent, MOVE_SWALLOW); }
        TURN { EXPECT_MOVE(opponent, MOVE_DOUBLE_TEAM); }
        TURN {
            SCORE_GT_VAL(opponent, MOVE_SKULL_BASH, AI_SCORE_DEFAULT + BEST_DAMAGE_MOVE);
            SCORE_LT_VAL(opponent, MOVE_SWALLOW, AI_SCORE_DEFAULT);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Aqua Ring needs time to repay the setup turn")
{
    u32 hp;
    PARAMETRIZE { hp = 60; }
    PARAMETRIZE { hp = 61; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_MOVE_OMNISCIENCE);
        PLAYER(SPECIES_RATTATA) { Level(20); MaxHP(120); HP(120); Moves(MOVE_SEISMIC_TOSS); }
        OPPONENT(SPECIES_MARILL) { Level(20); MaxHP(100); HP(hp); Moves(MOVE_AQUA_RING, MOVE_SEISMIC_TOSS); }
    } WHEN {
        TURN {
            if (hp == 60) { SCORE_EQ_VAL(opponent, MOVE_AQUA_RING, AI_SCORE_DEFAULT); }
            else { SCORE_EQ_VAL(opponent, MOVE_AQUA_RING, AI_SCORE_DEFAULT + WEAK_EFFECT); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Seel sometimes contests a safe charge with a second evasion boost")
{
    PASSES_RANDOMLY(50, 100, RNG_AI_DOUBLE_TEAM);
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_ODDISH) { MaxHP(500); HP(500); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SEEL) {
            Level(13); Moves(MOVE_STOCKPILE, MOVE_SWALLOW, MOVE_SKULL_BASH, MOVE_DOUBLE_TEAM);
        }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_STOCKPILE); }
        TURN { EXPECT_MOVE(opponent, MOVE_DOUBLE_TEAM); }
        TURN { SCORE_EQ_VAL(opponent, MOVE_DOUBLE_TEAM, AI_SCORE_DEFAULT + GOOD_EFFECT); }
    }
}
