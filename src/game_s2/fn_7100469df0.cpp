// Guarded initialiser of the global id "spinjump2attack_uppercut" (an inline variable): constructs it
// once and registers its destructor to run at exit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUInit.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

extern u64 g_unk_71726cbe88;
extern base::global::CStrId g_unk_71726cbe80;

void InitSpinjump2attackUppercutId() {
    if (!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726cbe88), __ATOMIC_ACQUIRE) & 1)) {
        if (__cxa_guard_acquire(&g_unk_71726cbe88)) {
            new (&g_unk_71726cbe80) CStrId("spinjump2attack_uppercut", true);
            fn_7100000250(CStrId_Destroy, &g_unk_71726cbe80, &g_unk_7101a19000);
            __cxa_guard_release(&g_unk_71726cbe88);
        }
    }
}
