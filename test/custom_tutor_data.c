#include "global.h"
#include "test/test.h"

extern const u16 gTechTutorAlways[];
extern const u16 gTechTutor1Badge[];
extern const u32 gTechTutorAlwaysCount;
extern const u32 gTechTutor1BadgeCount;

TEST("Elastic-tests: Roar Whirlwind and Upper Hand retain their custom Tech Tutor tiers")
{
    EXPECT_GE(gTechTutorAlwaysCount, 2u);
    EXPECT_GE(gTechTutor1BadgeCount, 1u);
    EXPECT_EQ(gTechTutorAlways[gTechTutorAlwaysCount - 2], MOVE_ROAR);
    EXPECT_EQ(gTechTutorAlways[gTechTutorAlwaysCount - 1], MOVE_WHIRLWIND);
    EXPECT_EQ(gTechTutor1Badge[0], MOVE_UPPER_HAND);
}

TEST("Elastic-tests: Twister retains its later one-badge Tech Tutor placement")
{
    EXPECT_GE(gTechTutor1BadgeCount, 2u);
    EXPECT_EQ(gTechTutor1Badge[1], MOVE_TWISTER);
}
