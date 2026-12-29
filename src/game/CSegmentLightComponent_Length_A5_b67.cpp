// CSegmentLightComponent's unit: a reflected setter for the length of the vector at +0x30 of the light reached
// through the owner's +0x58 object (+0x138, +0x78): the unit direction (divided by its length plus 0.0001, as the
// getter fn_71008f49e4 in CSegmentLightComponent_Direction_A5_b66.cpp) times the argument; it marks the light dirty
// (+0x1b8) and updates the +0x138 object (fn_71001bdc3c). Answers the empty status {0, 0, 2, 1}.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU251.h"
#include "reflected/CSegmentLightComponent.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

static inline void* ArgPtr_A5_b67(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_71008f4cb8(void*, char* obj, UnkReflValue* const* args) {
    auto* target = static_cast<CSegmentLightComponent*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    f32 length = *static_cast<const f32*>(ArgPtr_A5_b67(&args[0][0]));
    char* a = reinterpret_cast<char*>(target->light);
    const f32* v = reinterpret_cast<const f32*>(*reinterpret_cast<char**>(*reinterpret_cast<char**>(a + 0x138) + 0x78) + 0x30);
    f32 inv = 1.0f / (sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]) + 0.0001f);
    f32 x = v[0] * inv;
    f32 y = v[1] * inv;
    f32 z = v[2] * inv;
    char* b = *reinterpret_cast<char**>(a + 0x138);
    char* light = *reinterpret_cast<char**>(b + 0x78);
    f32* dst = reinterpret_cast<f32*>(light + 0x30);
    dst[0] = length * x;
    dst[1] = length * y;
    dst[2] = length * z;
    *reinterpret_cast<u8*>(light + 0x1b8) = 1;
    fn_71001bdc3c(b);
    return base::reflection::refl_EmptyValue();
}
