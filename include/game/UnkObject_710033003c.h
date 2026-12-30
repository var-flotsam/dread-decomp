#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The object at +0x1610 of an actor's AI component (field_0x1610 of UnkAIComponent, game/UnkAIComponent.h).
struct UnkObject_710033003c {
    void** vtable;

    s32 vf_0x78(void* a, void* b, void* c) {
        return reinterpret_cast<s32 (*)(UnkObject_710033003c*, void*, void*, void*)>(vtable[0x78 / 8])(this, a, b, c);
    }
};
