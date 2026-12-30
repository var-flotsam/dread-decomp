#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "types.h"

// The check at slot 0x58 of an attack's vtable; the base's is fn_7100360b84 (game/CAttack.h).
inline bool CAttack_vf_0x58(CAttack* attack, void* arg, u32 arg2) {
    void** vtable = *reinterpret_cast<void***>(attack);
    return reinterpret_cast<bool (*)(CAttack*, void*, u32)>(vtable[0x58 / 8])(attack, arg, arg2);
}
