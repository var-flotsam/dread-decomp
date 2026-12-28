// Copy constructor of a layered class with a refcounted pointer at +0xa0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAirAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderBeamBurstAttack.h"
#include "game/UnkRefObj.h"
#include "types.h"

void fn_710042a398(char* self, const char* other) {
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(self + 0x8, other + 0x8, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(self + 0x28, other + 0x28, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35018[2];
    __builtin_memcpy(self + 0x48, other + 0x48, 8);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35498[2];
    __builtin_memcpy(self + 0x50, other + 0x50, 52);
    *reinterpret_cast<void***>(self + 0x88) = &g_unk_7101a22d48[2];
    __builtin_memcpy(self + 0x90, other + 0x90, 8);
    __builtin_memcpy(self + 0x98, other + 0x98, 8);
    *reinterpret_cast<u64*>(self + 0xa0) = 0;
    UnkRefObj* n = *reinterpret_cast<UnkRefObj* const*>(other + 0xa0);
    if (n) {
        ++n->ref_count;
        UnkRefObj* old = *reinterpret_cast<UnkRefObj**>(self + 0xa0);
        if (old) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        *reinterpret_cast<UnkRefObj**>(self + 0xa0) = n;
    }
    *reinterpret_cast<u64*>(self + 0xa8) = *reinterpret_cast<const u64*>(other + 0xa8);
}
