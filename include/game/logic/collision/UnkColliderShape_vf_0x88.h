#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/logic/collision/UnkColliderShape_b46a3.h"
#include "types.h"

// The virtual function at 0x88 of the object a CCollider holds at +0x158.
inline void UnkColliderShape_vf_0x88(UnkColliderShape_b46a3* self, u32 value) {
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void (*)(UnkColliderShape_b46a3*, u32)>(vtable[0x88 / 8])(self, value);
}
