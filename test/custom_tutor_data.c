#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "test/test.h"

extern const u16 gTechTutorAlways[];
extern const u16 gTechTutor1Badge[];
extern const u16 gTechTutor3Badge[];
extern const u32 gTechTutorAlwaysCount;
extern const u32 gTechTutor1BadgeCount;
extern const u32 gTechTutor3BadgeCount;

static bool32 TutorHasMove(const u16 *moves, u32 count, u16 move)
{
    for (u32 i = 0; i < count; i++)
        if (moves[i] == move)
            return TRUE;
    return FALSE;
}

TEST("Elastic-tests: Tech Tutor offers configured moves at their badge gates")
{
    const u16 *configured = gTechTutorAlways;
    u32 count = 0;
    u16 flag = 0;
    PARAMETRIZE { configured = gTechTutorAlways; count = gTechTutorAlwaysCount; flag = 0; }
    PARAMETRIZE { configured = gTechTutor1Badge; count = gTechTutor1BadgeCount; flag = FLAG_BADGE01_GET; }
    PARAMETRIZE { configured = gTechTutor3Badge; count = gTechTutor3BadgeCount; flag = FLAG_BADGE03_GET; }

    struct Pokemon mon;
    u16 before[MAX_TUTOR_LIST] = {0};
    u16 after[MAX_TUTOR_LIST] = {0};
    u16 emptyMove = MOVE_NONE;
    CreateMon(&mon, SPECIES_MEW, 50, 0, OTID_STRUCT_PLAYER_ID);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonData(&mon, MON_DATA_MOVE1 + i, &emptyMove);
    VarSet(VAR_TEMP_9, MOVE_TUTOR_TECH);
    u32 beforeCount = GetNPCTutorableMoves(&mon, before);
    if (flag)
        FlagSet(flag);
    u32 afterCount = GetNPCTutorableMoves(&mon, after);

    for (u32 i = 0; i < count; i++)
    {
        u16 move = configured[i];
        if (!CanLearnTeachableMove(SPECIES_MEW, move))
            continue;
        EXPECT_EQ(TutorHasMove(before, beforeCount, move),
                  TutorHasMove(gTechTutorAlways, gTechTutorAlwaysCount, move));
        EXPECT(TutorHasMove(after, afterCount, move));
    }
}
