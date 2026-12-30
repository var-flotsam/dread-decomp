#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFxObjectPool.h"

// Calls slot 0x10 of the pool's vtable.
inline void UnkFxObjectPool_vf_0x10(UnkFxObjectPool* pool) {
    void** vtable = *reinterpret_cast<void***>(pool);
    reinterpret_cast<void (*)(UnkFxObjectPool*)>(vtable[0x10 / 8])(pool);
}
