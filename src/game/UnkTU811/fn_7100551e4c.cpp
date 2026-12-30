// Unit 811 (CEmmyAIComponent hint): a point (w = 1) scaled by a value of the object at +0x29ee0; the
// base point depends on the AI state (a table entry 0 or 1, else zero).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkEmmyScaledPoint.h"
#include "game/UnkTU811.h"
#include "types.h"

// CLEANUP(steering): barrier: keeps the zero point a block of its own
UnkEmmyPoint4 fn_7100551e4c(UnkEmmyScaledAI* self) {
    base::math::Vector3 v;
    if (fn_710054ad2c(reinterpret_cast<UnkEmmyAIView*>(self)) ||
        fn_710054aecc(reinterpret_cast<UnkEmmyAI2_b62a3*>(self)) ||
        fn_7100543b30(reinterpret_cast<UnkEmmyAIView*>(self))) {
        v = *reinterpret_cast<const base::math::Vector3*>(fn_7100572110(0));
    } else if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self))) {
        v = *reinterpret_cast<const base::math::Vector3*>(fn_7100572110(1));
    } else {
        // Keeps the zero point a block of its own.
        asm volatile("" ::: "memory");
        v = base::math::Vector3(0.0f, 0.0f, 0.0f);
    }
    const f32 scale = self->source->vf_0xd8()->scale;
    return UnkEmmyPoint4(v.x * scale, v.y * scale, v.z * scale);
}
