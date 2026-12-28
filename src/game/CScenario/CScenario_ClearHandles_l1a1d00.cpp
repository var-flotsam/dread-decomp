// CScenario's unit: every handle in the array at +0x828 that still has a target has it removed from the
// manager, then all the handles are released and the array emptied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CScenario.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkScenario_l1a1d00 {
    u8 pad_0x0[0x828];
    WeakHandle** handles;  // 0x828
    u32 handle_count;      // 0x830
};

static inline UnkManager_7100863a8c* Manager() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

void fn_71011a1d00(UnkGameManagerSub_0x608* scenario) {
    auto* self = reinterpret_cast<UnkScenario_l1a1d00*>(scenario);
    for (WeakHandle** it = self->handles, **end = self->handles + self->handle_count; it != end; ++it) {
        if (*it && (*it)->target)
            fn_7100d46c60(Manager(), reinterpret_cast<UnkCollisionObject*>(*it ? (*it)->target : nullptr));
    }
    for (u64 i = 0; i < self->handle_count; ++i) {
        if (WeakHandle* handle = self->handles[i]) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    self->handle_count = 0;
}
