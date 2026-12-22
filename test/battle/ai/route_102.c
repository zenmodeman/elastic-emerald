#include "global.h"
#include "test/battle.h"
#include "battle_ai_main.h"
#include "battle_ai_util.h"

AI_SINGLE_BATTLE_TEST("Elastic-tests: Route 102 Flabebe weighs Grass resistance against a new weakness")
{
    enum Species species;
    enum Move attack;
    PARAMETRIZE { species = SPECIES_MUDKIP; attack = MOVE_WATER_GUN; }
    PARAMETRIZE { species = SPECIES_TORCHIC; attack = MOVE_EMBER; }
    GIVEN {
        Environment(BATTLE_ENVIRONMENT_GRASS);
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ASSUME_STAB);
        PLAYER(species) { Level(7); Speed(10); SpAttack(15); SpDefense(30); MaxHP(60); HP(60); Moves(attack, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_FLABEBE) {
            Level(7); Speed(20); SpAttack(15); SpDefense(15); Ability(ABILITY_FLOWER_VEIL); Item(ITEM_ORAN_BERRY);
            Moves(MOVE_CAMOUFLAGE, MOVE_MAGICAL_LEAF, MOVE_FAIRY_WIND, MOVE_CHILLING_WATER);
        }
    } WHEN {
        TURN {
            MOVE(player, MOVE_CELEBRATE);
            if (attack == MOVE_WATER_GUN) { SCORE_GT_VAL(opponent, MOVE_CAMOUFLAGE, AI_SCORE_DEFAULT); }
            else { SCORE_EQ_VAL(opponent, MOVE_CAMOUFLAGE, AI_SCORE_DEFAULT); }
        }
    } THEN {
        EXPECT_EQ(GetMovesArray(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT))[0], MOVE_NONE);
        EXPECT_EQ(player->types[0], GetSpeciesType(species, 0));
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Route 102 Camouflage treats Occa as insurance against unseen Fire coverage")
{
    bool32 knowsCoverage;
    PARAMETRIZE { knowsCoverage = FALSE; }
    PARAMETRIZE { knowsCoverage = TRUE; }
    GIVEN {
        Environment(BATTLE_ENVIRONMENT_GRASS);
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ASSUME_STAB | (knowsCoverage ? AI_FLAG_MOVE_OMNISCIENCE : 0));
        // Water Gun is the strongest hit into Fairy. After Camouflage,
        // Ember overtakes it only once Occa's one-use reduction is gone.
        PLAYER(SPECIES_MUDKIP) {
            Level(7); Speed(10); SpAttack(15); SpDefense(30); MaxHP(60); HP(60);
            Moves(MOVE_WATER_GUN, MOVE_EMBER, MOVE_CELEBRATE);
        }
        OPPONENT(SPECIES_FLABEBE) {
            Level(7); Speed(20); SpAttack(15); SpDefense(15); MaxHP(40); HP(40);
            Ability(ABILITY_FLOWER_VEIL); Item(ITEM_OCCA_BERRY);
            Moves(MOVE_CAMOUFLAGE, MOVE_MAGICAL_LEAF, MOVE_FAIRY_WIND, MOVE_CHILLING_WATER);
        }
    } WHEN {
        TURN {
            MOVE(player, MOVE_CELEBRATE);
            if (knowsCoverage) { SCORE_EQ_VAL(opponent, MOVE_CAMOUFLAGE, AI_SCORE_DEFAULT); }
            else { SCORE_GT_VAL(opponent, MOVE_CAMOUFLAGE, AI_SCORE_DEFAULT); }
        }
    } THEN {
        EXPECT_EQ(opponent->item, ITEM_OCCA_BERRY);
        if (!knowsCoverage)
            EXPECT_EQ(GetMovesArray(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT))[1], MOVE_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Route 102 Surskit uses defensive Soak only when it can survive the opening hit")
{
    u32 speed;
    PARAMETRIZE { speed = 20; }
    PARAMETRIZE { speed = 5; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_ZIGZAGOON) { Level(5); Attack(20); Defense(30); Speed(10); MaxHP(60); HP(60); Moves(MOVE_TACKLE, MOVE_CELEBRATE); }
        OPPONENT(SPECIES_SURSKIT) {
            Level(5); Speed(speed); HP(9); Defense(10); Attack(15); SpAttack(5);
            Moves(MOVE_SOAK, MOVE_BUBBLE, MOVE_QUICK_ATTACK, MOVE_MIST);
        }
    } WHEN {
        TURN {
            MOVE(player, MOVE_CELEBRATE);
            if (speed == 20) { SCORE_GT_VAL(opponent, MOVE_SOAK, AI_SCORE_DEFAULT); }
            else { SCORE_EQ_VAL(opponent, MOVE_SOAK, AI_SCORE_DEFAULT); }
        }
    } THEN {
        EXPECT_EQ(GetMovesArray(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT))[0], MOVE_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Route 102 Surskit waits for evidence of stat drops before valuing Mist")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_ASSUME_STAB);
        PLAYER(SPECIES_ZIGZAGOON) { MaxHP(200); HP(200); Moves(MOVE_GROWL); }
        OPPONENT(SPECIES_SURSKIT) { Attack(1); SpAttack(1); Moves(MOVE_SOAK, MOVE_BUBBLE, MOVE_QUICK_ATTACK, MOVE_MIST); }
    } WHEN {
        TURN { MOVE(player, MOVE_GROWL); SCORE_EQ_VAL(opponent, MOVE_MIST, AI_SCORE_DEFAULT); }
        TURN { MOVE(player, MOVE_GROWL); SCORE_EQ_VAL(opponent, MOVE_MIST, AI_SCORE_DEFAULT + WEAK_EFFECT); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Route 102 Venonat saves poison for bulky foes and attacks through short fights")
{
    u32 hp;
    PARAMETRIZE { hp = 200; }
    PARAMETRIZE { hp = 25; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_ZIGZAGOON) { Speed(10); Defense(100); MaxHP(200); HP(hp); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_VENONAT) {
            Level(50); Speed(20); Attack(60); Ability(ABILITY_TINTED_LENS); Item(ITEM_WIDE_LENS);
            Moves(MOVE_STUN_SPORE, MOVE_POUNCE, MOVE_POISON_POWDER, MOVE_SUPERSONIC);
        }
    } WHEN {
        TURN {
            SCORE_EQ_VAL(opponent, MOVE_SUPERSONIC, AI_SCORE_DEFAULT);
            SCORE_EQ_VAL(opponent, MOVE_STUN_SPORE, AI_SCORE_DEFAULT);
            if (hp == 200) { SCORE_GT_VAL(opponent, MOVE_POISON_POWDER, AI_SCORE_DEFAULT); }
            else { SCORE_GT(opponent, MOVE_POUNCE, MOVE_POISON_POWDER); EXPECT_MOVE(opponent, MOVE_POUNCE); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Route 102 Litleo avoids empowering same-gender targets with Rivalry")
{
    u32 gender;
    PARAMETRIZE { gender = MON_MALE; }
    PARAMETRIZE { gender = MON_FEMALE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_MUDKIP) { Gender(gender); Ability(ABILITY_TORRENT); Attack(5); MaxHP(200); HP(200); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_LITLEO) {
            Level(6); Gender(MON_FEMALE); Ability(ABILITY_RIVALRY); MaxHP(30); HP(30); Defense(50);
            Moves(MOVE_EMBER, MOVE_TACKLE, MOVE_LEER, MOVE_ENTRAINMENT);
        }
    } WHEN {
        TURN {
            if (gender == MON_MALE) { SCORE_GT_VAL(opponent, MOVE_ENTRAINMENT, AI_SCORE_DEFAULT); }
            else { SCORE_LT_VAL(opponent, MOVE_ENTRAINMENT, AI_SCORE_DEFAULT); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Route 102 Taillow avoids duplicating a projected Lansat activation")
{
    u32 hp;
    PARAMETRIZE { hp = 100; }
    PARAMETRIZE { hp = 30; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_ZIGZAGOON) { Level(10); Defense(100); MaxHP(100); HP(100); Moves(MOVE_SEISMIC_TOSS); }
        OPPONENT(SPECIES_TAILLOW) {
            MaxHP(100); HP(hp); Attack(10); Item(ITEM_LANSAT_BERRY);
            Moves(MOVE_PECK, MOVE_QUICK_ATTACK, MOVE_FOCUS_ENERGY, MOVE_GROWL);
        }
    } WHEN {
        TURN {
            if (hp == 100) { SCORE_EQ_VAL(opponent, MOVE_FOCUS_ENERGY, AI_SCORE_DEFAULT + WEAK_EFFECT); }
            else { SCORE_EQ_VAL(opponent, MOVE_FOCUS_ENERGY, AI_SCORE_DEFAULT); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Route 102 accuracy drops earn no bonus against No Guard")
{
    enum Species species;
    enum Move move;
    PARAMETRIZE { species = SPECIES_ZIGZAGOON; move = MOVE_SAND_ATTACK; }
    PARAMETRIZE { species = SPECIES_SHINX; move = MOVE_MUD_SLAP; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_MACHOP) { Ability(ABILITY_NO_GUARD); MaxHP(200); HP(200); Moves(MOVE_TACKLE); }
        OPPONENT(species) { Level(5); Moves(move, MOVE_TACKLE); }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, move, AI_SCORE_DEFAULT + (move == MOVE_MUD_SLAP ? BEST_DAMAGE_MOVE : 0)); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Route 102 Venonat favors paralysis only when Pounce cannot reverse Speed")
{
    u32 speed;
    PARAMETRIZE { speed = 12; }
    PARAMETRIZE { speed = 17; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_ZIGZAGOON) { Speed(speed); Defense(100); MaxHP(200); HP(200); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_VENONAT) {
            Level(6); Speed(10); Ability(ABILITY_TINTED_LENS); Item(ITEM_WIDE_LENS);
            Moves(MOVE_STUN_SPORE, MOVE_POUNCE, MOVE_POISON_POWDER, MOVE_SUPERSONIC);
        }
    } WHEN {
        TURN {
            if (speed == 12) { SCORE_GT(opponent, MOVE_POUNCE, MOVE_STUN_SPORE); }
            else { SCORE_GT_VAL(opponent, MOVE_STUN_SPORE, AI_SCORE_DEFAULT); SCORE_EQ_VAL(opponent, MOVE_POUNCE, AI_SCORE_DEFAULT + BEST_DAMAGE_MOVE); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Route 102 Surskit keeps Bubble damage when stripping STAB buys no survival")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SMART_TRAINER);
        PLAYER(SPECIES_TORCHIC) { Level(5); Speed(10); SpAttack(5); Defense(30); SpDefense(15); MaxHP(60); HP(60); Moves(MOVE_EMBER); }
        OPPONENT(SPECIES_SURSKIT) {
            Level(5); Speed(20); MaxHP(25); HP(25); Attack(5); SpAttack(18); SpDefense(15); Item(ITEM_AGUAV_BERRY);
            Moves(MOVE_SOAK, MOVE_BUBBLE, MOVE_QUICK_ATTACK, MOVE_MIST);
        }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_SOAK, AI_SCORE_DEFAULT); EXPECT_MOVE(opponent, MOVE_BUBBLE); }
    } THEN {
        EXPECT_EQ(player->types[0], TYPE_FIRE);
        EXPECT_EQ(player->types[1], TYPE_FIRE);
        EXPECT_EQ(player->types[2], TYPE_MYSTERY);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Route 102 Flabebe takes a direct finish before Camouflage")
{
    GIVEN {
        Environment(BATTLE_ENVIRONMENT_GRASS);
        AI_FLAGS(AI_FLAG_SMART_TRAINER);
        PLAYER(SPECIES_MUDKIP) { Level(7); Speed(10); SpDefense(10); HP(3); Moves(MOVE_WATER_GUN); }
        OPPONENT(SPECIES_FLABEBE) {
            Level(7); Speed(20); SpAttack(15); Ability(ABILITY_FLOWER_VEIL); Item(ITEM_ORAN_BERRY);
            Moves(MOVE_CAMOUFLAGE, MOVE_MAGICAL_LEAF, MOVE_FAIRY_WIND, MOVE_CHILLING_WATER);
        }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_CAMOUFLAGE, AI_SCORE_DEFAULT); SCORE_GT(opponent, MOVE_MAGICAL_LEAF, MOVE_CAMOUFLAGE); }
    } THEN {
        EXPECT_EQ(opponent->types[0], TYPE_FAIRY);
        EXPECT_EQ(opponent->types[1], TYPE_FAIRY);
        EXPECT_EQ(opponent->types[2], TYPE_MYSTERY);
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Mud-Slap weighs a free accuracy drop against delaying the KO")
{
    u32 hp, ownHP, speed, bonus;
    // Seismic Toss deals 20 on both sides. Mud-Slap deals only a few HP.
    PARAMETRIZE { hp = 20; ownHP = 40; speed = 30; bonus = NO_INCREASE; } // Direct KO
    PARAMETRIZE { hp = 21; ownHP = 60; speed = 30; bonus = WEAK_EFFECT; } // Free drop
    PARAMETRIZE { hp = 40; ownHP = 60; speed = 30; bonus = NO_INCREASE; } // Easy 2HKO
    PARAMETRIZE { hp = 40; ownHP = 40; speed = 10; bonus = WEAK_EFFECT; } // Losing on Speed
    PARAMETRIZE { hp = 80; ownHP = 100; speed = 30; bonus = WEAK_EFFECT; } // Long fight
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_ZIGZAGOON) { Level(20); Speed(20); SpDefense(100); MaxHP(100); HP(hp); Moves(MOVE_SEISMIC_TOSS); }
        PLAYER(SPECIES_MUDKIP) { Speed(15); }
        OPPONENT(SPECIES_SHINX) {
            Level(20); Speed(speed); SpAttack(10); MaxHP(100); HP(ownHP); Ability(ABILITY_INTIMIDATE);
            Moves(MOVE_SEISMIC_TOSS, MOVE_MUD_SLAP);
        }
    } WHEN {
        TURN {
            SCORE_EQ_VAL(opponent, MOVE_MUD_SLAP, AI_SCORE_DEFAULT + bonus);
            if (hp == 20) { SEND_OUT(player, 1); }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: A supported lead favors the first Mud-Slap when it preserves the two-hit finish")
{
    bool32 reserve;
    PARAMETRIZE { reserve = FALSE; }
    PARAMETRIZE { reserve = TRUE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_ZIGZAGOON) { SpDefense(100); MaxHP(60); HP(21); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_MUDKIP);
        OPPONENT(SPECIES_SHINX) {
            Level(20); SpAttack(10); Ability(ABILITY_INTIMIDATE);
            Moves(MOVE_SEISMIC_TOSS, MOVE_MUD_SLAP);
        }
        if (reserve) { OPPONENT(SPECIES_LITLEO); }
    } WHEN {
        TURN {
            if (reserve) {
                SCORE_GT(opponent, MOVE_MUD_SLAP, MOVE_SEISMIC_TOSS);
                EXPECT_MOVE(opponent, MOVE_MUD_SLAP);
            } else {
                SCORE_EQ_VAL(opponent, MOVE_MUD_SLAP, AI_SCORE_DEFAULT + BEST_DAMAGE_MOVE);
            }
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Mud-Slap gets more leeway in longer races and with a reserve behind the lead")
{
    u32 hp, chance;
    bool32 reserve;
    PARAMETRIZE { hp = 40; reserve = FALSE; chance = 25; }
    PARAMETRIZE { hp = 40; reserve = TRUE;  chance = 50; }
    PARAMETRIZE { hp = 60; reserve = TRUE;  chance = 75; }
    PARAMETRIZE { hp = 80; reserve = FALSE; chance = 75; }
    PASSES_RANDOMLY(chance, 100, RNG_AI_STAT_CHANGE);
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_VIABILITY | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_ZIGZAGOON) { Level(20); Speed(20); SpDefense(100); MaxHP(100); HP(hp); Moves(MOVE_SEISMIC_TOSS); }
        OPPONENT(SPECIES_SHINX) {
            Level(20); Speed(30); SpAttack(10); MaxHP(100); HP(hp); Ability(ABILITY_INTIMIDATE);
            MovesWithPP({MOVE_SEISMIC_TOSS, 1}, {MOVE_MUD_SLAP, 1});
        }
        if (reserve) { OPPONENT(SPECIES_LITLEO) { Speed(15); } }
    } WHEN {
        TURN { SCORE_EQ_VAL(opponent, MOVE_MUD_SLAP, AI_SCORE_DEFAULT + WEAK_EFFECT); }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Rivalry Entrainment must survive the reply and reach the KO")
{
    u32 speed, hp, foeHP, bonus;
    // Thick Fat keeps Ember from finishing. Giving Spheal Rivalry weakens
    // Tackle enough to survive one reply at 16 HP, but not two.
    PARAMETRIZE { speed = 30; hp = 16; foeHP = 16; bonus = GOOD_EFFECT; }
    PARAMETRIZE { speed = 20; hp = 16; foeHP = 16; bonus = NO_INCREASE; }
    PARAMETRIZE { speed = 10; hp = 16; foeHP = 16; bonus = NO_INCREASE; }
    PARAMETRIZE { speed = 30; hp = 12; foeHP = 16; bonus = NO_INCREASE; }
    PARAMETRIZE { speed = 30; hp = 16; foeHP = 30; bonus = NO_INCREASE; }
    PARAMETRIZE { speed = 30; hp = 16; foeHP =  8; bonus = NO_INCREASE; }
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_SPHEAL) {
            Level(50); Gender(MON_MALE); Ability(ABILITY_THICK_FAT); Speed(20);
            Attack(100); SpDefense(100); MaxHP(100); HP(foeHP); Moves(MOVE_TACKLE, MOVE_CELEBRATE);
        }
        OPPONENT(SPECIES_LITLEO) {
            Level(50); Gender(MON_FEMALE); Ability(ABILITY_RIVALRY); Speed(speed);
            SpAttack(100); Defense(100); MaxHP(100); HP(hp); Moves(MOVE_EMBER, MOVE_ENTRAINMENT);
        }
    } WHEN {
        TURN {
            SCORE_EQ_VAL(opponent, MOVE_ENTRAINMENT, AI_SCORE_DEFAULT + bonus);
            if (bonus == GOOD_EFFECT) {
                MOVE(player, MOVE_TACKLE);
                EXPECT_MOVE(opponent, MOVE_ENTRAINMENT);
            } else {
                MOVE(player, MOVE_CELEBRATE);
                EXPECT_MOVE(opponent, MOVE_EMBER);
            }
        }
    } THEN {
        if (bonus == GOOD_EFFECT) {
            EXPECT_EQ(player->ability, ABILITY_RIVALRY);
            EXPECT_GT(opponent->hp, 0);
        } else if (foeHP > 8) {
            EXPECT_EQ(player->ability, ABILITY_THICK_FAT);
            EXPECT_EQ(gAiLogicData->abilities[B_POSITION_PLAYER_LEFT], ABILITY_THICK_FAT);
            EXPECT_EQ(gAiLogicData->speedStats[B_POSITION_PLAYER_LEFT], 20);
        }
    }
}

AI_SINGLE_BATTLE_TEST("Elastic-tests: Removing Thick Fat can save a turn even without an immediate KO threat")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER | AI_FLAG_OMNISCIENT);
        PLAYER(SPECIES_SPHEAL) {
            Level(50); Gender(MON_MALE); Ability(ABILITY_THICK_FAT); Speed(20);
            SpDefense(100); MaxHP(100); HP(38); Moves(MOVE_CELEBRATE);
        }
        OPPONENT(SPECIES_LITLEO) {
            Level(50); Gender(MON_FEMALE); Ability(ABILITY_RIVALRY); Speed(30);
            SpAttack(100); Moves(MOVE_EMBER, MOVE_ENTRAINMENT);
        }
    } WHEN {
        TURN {
            SCORE_EQ_VAL(opponent, MOVE_ENTRAINMENT, AI_SCORE_DEFAULT + DECENT_EFFECT);
            EXPECT_MOVE(opponent, MOVE_ENTRAINMENT);
        }
    }
}
