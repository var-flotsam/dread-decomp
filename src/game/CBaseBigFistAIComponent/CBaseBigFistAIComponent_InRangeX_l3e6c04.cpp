// CBaseBigFistAIComponent unit: true when the target's x lies within `range` of the owner's x and a
// flag on the target is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBaseBigFistAIComponent.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkBigFistFlags {
    u8 pad_0x0[0xf9];
    u8 field_0xf9;
};

struct UnkBigFistAI_gla {
    void* vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
};

inline bool Between(f32 v, f32 lo, f32 hi) {
    if (v > lo && v < hi)
        return true;
    return false;
}

bool fn_71003e6c04(UnkBigFistAI_gla* self, f32 range) {
    if (range <= 0.0f)
        return false;
    f32 x = self->owner->field_0x44;
    f32 target_x = fn_7100d7c990(self->owner)->field_0x44;
    UnkBigFistFlags* flags =
        static_cast<UnkBigFistFlags*>(fn_7100d7c990(self->owner)->field_0x1f0);
    f32 lo = x - range;
    f32 hi = x + range;
    if (flags->field_0xf9 && Between(target_x, lo, hi))
        return true;
    return false;
}
