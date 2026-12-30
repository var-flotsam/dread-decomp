#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

// An actor's AI component (+0x240), as fn_7100362938 reads it. UnkAIComponent (game/UnkAIComponent.h),
// UnkAIComponent_CAIComponent (game/UnkAIComponent_CAIComponent.h) and UnkTU2702Component (game/UnkTU2702Component.h)
// are other views.
struct UnkAIComponent_7100362938 {
    void** vtable;
    u8 pad_0x8[0x8];
    base::reflection::ReflectedObject* field_0x10;

    // vtable slot 0x670: a distance.
    f32 vf_0x670() { return reinterpret_cast<f32 (*)(UnkAIComponent_7100362938*)>(vtable[0x670 / 8])(this); }
};
