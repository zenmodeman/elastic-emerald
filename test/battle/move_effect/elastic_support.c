#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Elastic-tests: Cheer survives Court Change and switching, excludes its setter and ends on fainting", s16 setterDamage, s16 allyDamage, s16 afterFaint)
{
    bool32 cheer;
    PARAMETRIZE { cheer = FALSE; }
    PARAMETRIZE { cheer = TRUE; }

    GIVEN {
        PLAYER(SPECIES_PLUSLE) { Speed(100); }
        PLAYER(SPECIES_MINUN) { Speed(90); }
        OPPONENT(SPECIES_ZIGZAGOON) { MaxHP(1000); HP(1000); Speed(10); }
    } WHEN {
        TURN { MOVE(player, cheer ? MOVE_CHEER : MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_COURT_CHANGE); }
        TURN { SWITCH(player, 1); }
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { SWITCH(player, 0); }
        TURN { MOVE(player, MOVE_MEMENTO); SEND_OUT(player, 1); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].setterDamage);
        HP_BAR(opponent, captureDamage: &results[i].allyDamage);
        HP_BAR(opponent, captureDamage: &results[i].afterFaint);
    } FINALLY {
        EXPECT_EQ(results[0].setterDamage, results[1].setterDamage);
        EXPECT_MUL_EQ(results[0].allyDamage, Q_4_12(1.125), results[1].allyDamage);
        EXPECT_EQ(results[0].afterFaint, results[1].afterFaint);
    }
}

DOUBLE_BATTLE_TEST("Elastic-tests: Cheer cannot be replaced by a second setter")
{
    GIVEN {
        PLAYER(SPECIES_PLUSLE) { Speed(100); }
        PLAYER(SPECIES_MINUN) { Speed(50); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(20); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(10); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CHEER); MOVE(playerRight, MOVE_CHEER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CHEER, playerLeft);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_CHEER, playerRight);
        MESSAGE("But it failed!");
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Psycho Burst lowers both special stats on hit and Contrary reverses the drops")
{
    bool32 contrary, protect;
    PARAMETRIZE { contrary = FALSE; protect = FALSE; }
    PARAMETRIZE { contrary = TRUE; protect = FALSE; }
    PARAMETRIZE { contrary = FALSE; protect = TRUE; }

    GIVEN {
        PLAYER(SPECIES_MALAMAR) { Ability(contrary ? ABILITY_CONTRARY : ABILITY_SUCTION_CUPS); }
        OPPONENT(SPECIES_ZIGZAGOON) { MaxHP(1000); HP(1000); }
    } WHEN {
        TURN { MOVE(player, MOVE_PSYCHO_BURST); MOVE(opponent, protect ? MOVE_PROTECT : MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + (protect ? 0 : contrary ? 1 : -1));
        EXPECT_EQ(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE + (protect ? 0 : contrary ? 1 : -1));
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->statStages[STAT_SPATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponent->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Sleep Pact uses Rest at full HP and through Protect")
{
    bool32 protect;
    PARAMETRIZE { protect = FALSE; }
    PARAMETRIZE { protect = TRUE; }

    GIVEN {
        PLAYER(SPECIES_WIGGLYTUFF) { MaxHP(200); HP(protect ? 50 : 200); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SLEEP_PACT); MOVE(opponent, protect ? MOVE_PROTECT : MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ((u32)opponent->volatiles.yawn, protect ? 0 : 1);
        EXPECT(player->status1 & STATUS1_SLEEP);
        EXPECT_EQ(player->hp, 200);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Sleep Pact still rests when the foe cannot sleep")
{
    GIVEN {
        PLAYER(SPECIES_WIGGLYTUFF);
        OPPONENT(SPECIES_HOOTHOOT) { Ability(ABILITY_INSOMNIA); }
    } WHEN {
        TURN { MOVE(player, MOVE_SLEEP_PACT); }
    } THEN {
        EXPECT_EQ((u32)opponent->volatiles.yawn, 0);
        EXPECT(player->status1 & STATUS1_SLEEP);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Psych Guard applies all three averages together independently of the half-HP Substitute")
{
    bool32 protect;
    u32 hp;
    PARAMETRIZE { protect = FALSE; hp = 200; }
    PARAMETRIZE { protect = TRUE; hp = 200; }
    PARAMETRIZE { protect = FALSE; hp = 100; }
    PARAMETRIZE { protect = TRUE; hp = 100; }

    GIVEN {
        PLAYER(SPECIES_DARMANITAN) { Ability(ABILITY_SHEER_FORCE); MaxHP(200); HP(hp); Attack(161); SpAttack(60); }
        OPPONENT(SPECIES_WOBBUFFET) { Attack(100); SpAttack(91); }
    } WHEN {
        TURN { MOVE(player, MOVE_PSYCH_GUARD); MOVE(opponent, protect ? MOVE_PROTECT : MOVE_CELEBRATE); }
    } THEN {
        EXPECT_EQ(player->attack, protect ? 161 : 110);
        EXPECT_EQ(opponent->attack, protect ? 100 : 80);
        EXPECT_EQ(player->spAttack, 60);
        EXPECT_EQ(opponent->spAttack, protect ? 91 : 75);
        EXPECT_EQ(player->hp, 100);
        EXPECT_EQ((u32)player->volatiles.substituteHP, hp == 200 ? 100 : 0);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: Zen Mode resets only Darmanitan's Psych Guard average")
{
    GIVEN {
        PLAYER(SPECIES_DARMANITAN_STANDARD) { Ability(ABILITY_ZEN_MODE); MaxHP(200); HP(200); Attack(160); SpAttack(60); }
        OPPONENT(SPECIES_ZIGZAGOON) { Attack(100); SpAttack(40); }
    } WHEN {
        TURN { MOVE(player, MOVE_PSYCH_GUARD); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_DARMANITAN_ZEN);
        EXPECT_NE(player->attack, 110);
        EXPECT_EQ(opponent->attack, 80);
        EXPECT_EQ(opponent->spAttack, 50);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: A target's Substitute blocks all three averages but allows Psych Guard's decoy")
{
    GIVEN {
        PLAYER(SPECIES_DARMANITAN_STANDARD) { Ability(ABILITY_SHEER_FORCE); MaxHP(201); HP(201); Attack(160); SpAttack(60); }
        OPPONENT(SPECIES_ZIGZAGOON) { Attack(100); SpAttack(40); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SUBSTITUTE); }
        TURN { MOVE(player, MOVE_PSYCH_GUARD); }
    } THEN {
        EXPECT_EQ(player->attack, 160);
        EXPECT_EQ(opponent->attack, 100);
        EXPECT_EQ(opponent->spAttack, 40);
        EXPECT_EQ(player->hp, 101);
        EXPECT_EQ((u32)player->volatiles.substituteHP, 100);
    }
}
