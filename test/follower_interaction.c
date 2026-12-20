#include "global.h"
#include "constants/event_objects.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "test/test.h"

TEST("Elastic-tests: Talking to a party follower uses its script without a map template")
{
    struct ObjectEvent saved = gObjectEvents[0];
    gObjectEvents[0] = (struct ObjectEvent){
        .active = TRUE,
        .localId = OBJ_EVENT_ID_FOLLOWER,
    };

    const u8 *script = GetObjectEventScriptPointerByObjectEventId(0);
    gObjectEvents[0] = saved;
    EXPECT(script == EventScript_Follower);
}
