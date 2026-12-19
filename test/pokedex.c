#include "global.h"
#include "bg.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "sprite.h"
#include "test/test.h"
#include "window.h"

static void CountPokedexSpriteUpdates(struct Sprite *sprite)
{
    sprite->data[0]++;
}

TEST("Elastic-tests: Closing the Pokedex skips sprite callbacks on the field return frame")
{
    static const struct WindowTemplate emptyWindows[] = { DUMMY_WIN_TEMPLATE };
    MainCallback runner = gMain.callback2;
    u8 runnerState = gMain.state;
    u32 spriteId;
    u32 updatesBeforeClose, updatesAfterClose;
    MainCallback nextCallback;

    ResetBgs();
    // ResetBgs leaves tilemap pointers from earlier tests in place.
    for (u32 bg = 0; bg < NUM_BACKGROUNDS; bg++)
        UnsetBgTilemapBuffer(bg);
    InitWindows(emptyWindows);
    ResetPaletteFade();
    ResetSpriteData();
    spriteId = CreateInvisibleSprite(CountPokedexSpriteUpdates);
    EXPECT(spriteId < MAX_SPRITES);

    // Search exit first restores the list, then runs the shared close task.
    Test_StartPokedexSearchExit();
    gMain.callback2();
    updatesBeforeClose = gSprites[spriteId].data[0];
    gMain.callback2();
    updatesAfterClose = gSprites[spriteId].data[0];
    nextCallback = gMain.callback2;
    SetMainCallback2(runner);
    gMain.state = runnerState;
    DestroySprite(&gSprites[spriteId]);

    EXPECT_EQ(updatesBeforeClose, 1);
    EXPECT(nextCallback == CB2_ReturnToFieldWithOpenMenu);
    EXPECT_EQ(updatesAfterClose, updatesBeforeClose);
}
