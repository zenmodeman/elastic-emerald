#include "global.h"
#include "test/battle.h"
#include "battle_debug.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "trainer_pokemon_sprites.h"
#include "test/test.h"

TEST("Elastic-tests: battle debug icon palettes survive the Pokemon portrait")
{
    u32 species, color;
    u8 iconSpriteId;
    u16 picSpriteId;

    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = MAX_BATTLERS_COUNT;
    for (species = 1; IndexOfSpritePaletteTag(TAG_NONE) != 0xFF; species++)
        AllocSpritePalette(species);

    Test_InitBattleDebugSprites();
    LoadMonIconPalettes();
    iconSpriteId = CreateMonIcon(SPECIES_DUSTOX, SpriteCallbackDummy, 0, 0, 0, 0);
    EXPECT(iconSpriteId < MAX_SPRITES);
    EXPECT_EQ((u32)gSprites[iconSpriteId].oam.paletteNum,
              IndexOfSpritePaletteTag(gMonIconPaletteTable[GetValidMonIconPalIndex(SPECIES_DUSTOX)].tag));
    picSpriteId = Test_CreateBattleDebugMonPic(SPECIES_EKANS, FALSE, 0);
    EXPECT(picSpriteId < MAX_SPRITES);
    EXPECT(gSprites[iconSpriteId].oam.paletteNum != gSprites[picSpriteId].oam.paletteNum);
    for (color = 0; color < PLTT_SIZE_4BPP / sizeof(u16); color++)
        EXPECT_EQ(gPlttBufferUnfaded[OBJ_PLTT_ID(gSprites[picSpriteId].oam.paletteNum) + color],
                  GetMonSpritePalFromSpeciesAndPersonality(SPECIES_EKANS, FALSE, 0)[color]);

    for (species = SPECIES_NONE; species <= NUM_SPECIES; species++)
    {
        u8 palIndex = GetValidMonIconPalIndex(species);
        u8 slot = IndexOfSpritePaletteTag(gMonIconPaletteTable[palIndex].tag);
        const u16 *expected = GetValidMonIconPalettePtr(species);

        EXPECT(slot != 0xFF);
        for (color = 0; color < PLTT_SIZE_4BPP / sizeof(u16); color++)
            EXPECT_EQ(gPlttBufferUnfaded[OBJ_PLTT_ID(slot) + color], expected[color]);
    }

    FreeAndDestroyMonIconSprite(&gSprites[iconSpriteId]);
    FreeAndDestroyMonPicSprite(picSpriteId);
    FreeAllSpritePalettes();
}

// Exercise the read-only menu's wrapper, including its ability substitution and
// restoration, rather than just the lower-level AI calculator.
SINGLE_BATTLE_TEST("Elastic-tests: battle info separates normal and critical rolls and respects critical blockers")
{
    enum Ability ability;
    bool32 blocked;
    PARAMETRIZE { ability = ABILITY_NONE; blocked = FALSE; }
    PARAMETRIZE { ability = ABILITY_SHELL_ARMOR; blocked = TRUE; }
    PARAMETRIZE { ability = ABILITY_BATTLE_ARMOR; blocked = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        enum BattlerId playerId = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        enum BattlerId opponentId = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        struct SimulatedDamage normal, critical;
        gAiLogicData->abilities[opponentId] = ABILITY_NONE;
        normal = Test_BattleInfoCalcAiDamage(MOVE_TACKLE, opponentId, playerId, ability, FALSE);
        critical = Test_BattleInfoCalcAiDamage(MOVE_TACKLE, opponentId, playerId, ability, TRUE);
        EXPECT_GT(normal.minimum, 0);
        EXPECT(normal.maximum >= normal.minimum);
        if (blocked)
            EXPECT_EQ(critical.maximum, normal.maximum);
        else
            EXPECT_GT(critical.maximum, normal.maximum);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: battle info leaves status and fixed damage unchanged by critical rolls")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_CELEBRATE; }
    PARAMETRIZE { move = MOVE_SEISMIC_TOSS; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Level(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        enum BattlerId playerId = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        enum BattlerId opponentId = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        struct SimulatedDamage normal, critical;
        normal = Test_BattleInfoCalcAiDamage(move, opponentId, playerId, ABILITY_NONE, FALSE);
        critical = Test_BattleInfoCalcAiDamage(move, opponentId, playerId, ABILITY_NONE, TRUE);
        EXPECT_EQ(normal.minimum, move == MOVE_CELEBRATE ? 0 : 50);
        EXPECT_EQ(normal.maximum, normal.minimum);
        EXPECT_EQ(critical.maximum, normal.maximum);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: battle info restores ability knowledge and temporary calculation state")
{
    bool32 critical;
    bool32 wasCalculating;
    PARAMETRIZE { critical = FALSE; wasCalculating = FALSE; }
    PARAMETRIZE { critical = TRUE; wasCalculating = FALSE; }
    PARAMETRIZE { critical = FALSE; wasCalculating = TRUE; }
    PARAMETRIZE { critical = TRUE; wasCalculating = TRUE; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_KECLEON) { Ability(ABILITY_PROTEAN); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        enum BattlerId playerId = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        enum BattlerId opponentId = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        struct BattlePokemon savedAttacker = gBattleMons[opponentId];
        struct BattlePokemon savedDefender = gBattleMons[playerId];
        struct SimulatedDamage immune, neutral;
        gAiLogicData->abilities[opponentId] = ABILITY_PROTEAN;
        gAiLogicData->abilities[playerId] = ABILITY_WATER_ABSORB;
        gAiLogicData->aiCalcInProgress = wasCalculating;
        gBattleStruct->dynamicMoveType = TYPE_FIRE;
        gBattleStruct->dynamicMoveCategory = DAMAGE_CATEGORY_SPECIAL;
        gBattleStruct->magnitudeBasePower = 123;
        gBattleStruct->presentBasePower = 45;
        gMultiHitCounter = 3;

        immune = Test_BattleInfoCalcAiDamage(MOVE_WATER_GUN, opponentId, playerId, ABILITY_WATER_ABSORB, critical);
        neutral = Test_BattleInfoCalcAiDamage(MOVE_WATER_GUN, opponentId, playerId, ABILITY_NONE, critical);
        EXPECT_EQ(immune.maximum, 0);
        EXPECT_GT(neutral.maximum, 0);
        EXPECT_EQ(gAiLogicData->abilities[playerId], ABILITY_WATER_ABSORB);
        EXPECT_EQ(gAiLogicData->abilities[opponentId], ABILITY_PROTEAN);
        EXPECT_EQ(gBattleMons[playerId].ability, savedDefender.ability);
        EXPECT_EQ(gBattleMons[opponentId].ability, savedAttacker.ability);
        EXPECT_EQ(gBattleMons[opponentId].types[0], savedAttacker.types[0]);
        EXPECT_EQ(gBattleMons[opponentId].types[1], savedAttacker.types[1]);
        EXPECT_EQ(gBattleMons[opponentId].types[2], savedAttacker.types[2]);
        EXPECT_EQ((u32)gAiLogicData->aiCalcInProgress, wasCalculating);
        EXPECT_EQ(gBattleStruct->dynamicMoveType, TYPE_FIRE);
        EXPECT_EQ((u32)gBattleStruct->dynamicMoveCategory, DAMAGE_CATEGORY_SPECIAL);
        EXPECT_EQ(gBattleStruct->magnitudeBasePower, 123);
        EXPECT_EQ(gBattleStruct->presentBasePower, 45);
        EXPECT_EQ(gMultiHitCounter, 3);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: battle info critical rolls ignore defensive boosts instead of scaling normal damage")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        enum BattlerId playerId = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        enum BattlerId opponentId = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        struct SimulatedDamage normal, critical, boostedNormal, boostedCritical;
        gAiLogicData->abilities[opponentId] = ABILITY_NONE;
        gBattleMons[playerId].statStages[STAT_DEF] = DEFAULT_STAT_STAGE;
        normal = Test_BattleInfoCalcAiDamage(MOVE_TACKLE, opponentId, playerId, ABILITY_NONE, FALSE);
        critical = Test_BattleInfoCalcAiDamage(MOVE_TACKLE, opponentId, playerId, ABILITY_NONE, TRUE);
        gBattleMons[playerId].statStages[STAT_DEF] = MAX_STAT_STAGE;
        boostedNormal = Test_BattleInfoCalcAiDamage(MOVE_TACKLE, opponentId, playerId, ABILITY_NONE, FALSE);
        boostedCritical = Test_BattleInfoCalcAiDamage(MOVE_TACKLE, opponentId, playerId, ABILITY_NONE, TRUE);
        EXPECT_GT(normal.maximum, boostedNormal.maximum);
        EXPECT_EQ(critical.maximum, boostedCritical.maximum);
        EXPECT_EQ(gBattleMons[playerId].statStages[STAT_DEF], MAX_STAT_STAGE);
    }
}

TEST("Elastic-tests: battle info damage window preserves options and damage tilemaps")
{
    EXPECT(Test_BattleInfoDamageWindowFitsVram());
}

SINGLE_BATTLE_TEST("Elastic-tests: player damage uses actual critical blockers and restores AI ability knowledge")
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_NONE; }
    PARAMETRIZE { ability = ABILITY_BATTLE_ARMOR; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        enum BattlerId playerId = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        enum BattlerId opponentId = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        struct SimulatedDamage normal, critical, status;
        gBattleMons[playerId].ability = ABILITY_NONE;
        gBattleMons[opponentId].ability = ability;
        // Deliberately stale knowledge must not control the player's display.
        gAiLogicData->abilities[playerId] = ABILITY_SNIPER;
        gAiLogicData->abilities[opponentId] = ability == ABILITY_NONE ? ABILITY_BATTLE_ARMOR : ABILITY_NONE;
        normal = Test_BattleInfoCalcPlayerDamage(MOVE_TACKLE, playerId, opponentId, FALSE);
        critical = Test_BattleInfoCalcPlayerDamage(MOVE_TACKLE, playerId, opponentId, TRUE);
        status = Test_BattleInfoCalcPlayerDamage(MOVE_CELEBRATE, playerId, opponentId, TRUE);
        EXPECT_GT(normal.minimum, 0);
        if (ability == ABILITY_BATTLE_ARMOR)
            EXPECT_EQ(critical.maximum, normal.maximum);
        else
            EXPECT_GT(critical.maximum, normal.maximum);
        EXPECT_EQ(status.minimum, 0);
        EXPECT_EQ(status.maximum, 0);
        EXPECT_EQ(gBattleMons[playerId].ability, ABILITY_NONE);
        EXPECT_EQ(gBattleMons[opponentId].ability, ability);
        EXPECT_EQ(gAiLogicData->abilities[playerId], ABILITY_SNIPER);
        EXPECT_EQ(gAiLogicData->abilities[opponentId], ability == ABILITY_NONE ? ABILITY_BATTLE_ARMOR : ABILITY_NONE);
    }
}

SINGLE_BATTLE_TEST("Elastic-tests: AI damage groups neutral abilities and keeps distinct critical blockers")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        enum BattlerId defender = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        enum BattlerId attacker = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        enum Ability abilities[NUM_ABILITY_SLOTS] = {ABILITY_RUN_AWAY, ABILITY_STATIC, ABILITY_PICKUP};
        enum Ability headings[NUM_ABILITY_SLOTS] = {0};

        gBattleMons[attacker].moves[3] = MOVE_TACKLE;
        EXPECT_EQ(Test_BattleInfoAiColumns(attacker, defender, abilities, headings), 1);
        EXPECT_EQ(headings[0], ABILITY_NONE);

        abilities[1] = ABILITY_SHELL_ARMOR;
        EXPECT_EQ(Test_BattleInfoAiColumns(attacker, defender, abilities, headings), 2);
        EXPECT_EQ(headings[0], ABILITY_SHELL_ARMOR);
        EXPECT_EQ(headings[1], ABILITY_NONE);

        abilities[2] = ABILITY_BATTLE_ARMOR;
        EXPECT_EQ(Test_BattleInfoAiColumns(attacker, defender, abilities, headings), 3);
        EXPECT_EQ(headings[0], ABILITY_RUN_AWAY);
        EXPECT_EQ(headings[1], ABILITY_SHELL_ARMOR);
        EXPECT_EQ(headings[2], ABILITY_BATTLE_ARMOR);
    }
}
