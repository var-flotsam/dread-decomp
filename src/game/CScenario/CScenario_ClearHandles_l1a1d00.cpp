// CScenario's unit: every handle in the array at +0x828 that still has a target has it removed from the
// manager, then all the handles are released and the array emptied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CScenario.h"
#include "game/UnkScenario.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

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
    auto* self = reinterpret_cast<UnkScenario*>(scenario);
    for (WeakHandle **it = self->field_0x828.data, **end = self->field_0x828.data + self->field_0x828.count; it != end;
         ++it) {
        if (*it && (*it)->target)
            fn_7100d46c60(Manager(), reinterpret_cast<UnkCollisionObject*>(*it ? (*it)->target : nullptr));
    }
    for (u64 i = 0; i < self->field_0x828.count; ++i) {
        if (WeakHandle* handle = self->field_0x828.data[i]) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    self->field_0x828.count = 0;
}
