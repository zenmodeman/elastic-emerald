#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "malloc.h"
#include "random.h"
#include "string_util.h"
#include "trainer_pools.h"
#include "trainer_util.h"
#include "constants/item.h"
#include "constants/abilities.h"
#include "constants/trainers.h"
#include "constants/battle.h"
#include "constants/battle_ai.h"

void Test_CreateNPCTrainerParty(struct Pokemon *party, u16 trainerNum);

TEST("Elastic-tests: Conditional boss move swaps preserve the rest of the trainer moveset")
{
    u16 trainerId = TRAINER_TIANA;
    enum Type type = TYPE_NONE;
    enum Species reserve = SPECIES_EEVEE;
    bool8 egg = FALSE;
    bool32 fainted = FALSE;
    PARAMETRIZE { trainerId = TRAINER_DARREN; reserve = SPECIES_DUSKULL; }
    PARAMETRIZE { trainerId = TRAINER_DARREN; reserve = SPECIES_DRAGAPULT; type = TYPE_DRAGON; }
    PARAMETRIZE { trainerId = TRAINER_DARREN; reserve = SPECIES_DUSKULL; type = TYPE_GHOST; }
    PARAMETRIZE { trainerId = TRAINER_DARREN; reserve = SPECIES_DUSKULL; egg = TRUE; }
    PARAMETRIZE { trainerId = TRAINER_DARREN; reserve = SPECIES_DUSKULL; fainted = TRUE; }
    PARAMETRIZE { trainerId = TRAINER_TIANA; reserve = SPECIES_DUSKULL; }
    for (u32 monotype = TYPE_NONE; monotype < NUMBER_OF_MON_TYPES; monotype++)
    {
        if (monotype == TYPE_MYSTERY)
            continue;
        PARAMETRIZE { trainerId = TRAINER_TIANA; type = monotype; }
        PARAMETRIZE { trainerId = TRAINER_DARREN; type = monotype; }
    }

    ZeroPlayerPartyMons();
    struct Pokemon *player = gParties[B_TRAINER_PLAYER];
    CreateMon(&player[0], SPECIES_EEVEE, 10, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&player[1], reserve, 10, 0, OTID_STRUCT_PLAYER_ID);
    if (egg)
        SetMonData(&player[1], MON_DATA_IS_EGG, &egg);
    if (fainted)
        SetMonData(&player[1], MON_DATA_HP, &(u16){0});

    struct Pokemon *baseParty = Alloc(sizeof(*baseParty) * PARTY_SIZE);
    struct Pokemon *opponentParty = Alloc(sizeof(*opponentParty) * PARTY_SIZE);
    u32 monotypeSetting = type > TYPE_MYSTERY ? type - 1 : type;
    VarSet(VAR_MONOTYPE, monotypeSetting);
    CreateNPCTrainerPartyFromTrainer(baseParty, GetTrainerStructFromId(trainerId));
    Test_CreateNPCTrainerParty(opponentParty, trainerId);

    bool32 replaceRage = trainerId == TRAINER_TIANA && type == TYPE_GHOST;
    bool32 hasGhost = !egg && (reserve == SPECIES_DUSKULL || reserve == SPECIES_DRAGAPULT);
    bool32 replaceSkullBash = trainerId == TRAINER_DARREN && (type == TYPE_STEEL || hasGhost);
    bool32 hasAbsorb = FALSE;
    bool32 maxedRage = FALSE;
    bool32 maxedSynthesis = FALSE;
    u32 replacementCount = 0;
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *baseMon = &baseParty[i];
        struct Pokemon *opponentMon = &opponentParty[i];
        enum Species species = GetMonData(baseMon, MON_DATA_SPECIES);
        EXPECT_EQ(GetMonData(opponentMon, MON_DATA_SPECIES), species);
        if (species == SPECIES_NONE)
            continue;

        u8 ppBonuses = GetMonData(baseMon, MON_DATA_PP_BONUSES);
        EXPECT_EQ(GetMonData(opponentMon, MON_DATA_PP_BONUSES), ppBonuses);
        for (enum MoveSlot slot = 0; slot < MAX_MON_MOVES; slot++)
        {
            enum Move original = GetMonData(baseMon, MON_DATA_MOVE1 + slot);
            if (species == SPECIES_TANGELA && original == MOVE_ABSORB)
                hasAbsorb = TRUE;
            if (trainerId == TRAINER_TIANA && species == SPECIES_TANGELA
             && (original == MOVE_RAGE || original == MOVE_SYNTHESIS))
            {
                EXPECT_EQ((ppBonuses >> (2 * slot)) & 3, 3);
                EXPECT_EQ(GetMonData(baseMon, MON_DATA_PP1 + slot), CalculatePPWithBonus(original, ppBonuses, slot));
                maxedRage |= original == MOVE_RAGE;
                maxedSynthesis |= original == MOVE_SYNTHESIS;
            }
            enum Move expected = original;
            if (species == SPECIES_TANGELA && original == MOVE_RAGE && replaceRage)
                expected = MOVE_LEECH_SEED;
            else if (species == SPECIES_SEEL && original == MOVE_SKULL_BASH && replaceSkullBash)
                expected = MOVE_CHILLING_WATER;

            u8 expectedPP = GetMonData(baseMon, MON_DATA_PP1 + slot);
            if (expected != original)
            {
                replacementCount++;
                expectedPP = CalculatePPWithBonus(expected, ppBonuses, slot);
            }
            EXPECT_EQ(GetMonData(opponentMon, MON_DATA_MOVE1 + slot), expected);
            EXPECT_EQ(GetMonData(opponentMon, MON_DATA_PP1 + slot), expectedPP);
        }
    }
    EXPECT_EQ(hasAbsorb, trainerId == TRAINER_TIANA);
    EXPECT_EQ(maxedRage, trainerId == TRAINER_TIANA);
    EXPECT_EQ(maxedSynthesis, trainerId == TRAINER_TIANA);
    EXPECT_EQ(replacementCount, replaceRage + replaceSkullBash);

    Free(opponentParty);
    Free(baseParty);
}

TEST("Elastic-tests: Trainer nature adjustment preserves the gender byte at personality limits")
{
    u32 initialPersonality;
    PARAMETRIZE { initialPersonality = 0x00001088; }
    PARAMETRIZE { initialPersonality = 0xFFFFFF88; }

    for (u32 nature = 0; nature < NUM_NATURES; nature++)
    {
        u32 personality = initialPersonality;
        ModifyPersonalityForNature(&personality, nature);
        EXPECT_EQ(GetNatureFromPersonality(personality), nature);
        EXPECT_EQ(personality & 0xFF, initialPersonality & 0xFF);
    }
}

TEST("Elastic-tests: CreateNPCTrainerPartyForTrainer generates customized Pokémon")
{
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 3;
    u8 nickBuffer[20];
    FlagSet(FLAG_EV_MODE);
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(IsMonShiny(&testParty[0]));
    EXPECT(!IsMonShiny(&testParty[1]));

    EXPECT(GetMonData(&testParty[0], MON_DATA_POKEBALL, 0) == BALL_MASTER);
    EXPECT(GetMonData(&testParty[1], MON_DATA_POKEBALL, 0) == BALL_POKE);

    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES, 0) == SPECIES_WOBBUFFET);
    EXPECT(GetMonData(&testParty[1], MON_DATA_SPECIES, 0) == SPECIES_WOBBUFFET);

    EXPECT(GetMonAbility(&testParty[0]) == ABILITY_TELEPATHY);
    EXPECT(GetMonAbility(&testParty[1]) == ABILITY_SHADOW_TAG);
    EXPECT(GetMonAbility(&testParty[2]) == ABILITY_SHADOW_TAG);

    EXPECT(GetMonData(&testParty[0], MON_DATA_FRIENDSHIP, 0) == 42);
    EXPECT(GetMonData(&testParty[1], MON_DATA_FRIENDSHIP, 0) == 0);

    EXPECT(GetMonData(&testParty[0], MON_DATA_HELD_ITEM, 0) == ITEM_ASSAULT_VEST);
    EXPECT(GetMonData(&testParty[1], MON_DATA_HELD_ITEM, 0) == ITEM_NONE);

    EXPECT(GetMonData(&testParty[0], MON_DATA_HP_IV, 0) == 25);
    EXPECT(GetMonData(&testParty[0], MON_DATA_ATK_IV, 0) == 26);
    EXPECT(GetMonData(&testParty[0], MON_DATA_DEF_IV, 0) == 27);
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPEED_IV, 0) == 28);
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPATK_IV, 0) == 29);
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPDEF_IV, 0) == 30);

    EXPECT(GetMonData(&testParty[1], MON_DATA_HP_IV, 0) == 0);
    EXPECT(GetMonData(&testParty[1], MON_DATA_ATK_IV, 0) == 0);
    EXPECT(GetMonData(&testParty[1], MON_DATA_DEF_IV, 0) == 0);
    EXPECT(GetMonData(&testParty[1], MON_DATA_SPEED_IV, 0) == 0);
    EXPECT(GetMonData(&testParty[1], MON_DATA_SPATK_IV, 0) == 0);
    EXPECT(GetMonData(&testParty[1], MON_DATA_SPDEF_IV, 0) == 0);

    EXPECT(GetMonData(&testParty[0], MON_DATA_HP_EV, 0) == 252);
    EXPECT(GetMonData(&testParty[0], MON_DATA_ATK_EV, 0) == 0);
    EXPECT(GetMonData(&testParty[0], MON_DATA_DEF_EV, 0) == 0);
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPEED_EV, 0) == 252);
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPATK_EV, 0) == 4);
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPDEF_EV, 0) == 0);

    EXPECT(GetMonData(&testParty[1], MON_DATA_HP_EV, 0) == 0);
    EXPECT(GetMonData(&testParty[1], MON_DATA_ATK_EV, 0) == 0);
    EXPECT(GetMonData(&testParty[1], MON_DATA_DEF_EV, 0) == 0);
    EXPECT(GetMonData(&testParty[1], MON_DATA_SPEED_EV, 0) == 0);
    EXPECT(GetMonData(&testParty[1], MON_DATA_SPATK_EV, 0) == 0);
    EXPECT(GetMonData(&testParty[1], MON_DATA_SPDEF_EV, 0) == 0);

    EXPECT(GetMonData(&testParty[0], MON_DATA_LEVEL, 0) == 67);
    EXPECT(GetMonData(&testParty[1], MON_DATA_LEVEL, 0) == 5);

    EXPECT(GetMonData(&testParty[0], MON_DATA_MOVE1, 0) == MOVE_AIR_SLASH);
    EXPECT(GetMonData(&testParty[0], MON_DATA_MOVE2, 0) == MOVE_BARRIER);
    EXPECT(GetMonData(&testParty[0], MON_DATA_MOVE3, 0) == MOVE_SOLAR_BEAM);
    EXPECT(GetMonData(&testParty[0], MON_DATA_MOVE4, 0) == MOVE_EXPLOSION);

    GetMonData(&testParty[0], MON_DATA_NICKNAME, nickBuffer);
    EXPECT(StringCompare(nickBuffer, COMPOUND_STRING("Bubbles")) == 0);

    GetMonData(&testParty[1], MON_DATA_NICKNAME, nickBuffer);
    EXPECT(StringCompare(nickBuffer, COMPOUND_STRING("Wobbuffet")) == 0);

    EXPECT(GetMonGender(&testParty[0]) == MON_FEMALE);
    EXPECT(GetNature(&testParty[0]) == NATURE_HASTY);
    EXPECT(GetNature(&testParty[1]) == NATURE_HARDY);

    EXPECT_EQ(GetMonData(&testParty[0], MON_DATA_DYNAMAX_LEVEL), 5);
    EXPECT_EQ(GetMonData(&testParty[1], MON_DATA_DYNAMAX_LEVEL), 10);
    EXPECT_EQ(GetMonData(&testParty[2], MON_DATA_DYNAMAX_LEVEL), BLOCK_AI_DYNAMAX);

    EXPECT_EQ(GetMonData(&testParty[0], MON_DATA_TERA_TYPE), TYPE_MYSTERY);
    EXPECT_EQ(GetMonData(&testParty[2], MON_DATA_TERA_TYPE), TYPE_WATER);

    Free(testParty);
}

TEST("Elastic-tests: Smart Tera cannot enable trainer Pokemon without an explicit Tera type")
{
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 15;
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT_EQ(GetMonData(&testParty[0], MON_DATA_TERA_TYPE), TYPE_MYSTERY);
    Free(testParty);
}

TEST("Elastic-tests: Merge guard: Trainer EV spreads apply only in EV Mode")
{
    bool32 evMode;
    PARAMETRIZE { evMode = FALSE; }
    PARAMETRIZE { evMode = TRUE; }
    struct Pokemon *testParty = Alloc(PARTY_SIZE * sizeof(*testParty));
    u32 currTrainer = 3;

    gBattleTypeFlags = 0;
    if (evMode)
        FlagSet(FLAG_EV_MODE);
    else
        FlagClear(FLAG_EV_MODE);
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));

    EXPECT_EQ(GetMonEVCount(&testParty[0]), evMode ? 508 : 0);
    EXPECT_EQ(GetMonEVCount(&testParty[1]), 0);

    Free(testParty);
    FlagClear(FLAG_EV_MODE);
}

TEST("Elastic-tests: Trainer generation preserves unspecified gender defaults and explicit genders")
{
    u32 gender, battleType, expectedGenderValue;
    PARAMETRIZE { gender = TRAINER_GENDER_MALE; battleType = TRAINER_BATTLE_TYPE_SINGLES; expectedGenderValue = 0x88; }
    PARAMETRIZE { gender = TRAINER_GENDER_FEMALE; battleType = TRAINER_BATTLE_TYPE_SINGLES; expectedGenderValue = 0x78; }
    PARAMETRIZE { gender = TRAINER_GENDER_MALE; battleType = TRAINER_BATTLE_TYPE_DOUBLES; expectedGenderValue = 0x80; }

    struct Trainer trainer = gTrainers[DIFFICULTY_NORMAL][3];
    struct Pokemon *testParty = Alloc(PARTY_SIZE * sizeof(*testParty));
    trainer.gender = gender;
    trainer.battleType = battleType;
    gBattleTypeFlags = 0;
    CreateNPCTrainerPartyFromTrainer(testParty, &trainer);
    EXPECT_EQ(GetMonGender(&testParty[0]), MON_FEMALE);
    EXPECT_EQ(GetMonData(&testParty[1], MON_DATA_PERSONALITY) & 0xFF, expectedGenderValue);
    Free(testParty);
}

TEST("CreateNPCTrainerPartyForTrainer generates different personalities for different mons")
{
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 3;
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(testParty[0].box.personality != testParty[1].box.personality);
    Free(testParty);
}

TEST("ModifyPersonalityForNature can set any nature without affecting gender value")
{
    u32 personality = 0, nature = 0, j = 0, k = 0, gender = 0;
    for (j = 0; j < 64; j++)
    {
        for (k = 0; k < NUM_NATURES; k++)
        {
            u32 rand = (Random32() & 0xFFFFDF00) + 0x1000;
            PARAMETRIZE { personality = rand; nature = k; gender = rand & 0xFF;}
        }
    }
    ModifyPersonalityForNature(&personality, nature);
    EXPECT_EQ(GetNatureFromPersonality(personality), nature);
    EXPECT_EQ(personality & 0xFF, gender);
}

TEST("Trainer Class Balls apply to the entire party")
{
    ASSUME(B_TRAINER_CLASS_POKE_BALLS >= GEN_8);
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 j;
    u32 currTrainer = 14;
    const struct Trainer *trainer = GetTrainerStructFromId(currTrainer);
    CreateNPCTrainerPartyFromTrainer(testParty, trainer);
    for(j = 0; j < 6; j++)
    {
        EXPECT(GetMonData(&testParty[j], MON_DATA_POKEBALL, 0) == gTrainerClasses[trainer->trainerClass].ball);
    }
    Free(testParty);
}

TEST("Difficulty default to Normal if the trainer doesn't have a member for the current difficulty")
{
    SetCurrentDifficultyLevel(DIFFICULTY_EASY);
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 4;
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_MEWTWO);
    Free(testParty);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Difficulty changes which party is used for enemy trainer if defined for the difficulty (EASY)")
{
    SetCurrentDifficultyLevel(DIFFICULTY_EASY);
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 5;
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_METAPOD);
    EXPECT(GetMonData(&testParty[0], MON_DATA_LEVEL) == 1);
    Free(testParty);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Difficulty changes which party is used for enemy trainer if defined for the difficulty (HARD)")
{
    SetCurrentDifficultyLevel(DIFFICULTY_HARD);
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 5;
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_ARCEUS);
    EXPECT(GetMonData(&testParty[0], MON_DATA_LEVEL) == 99);
    Free(testParty);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Difficulty changes which party is used for enemy trainer if defined for the difficulty (NORMAL)")
{
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 5;
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_MEWTWO);
    EXPECT(GetMonData(&testParty[0], MON_DATA_LEVEL) == 50);
    Free(testParty);
}

TEST("Difficulty default to Normal if the partner doesn't have a member for the current difficulty")
{
    SetCurrentDifficultyLevel(DIFFICULTY_TEST);
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = TRAINER_PARTNER(1);
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_METANG);
    EXPECT(GetMonData(&testParty[0], MON_DATA_LEVEL) == 42);
    Free(testParty);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Difficulty changes which party is used for partner if defined for the difficulty (EASY)")
{
    SetCurrentDifficultyLevel(DIFFICULTY_EASY);
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = TRAINER_PARTNER(1);
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_METAPOD);
    EXPECT(GetMonData(&testParty[0], MON_DATA_LEVEL) == 1);
    Free(testParty);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Difficulty changes which party is used for partner if defined for the difficulty (HARD)")
{
    SetCurrentDifficultyLevel(DIFFICULTY_HARD);
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = TRAINER_PARTNER(1);
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_ARCEUS);
    EXPECT(GetMonData(&testParty[0], MON_DATA_LEVEL) == 99);
    Free(testParty);
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
}

TEST("Difficulty changes which party is used for partner if defined for the difficulty (NORMAL)")
{
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = TRAINER_PARTNER(1);
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_METANG);
    EXPECT(GetMonData(&testParty[0], MON_DATA_LEVEL) == 42);
    Free(testParty);
}

TEST("Trainer Party Pool generates a party from the trainer pool")
{
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 6;
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_EEVEE);
    Free(testParty);
}

TEST("Elastic-tests: Trainer party pools pick a tagged lead and ace")
{
    struct Pokemon *testParty = Alloc(PARTY_SIZE * sizeof(*testParty));
    const struct Trainer *trainer = GetTrainerStructFromId(7);
    const u32 expectedTags[] = {MON_POOL_TAG_LEAD, 0, MON_POOL_TAG_ACE};
    const u32 orderedTags = MON_POOL_TAG_LEAD | MON_POOL_TAG_ACE;

    CreateNPCTrainerPartyFromTrainer(testParty, trainer);
    for (u32 slot = 0; slot < ARRAY_COUNT(expectedTags); slot++)
    {
        enum Species species = GetMonData(&testParty[slot], MON_DATA_SPECIES);
        bool32 foundMatchingEntry = FALSE;
        for (u32 entry = 0; entry < trainer->poolSize; entry++)
        {
            if (trainer->party[entry].species == species
             && (trainer->party[entry].tags & orderedTags) == expectedTags[slot])
                foundMatchingEntry = TRUE;
        }
        EXPECT(foundMatchingEntry);
    }
    Free(testParty);
}

TEST("Trainer Party Pool picks according to custom rules")
{
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 8;
    gBattleTypeFlags = BATTLE_TYPE_DOUBLE;
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_TORKOAL);    //  Lead + Weather Setter
    EXPECT(GetMonData(&testParty[1], MON_DATA_SPECIES) == SPECIES_BULBASAUR);  //  Lead + Weather Abuser
    EXPECT(GetMonData(&testParty[2], MON_DATA_SPECIES) == SPECIES_EEVEE);      //  Anything else
    gBattleTypeFlags = 0;
    Free(testParty);
}

TEST("Trainer Party Pool uses standard party creation if pool is illegal")
{
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 9;
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_WYNAUT);
    EXPECT(GetMonData(&testParty[1], MON_DATA_SPECIES) == SPECIES_WOBBUFFET);
    Free(testParty);
}

TEST("Trainer Party Pool can be pruned before picking")
{
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 10;
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_EEVEE);
    EXPECT(GetMonData(&testParty[1], MON_DATA_SPECIES) == SPECIES_WYNAUT);
    Free(testParty);
}

TEST("Trainer Party Pool can choose which functions to use for picking mons")
{
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    u32 currTrainer = 11;
    CreateNPCTrainerPartyFromTrainer(testParty, GetTrainerStructFromId(currTrainer));
    EXPECT(GetMonData(&testParty[0], MON_DATA_SPECIES) == SPECIES_WYNAUT);
    EXPECT(GetMonData(&testParty[1], MON_DATA_SPECIES) == SPECIES_WOBBUFFET);
    Free(testParty);
}

TEST("trainerproc supports both Double Battle: Yes and Battle Type: Doubles")
{
    u32 currTrainer;
    PARAMETRIZE { currTrainer = 12; }
    PARAMETRIZE { currTrainer = 13; }
    const struct Trainer *trainer = GetTrainerStructFromId(currTrainer);
    EXPECT(trainer->battleType == TRAINER_BATTLE_TYPE_DOUBLES);
}

TEST("CreateNPCTrainerPartyForTrainer generates default moves if no moves are specified")
{
    u32 currTrainer = 1;
    const struct Trainer *trainer = GetTrainerStructFromId(currTrainer);
    ASSUME(trainer->party[0].moves[0] == MOVE_NONE);
    struct Pokemon *testParty = Alloc(6 * sizeof(struct Pokemon));
    CreateNPCTrainerPartyFromTrainer(testParty, trainer);
    EXPECT(GetMonData(&testParty[0], MON_DATA_MOVE1) != MOVE_NONE);
    Free(testParty);
}
