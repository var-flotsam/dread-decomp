// Guarded initialiser of the global id "attackdashslash4m" (an inline variable): constructs it
// once and registers its destructor to run at exit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/UnkTUInit.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

extern u64 g_unk_71726cbb90;

void CChozoRobotSoldierCannonShotAttack_InitAttackDashSlash4mStrId() {
    if (!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726cbb90), __ATOMIC_ACQUIRE) & 1)) {
        if (__cxa_guard_acquire(&g_unk_71726cbb90)) {
            new (g_unk_71726cbb88) CStrId("attackdashslash4m", true);
            fn_7100000250(CStrId_Destroy, g_unk_71726cbb88, &g_unk_7101a19000);
            __cxa_guard_release(&g_unk_71726cbb90);
        }
    }
}
