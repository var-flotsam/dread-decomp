// CCharClassSetLockEnvironmentEvent's unit: passes the event's three flags to the environment
// manager (created on first use, as the lua_bind getters do in src/script/lua_bind.cpp) through
// fn_7100d8efd0. Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "game/UnkTU0.h"
#include "types.h"

struct UnkSetLockEnvironmentEvent {
    u8 unk_0x0[0xc];
    bool bMusic;
    bool bEnvironment;
    bool bSound;
};

void CCharClassSetLockEnvironmentEvent_ApplyLockFlags(UnkSetLockEnvironmentEvent* self) {
    void* m = g_unk_7101d47368;
    if (!m) {
        m = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(m);
        g_unk_7101d47368 = m;
    }
    fn_7100d8efd0(m, self->bEnvironment, self->bSound, self->bMusic);
}
