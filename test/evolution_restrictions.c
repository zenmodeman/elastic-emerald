#include "global.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "rtc.h"
#include "test/test.h"

static void SetMonotype(enum Type type)
{
    if (type == TYPE_NONE)
        VarSet(VAR_MONOTYPE, 0);
    else if (type > TYPE_MYSTERY)
        VarSet(VAR_MONOTYPE, type - 1);
    else
        VarSet(VAR_MONOTYPE, type);
}

static void CreateHappyMon(struct Pokemon *mon, enum Species species, u32 level)
{
    u32 friendship = MAX_FRIENDSHIP;

    CreateMon(mon, species, level, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
}

static enum Species GetNormalEvolution(struct Pokemon *mon)
{
    return GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO);
}

TEST("Elastic-tests: Evolution restrictions: normal mode ignores item evolution level guards")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_NIDORINO, 20, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(!DoesNotMeetRestrictedEvoItemConditions(&mon, ITEM_MOON_STONE));
}

TEST("Elastic-tests: Evolution restrictions: Wurmple monotype branches still require level seven")
{
    struct Pokemon mon;

    SetMonotype(TYPE_FLYING);
    CreateMon(&mon, SPECIES_WURMPLE, 6, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_NONE);

    SetMonotype(TYPE_POISON);
    CreateMon(&mon, SPECIES_WURMPLE, 6, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_NONE);
}

TEST("Elastic-tests: Evolution restrictions: Flying and Poison monotypes choose Wurmple branches")
{
    struct Pokemon mon;

    SetMonotype(TYPE_FLYING);
    CreateMon(&mon, SPECIES_WURMPLE, 7, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_SILCOON);

    SetMonotype(TYPE_POISON);
    CreateMon(&mon, SPECIES_WURMPLE, 7, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_CASCOON);
}

extern void Test_CreateShedinja(struct Pokemon *mon);

TEST("Elastic-tests: Mono Ghost Nincada evolves only into Shedinja at the mode's minimum level")
{
    struct Pokemon mon;
    bool32 restricted;
    u32 minimum;

    PARAMETRIZE { restricted = FALSE; minimum = 20; }
    PARAMETRIZE { restricted = TRUE;  minimum = 40; }

    SetMonotype(TYPE_GHOST);
    if (restricted)
        FlagSet(FLAG_RESTRICTED_MODE);

    for (u32 level = 19; level <= minimum + 1; level++)
    {
        CreateMon(&mon, SPECIES_NINCADA, level, 0, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetNormalEvolution(&mon), level < minimum ? SPECIES_NONE : SPECIES_SHEDINJA);
        EXPECT_EQ(IsMonPastEvolutionLevel(&mon), level >= minimum);
    }

    u32 routes = 0;
    for (const struct Evolution *evo = GetSpeciesEvolutions(SPECIES_NINCADA); evo->method != EVOLUTIONS_END; evo++)
    {
        if (!IsEvolutionRouteAvailable(SPECIES_NINCADA, evo))
            continue;
        routes++;
        EXPECT_EQ(evo->targetSpecies, SPECIES_SHEDINJA);
        EXPECT_EQ(evo->method, EVO_LEVEL);
        EXPECT_EQ(GetEvolutionLevelForMode(evo), minimum);
    }
    EXPECT_EQ(routes, 1);
}

TEST("Elastic-tests: Nincada MaxTierPoints includes direct and split Shedinja only in eligible modes")
{
    struct Pokemon mon;
    enum Type type;
    bool32 restricted;
    u8 expected;

    PARAMETRIZE { type = TYPE_NONE;   restricted = FALSE; expected = 6; }
    PARAMETRIZE { type = TYPE_NONE;   restricted = TRUE;  expected = 3; }
    PARAMETRIZE { type = TYPE_GHOST;  restricted = FALSE; expected = 6; }
    PARAMETRIZE { type = TYPE_GHOST;  restricted = TRUE;  expected = 6; }
    PARAMETRIZE { type = TYPE_BUG;    restricted = FALSE; expected = 6; }
    PARAMETRIZE { type = TYPE_BUG;    restricted = TRUE;  expected = 3; }
    PARAMETRIZE { type = TYPE_FLYING; restricted = FALSE; expected = 3; }
    PARAMETRIZE { type = TYPE_GROUND; restricted = FALSE; expected = 1; }

    SetMonotype(type);
    if (restricted)
        FlagSet(FLAG_RESTRICTED_MODE);
    FlagSet(FLAG_BADGE03_GET);
    CreateMon(&mon, SPECIES_NINCADA, 5, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonTierPoints(&mon), 1);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), expected);

    CreateMon(&mon, SPECIES_SHEDINJA, 20, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 6);
}

TEST("Elastic-tests: Mono Normal Fletchling qualifies for free teaching once its own cost drops")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_FLETCHLING, 5, 0, OTID_STRUCT_PLAYER_ID);
    SetMonotype(TYPE_NORMAL);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 3);
    FlagSet(FLAG_BADGE02_GET);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 2);
    EXPECT(IsMonWithinMaxTierPoints(&mon, CENTER_TUTOR_MAX_TIER_POINTS));
    SetMonotype(TYPE_FIRE);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 4);
    SetMonotype(TYPE_FLYING);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 4);
    SetMonotype(TYPE_NONE);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 4);
    EXPECT_EQ(GetMonTierPoints(&mon), 2);
}

TEST("Elastic-tests: MaxTierPoints follows compatible branches through off-type intermediate stages")
{
    struct Pokemon mon;

    FlagSet(FLAG_BADGE04_GET);
    CreateMon(&mon, SPECIES_EEVEE, 5, 0, OTID_STRUCT_PLAYER_ID);
    SetMonotype(TYPE_NORMAL);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 1);
    SetMonotype(TYPE_ELECTRIC);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 3);
    SetMonotype(TYPE_WATER);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 4);

    CreateMon(&mon, SPECIES_RALTS, 5, 0, OTID_STRUCT_PLAYER_ID);
    SetMonotype(TYPE_FIGHTING);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 5);
}

TEST("Elastic-tests: MaxTierPoints excludes Mega forms that lose the chosen type")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_MAGIKARP, 5, 0, OTID_STRUCT_PLAYER_ID);
    SetMonotype(TYPE_FLYING);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 4);
    SetMonotype(TYPE_WATER);
    EXPECT_EQ(GetMonMaxTierPoints(&mon), 5);
}

TEST("Elastic-tests: Restricted Ninjask evolution creates no Shedinja and spends no Poke Ball")
{
    bool32 restricted;
    PARAMETRIZE { restricted = FALSE; }
    PARAMETRIZE { restricted = TRUE; }

    SetMonotype(TYPE_NONE);
    if (restricted)
        FlagSet(FLAG_RESTRICTED_MODE);

    ZeroPlayerPartyMons();
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    CreateMon(mon, SPECIES_NINCADA, 19, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(mon), SPECIES_NONE);
    CreateMon(mon, SPECIES_NINCADA, 20, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(mon), SPECIES_NINJASK);

    CreateMon(mon, SPECIES_NINJASK, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculatePlayerPartyCount();
    EXPECT(AddBagItem(ITEM_POKE_BALL, 1));
    u32 balls = CountTotalItemQuantityInBag(ITEM_POKE_BALL);
    Test_CreateShedinja(mon);
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], restricted ? 1 : 2);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_NINJASK);
    EXPECT_EQ(GetMonData(mon + 1, MON_DATA_SPECIES), restricted ? SPECIES_NONE : SPECIES_SHEDINJA);
    EXPECT_EQ(CountTotalItemQuantityInBag(ITEM_POKE_BALL), balls - (!restricted && P_SHEDINJA_BALL >= GEN_4));
}

TEST("Elastic-tests: Evolution restrictions: ordinary Wurmple keeps both personality branches")
{
    struct Pokemon mon;

    CreateMonWithIVsPersonality(&mon, SPECIES_WURMPLE, 7, 0, 0);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_CASCOON);
    CreateMonWithIVsPersonality(&mon, SPECIES_WURMPLE, 7, 0, 9 << 16);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_SILCOON);
}

TEST("Elastic-tests: Restricted item levels gate use but preserve the matching party menu preview")
{
    enum Species species = SPECIES_NONE;
    const struct Evolution *evolution = NULL;
    u32 minimumLevel = 0;
    struct Pokemon mon;

    for (enum Species id = SPECIES_NONE + 1; id < NUM_SPECIES; id++)
    {
        if (!IsSpeciesEnabled(id))
            continue;
        for (const struct Evolution *evo = GetSpeciesEvolutions(id); evo != NULL && evo->method != EVOLUTIONS_END; evo++)
        {
            if (evo->method != EVO_ITEM || evo->params == NULL)
                continue;
            for (u32 j = 0; evo->params[j].condition != CONDITIONS_END; j++)
            {
                if (evo->params[j].condition == IF_MIN_RESTRICTED_LEVEL)
                {
                    PARAMETRIZE_LABEL("%S", GetSpeciesName(id)) {
                        species = id;
                        evolution = evo;
                        minimumLevel = evo->params[j].arg1;
                    }
                }
            }
        }
    }

    EXPECT(evolution != NULL);
    FlagClear(FLAG_RESTRICTED_MODE);
    enum Item item = evolution->param;
    CreateMon(&mon, species, minimumLevel - 1, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, item, NULL, NULL, CHECK_EVO), evolution->targetSpecies);
    EXPECT(!DoesNotMeetRestrictedEvoItemConditions(&mon, item));

    FlagSet(FLAG_RESTRICTED_MODE);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_CHECK, item, NULL, NULL, CHECK_EVO), evolution->targetSpecies);
    EXPECT(DoesNotMeetRestrictedEvoItemConditions(&mon, item));
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, item, NULL, NULL, CHECK_EVO), SPECIES_NONE);

    CreateMon(&mon, species, minimumLevel, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(!DoesNotMeetRestrictedEvoItemConditions(&mon, item));
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, item, NULL, NULL, CHECK_EVO), evolution->targetSpecies);
}

TEST("Elastic-tests: Restricted item levels leave unrelated items and trade evolutions alone")
{
    struct Pokemon mon;

    FlagSet(FLAG_RESTRICTED_MODE);
    CreateMon(&mon, SPECIES_SLOWPOKE, 5, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(!DoesNotMeetRestrictedEvoItemConditions(&mon, ITEM_LINKING_CORD));

    CreateMon(&mon, SPECIES_KADABRA, 16, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_TRADE, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_ALAKAZAM);
}

TEST("Elastic-tests: Evolution restrictions: unrelated item evolutions remain unrestricted")
{
    struct Pokemon mon;

    FlagSet(FLAG_RESTRICTED_MODE);
    CreateMon(&mon, SPECIES_PIKACHU, 5, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(!DoesNotMeetRestrictedEvoItemConditions(&mon, ITEM_THUNDER_STONE));
}

TEST("Elastic-tests: Evolution restrictions: blocked item evolution remains visible to item checks")
{
    struct Pokemon mon;

    FlagSet(FLAG_RESTRICTED_MODE);
    CreateMon(&mon, SPECIES_NIDORINO, 24, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_CHECK, ITEM_MOON_STONE, NULL, NULL, CHECK_EVO), SPECIES_NIDOKING);
    EXPECT(DoesNotMeetRestrictedEvoItemConditions(&mon, ITEM_MOON_STONE));
}

TEST("Elastic-tests: Evolution restrictions: Woobat can evolve below level 18 outside Restricted Mode")
{
    struct Pokemon mon;

    CreateHappyMon(&mon, SPECIES_WOOBAT, 17);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_SWOOBAT);
}

TEST("Elastic-tests: Evolution restrictions: Restricted Mode blocks Woobat below level 18")
{
    struct Pokemon mon;

    FlagSet(FLAG_RESTRICTED_MODE);
    CreateHappyMon(&mon, SPECIES_WOOBAT, 17);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_NONE);
}

TEST("Elastic-tests: Evolution restrictions: Restricted Mode allows Woobat at level 18")
{
    struct Pokemon mon;

    FlagSet(FLAG_RESTRICTED_MODE);
    CreateHappyMon(&mon, SPECIES_WOOBAT, 18);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_SWOOBAT);
}

TEST("Elastic-tests: Evolution restrictions: Restricted Mode blocks Golbat below level 30")
{
    struct Pokemon mon;

    FlagSet(FLAG_RESTRICTED_MODE);
    CreateHappyMon(&mon, SPECIES_GOLBAT, 29);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_NONE);
}

TEST("Elastic-tests: Evolution restrictions: Restricted Mode allows Golbat at level 30")
{
    struct Pokemon mon;

    FlagSet(FLAG_RESTRICTED_MODE);
    CreateHappyMon(&mon, SPECIES_GOLBAT, 30);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_CROBAT);
}

TEST("Elastic-tests: Evolution restrictions: Fletchling evolves when monotype mode is disabled")
{
    struct Pokemon mon;

    CreateMon(&mon, SPECIES_FLETCHLING, 17, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_FLETCHINDER);
}

TEST("Elastic-tests: Evolution restrictions: Fire monotype permits Fletchling evolution")
{
    struct Pokemon mon;

    SetMonotype(TYPE_FIRE);
    CreateMon(&mon, SPECIES_FLETCHLING, 17, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_FLETCHINDER);
}

TEST("Elastic-tests: Evolution restrictions: Flying monotype permits Fletchling evolution")
{
    struct Pokemon mon;

    SetMonotype(TYPE_FLYING);
    CreateMon(&mon, SPECIES_FLETCHLING, 17, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_FLETCHINDER);
}

TEST("Elastic-tests: Evolution restrictions: incompatible monotype blocks Fletchling evolution")
{
    struct Pokemon mon;

    SetMonotype(TYPE_WATER);
    CreateMon(&mon, SPECIES_FLETCHLING, 17, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_NONE);
}

TEST("Elastic-tests: Evolution restrictions: Water monotype permits Magikarp evolution")
{
    struct Pokemon mon;

    SetMonotype(TYPE_WATER);
    CreateMon(&mon, SPECIES_MAGIKARP, 20, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_GYARADOS);
}

TEST("Elastic-tests: Evolution restrictions: Flying monotype permits Magikarp evolution")
{
    struct Pokemon mon;

    SetMonotype(TYPE_FLYING);
    CreateMon(&mon, SPECIES_MAGIKARP, 20, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_GYARADOS);
}

TEST("Elastic-tests: Evolution restrictions: incompatible monotype blocks Magikarp evolution")
{
    struct Pokemon mon;

    SetMonotype(TYPE_FIRE);
    CreateMon(&mon, SPECIES_MAGIKARP, 20, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_NONE);
}

TEST("Elastic-tests: Evolution restrictions: Restricted and monotype gates compose independently")
{
    struct Pokemon mon;

    FlagSet(FLAG_RESTRICTED_MODE);
    SetMonotype(TYPE_FIRE);
    CreateMon(&mon, SPECIES_FLETCHLING, 17, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_FLETCHINDER);
}

TEST("Elastic-tests: Evolution restrictions: Restricted Snom friendship evolution requires level eighteen")
{
    gLocalTime.hours = 22;
    FlagSet(FLAG_RESTRICTED_MODE);
    CreateHappyMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_SNOM, 17);
    gPartiesCount[B_TRAINER_PLAYER] = 1;
    EXPECT_EQ(GetNormalEvolution(&gParties[B_TRAINER_PLAYER][0]), SPECIES_NONE);

    CreateHappyMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_SNOM, 18);
    EXPECT_EQ(GetNormalEvolution(&gParties[B_TRAINER_PLAYER][0]), SPECIES_FROSMOTH);
}

TEST("Elastic-tests: Evolution restrictions: Restricted walking evolutions retain their level floors")
{
    static const struct
    {
        enum Species species;
        u32 minimumLevel;
    } cases[] =
    {
        { SPECIES_RELLOR, 20 },
        { SPECIES_PAWMO, 25 },
        { SPECIES_BRAMBLIN, 25 },
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(cases); i++)
    {
        const struct Evolution *evolution = GetSpeciesEvolutions(cases[i].species);

        EXPECT_EQ(evolution[0].params[0].condition, IF_MIN_OVERWORLD_STEPS);
        EXPECT_EQ(evolution[0].params[0].arg1, 1000);
        EXPECT_EQ(evolution[0].params[1].condition, IF_MIN_RESTRICTED_LEVEL);
        EXPECT_EQ(evolution[0].params[1].arg1, cases[i].minimumLevel);
    }
}

TEST("Elastic-tests: Chansey requires level 60 and friendship in Restricted Mode")
{
    bool32 restricted, happy;
    u32 level;
    enum Species expected;
    struct Pokemon mon;

    PARAMETRIZE { restricted = TRUE;  happy = TRUE;  level = 59; expected = SPECIES_NONE; }
    PARAMETRIZE { restricted = TRUE;  happy = TRUE;  level = 60; expected = SPECIES_BLISSEY; }
    PARAMETRIZE { restricted = TRUE;  happy = TRUE;  level = 61; expected = SPECIES_BLISSEY; }
    PARAMETRIZE { restricted = TRUE;  happy = FALSE; level = 60; expected = SPECIES_NONE; }
    PARAMETRIZE { restricted = FALSE; happy = TRUE;  level = 59; expected = SPECIES_BLISSEY; }

    if (restricted)
        FlagSet(FLAG_RESTRICTED_MODE);
    else
        FlagClear(FLAG_RESTRICTED_MODE);

    if (happy)
        CreateHappyMon(&mon, SPECIES_CHANSEY, level);
    else
        CreateMon(&mon, SPECIES_CHANSEY, level, 0, OTID_STRUCT_PLAYER_ID);

    EXPECT_EQ(GetNormalEvolution(&mon), expected);
}

TEST("Elastic-tests: Happiny's evolution replaces the consumed Oval Stone with a Lucky Punch")
{
    struct Pokemon mon;
    enum Item item = ITEM_OVAL_STONE;
    enum Species species;

    RtcCalcLocalTimeOffset(1, 12, 0, 0);
    CreateMon(&mon, SPECIES_HAPPINY, 20, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_HELD_ITEM, &item);
    EXPECT_EQ(GetNormalEvolution(&mon), SPECIES_CHANSEY);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_OVAL_STONE);

    species = GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, DO_EVO);
    EXPECT_EQ(species, SPECIES_CHANSEY);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT(!TryGiveEvolutionHeldItem(&mon, SPECIES_HAPPINY));

    SetMonData(&mon, MON_DATA_SPECIES, &species);
    EXPECT(TryGiveEvolutionHeldItem(&mon, SPECIES_HAPPINY));
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_LUCKY_PUNCH);
    EXPECT(!TryGiveEvolutionHeldItem(&mon, SPECIES_HAPPINY));
}

TEST("Elastic-tests: Evolution never overwrites Chansey's existing held item")
{
    struct Pokemon mon;
    enum Item item = ITEM_ORAN_BERRY;

    CreateMon(&mon, SPECIES_CHANSEY, 20, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT(!TryGiveEvolutionHeldItem(&mon, SPECIES_CHANSEY));
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_NONE);
    SetMonData(&mon, MON_DATA_HELD_ITEM, &item);
    EXPECT(!TryGiveEvolutionHeldItem(&mon, SPECIES_HAPPINY));
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HELD_ITEM), ITEM_ORAN_BERRY);
}

TEST("Elastic-tests: Restricted Chansey can only swap Lucky Punch and Lucky Egg until badge eight")
{
    enum Item heldItem, replacement;
    PARAMETRIZE { heldItem = ITEM_LUCKY_PUNCH; replacement = ITEM_LUCKY_EGG; }
    PARAMETRIZE { heldItem = ITEM_LUCKY_EGG; replacement = ITEM_LUCKY_PUNCH; }

    FlagClear(FLAG_RESTRICTED_MODE);
    FlagClear(FLAG_BADGE07_GET);
    FlagClear(FLAG_BADGE08_GET);
    EXPECT(!IsHeldItemChangeBlocked(SPECIES_CHANSEY, heldItem, ITEM_NONE));
    EXPECT(!IsHeldItemChangeBlocked(SPECIES_CHANSEY, heldItem, ITEM_EVIOLITE));

    FlagSet(FLAG_RESTRICTED_MODE);
    FlagSet(FLAG_BADGE07_GET);
    EXPECT(!IsHeldItemChangeBlocked(SPECIES_CHANSEY, heldItem, replacement));
    EXPECT(IsHeldItemChangeBlocked(SPECIES_CHANSEY, heldItem, ITEM_NONE));
    EXPECT(IsHeldItemChangeBlocked(SPECIES_CHANSEY, heldItem, ITEM_EVIOLITE));
    EXPECT(!IsHeldItemChangeBlocked(SPECIES_CHANSEY, ITEM_ORAN_BERRY, ITEM_NONE));
    EXPECT(!IsHeldItemChangeBlocked(SPECIES_BLISSEY, heldItem, ITEM_NONE));

    FlagSet(FLAG_BADGE08_GET);
    EXPECT(!IsHeldItemChangeBlocked(SPECIES_CHANSEY, heldItem, ITEM_NONE));
    EXPECT(!IsHeldItemChangeBlocked(SPECIES_CHANSEY, heldItem, ITEM_EVIOLITE));
}
