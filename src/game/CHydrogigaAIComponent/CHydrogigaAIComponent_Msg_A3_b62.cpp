// CHydrogigaAIComponent unit: fn_71005c3d38 handles one message id (the global id g_unk_71726eb3d0): it clears a
// flag of the lazily created manager g_unk_7101d47360 and reports the message handled.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU881.h"
#include "types.h"

struct UnkManager;

struct UnkHydrogigaMsg_b62a3 {
    u8 pad_0x0[0x10];
    u64 id;
};

bool fn_71005c3d38(void* self, UnkHydrogigaMsg_b62a3* msg) {
    if (__builtin_expect(msg->id == *reinterpret_cast<u64*>(g_unk_71726eb3d0), 0)) {
        void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    static_cast<UnkSubAreaMgr_b190*>(manager)->field_0xae0 = false;
    return true;
    }
    return false;
}
