// Copy constructor of a layered class with a refcounted pointer at +0x78.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAirAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderLandingSlamAttack.h"
#include "game/UnkRefObj.h"
#include "types.h"


void fn_7100438204(char* self, const char* other) {
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(self + 0x8, other + 0x8, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(self + 0x28, other + 0x28, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35018[2];
    __builtin_memcpy(self + 0x48, other + 0x48, 8);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35e48[2];
    __builtin_memcpy(self + 0x50, other + 0x50, 16);
    *reinterpret_cast<void***>(self + 0x60) = &g_unk_7101a22d48[2];
    __builtin_memcpy(self + 0x68, other + 0x68, 8);
    __builtin_memcpy(self + 0x70, other + 0x70, 8);
    *reinterpret_cast<u64*>(self + 0x78) = 0;
    UnkRefObj* n = *reinterpret_cast<UnkRefObj* const*>(other + 0x78);
    if (n) {
        ++n->ref_count;
        UnkRefObj* old = *reinterpret_cast<UnkRefObj**>(self + 0x78);
        if (old) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        *reinterpret_cast<UnkRefObj**>(self + 0x78) = n;
    }
}
