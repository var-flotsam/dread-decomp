// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CCooldownXBossAttack.h"
#include "game/CCooldownXBossWindTunnelAttack.h"
#include "game/UnkRefObj.h"
#include "reflected/CAttack.h"
#include "types.h"

void fn_71004cc9d4(char* self, const char* other) {
    auto* attack = reinterpret_cast<CAttack*>(self);
    auto* source = reinterpret_cast<const CAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a3e3a8[2];
    *reinterpret_cast<u64*>(self + 0x28) = *reinterpret_cast<const u64*>(other + 0x28);
    *reinterpret_cast<u32*>(self + 0x30) = *reinterpret_cast<const u32*>(other + 0x30);
    *reinterpret_cast<u32*>(self + 0x34) = *reinterpret_cast<const u32*>(other + 0x34);
    *reinterpret_cast<u32*>(self + 0x38) = *reinterpret_cast<const u32*>(other + 0x38);
    *reinterpret_cast<u32*>(self + 0x3c) = *reinterpret_cast<const u32*>(other + 0x3c);
    *reinterpret_cast<u32*>(self + 0x40) = *reinterpret_cast<const u32*>(other + 0x40);
    *reinterpret_cast<u32*>(self + 0x44) = *reinterpret_cast<const u32*>(other + 0x44);
    *reinterpret_cast<u32*>(self + 0x48) = *reinterpret_cast<const u32*>(other + 0x48);
    *reinterpret_cast<u32*>(self + 0x4c) = *reinterpret_cast<const u32*>(other + 0x4c);
    *reinterpret_cast<u32*>(self + 0x50) = *reinterpret_cast<const u32*>(other + 0x50);
    *reinterpret_cast<u32*>(self + 0x54) = *reinterpret_cast<const u32*>(other + 0x54);
    __builtin_memcpy(self + 0x58, other + 0x58, 9);
    *reinterpret_cast<void***>(self) = &g_unk_7101a3eae0[2];
    __builtin_memcpy(self + 0x68, other + 0x68, 44);
}
