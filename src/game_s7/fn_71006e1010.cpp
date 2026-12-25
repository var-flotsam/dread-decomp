// Copies of fn_7100898e80 (src/game_s7/fn_71005b9d70.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_71006e1010, fn_71006e5a90.
// Guarded initialisers of global ids (inline variables), copies of fn_7100464520: each constructs
// its id once and registers its destructor to run at exit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CXParasiteAIComponent.h"
#include "game/UnkTU1091.h"
#include "game/UnkTU881.h"
#include "game/UnkTUInit.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

extern u64 g_unk_717270b878;
extern u64 g_unk_717270aeb8;
extern u8 g_unk_717270aeb0[];

void fn_71006e1010() {
    if (!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_717270aeb8), __ATOMIC_ACQUIRE) & 1)) {
        if (__cxa_guard_acquire(&g_unk_717270aeb8)) {
            new (g_unk_717270aeb0) CStrId("v3FleePos", true);
            fn_7100000250(CStrId_Destroy, g_unk_717270aeb0, &g_unk_7101a19000);
            __cxa_guard_release(&g_unk_717270aeb8);
        }
    }
}

void fn_71006e5a90() {
    if (!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_717270b878), __ATOMIC_ACQUIRE) & 1)) {
        if (__cxa_guard_acquire(&g_unk_717270b878)) {
            new (g_unk_717270b870) CStrId("v3FleePos", true);
            fn_7100000250(CStrId_Destroy, g_unk_717270b870, &g_unk_7101a19000);
            __cxa_guard_release(&g_unk_717270b878);
        }
    }
}
