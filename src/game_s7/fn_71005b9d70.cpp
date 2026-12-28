// Guarded initialisers of global ids (inline variables), copies of fn_7100464520: each constructs
// its id once and registers its destructor to run at exit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1091.h"
#include "game/UnkTU881.h"
#include "game/UnkTUInit.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

extern u64 g_unk_717272d618;
extern u8 g_unk_717272d610[];

void InitCollisionCamera028StrIdOnce() {
    if (!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726eb3d8), __ATOMIC_ACQUIRE) & 1)) {
        if (__cxa_guard_acquire(&g_unk_71726eb3d8)) {
            new (g_unk_71726eb3d0) CStrId("collision_camera_028", true);
            fn_7100000250(CStrId_Destroy, g_unk_71726eb3d0, &g_unk_7101a19000);
            __cxa_guard_release(&g_unk_71726eb3d8);
        }
    }
}

void GuardedInitV3WanderCenterStrId() {
    if (!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_717270aea8), __ATOMIC_ACQUIRE) & 1)) {
        if (__cxa_guard_acquire(&g_unk_717270aea8)) {
            new (g_unk_717270aea0) CStrId("v3WanderCenter", true);
            fn_7100000250(CStrId_Destroy, g_unk_717270aea0, &g_unk_7101a19000);
            __cxa_guard_release(&g_unk_717270aea8);
        }
    }
}

void InitFinishedStrIdOnce() {
    if (!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_717272d618), __ATOMIC_ACQUIRE) & 1)) {
        if (__cxa_guard_acquire(&g_unk_717272d618)) {
            new (g_unk_717272d610) CStrId("finished", true);
            fn_7100000250(CStrId_Destroy, g_unk_717272d610, &g_unk_7101a19000);
            __cxa_guard_release(&g_unk_717272d618);
        }
    }
}
