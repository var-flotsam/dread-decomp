// Runs fn_71010fa290 on the object, then, when both flags at +0x4fc/+0x4fd of the object it
// holds at +0x146b8 are set, passes a global instance (0x108 bytes, created on first use with
// allocation flags 0x3f) to fn_71011a710c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBTAIComponent_l369db8.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkBufferStringPool.h"
#include "types.h"

void fn_71010fa290(char* self);

// The instance, reached through the GOT.

void fn_7100369650(char* self) {
    fn_71010fa290(self);
    UnkAttackSettings_l369db8* settings = reinterpret_cast<UnkBTAIComponent_l369db8*>(self)->settings;
    if (settings->enabled && settings->field_0x4fd) {
        char* instance = g_unk_71726b2398;
        if (!instance) {
            instance = static_cast<char*>(AllocateObject(0x108, 0x3f));
            fn_71011a664c(instance);
            g_unk_71726b2398 = instance;
        }
        fn_71011a710c(instance);
    }
}
