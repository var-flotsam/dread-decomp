// Functions in the CBreakableTileGroupComponent unit (tools/tu_map.py).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflValue;
using base::reflection::refl_ArgValue;
using base::reflection::refl_EmptyValue;

struct UnkTileVector_b36 {
    u8 pad_0x0[0x4];
    f32 field_0x4;
    f32 field_0x8;
};

// The whole part of `v` (rounded toward zero), at least 0.
static inline f32 WholeNonNegative(f32 v) {
    f32 whole = v > 0.0f ? __builtin_floorf(v) : __builtin_ceilf(v);
    return __builtin_fmaxf(whole, 0.0f);
}

// A property setter: writes both components of the vector argument at +0x4 and +0x8, each cut to
// a whole number and raised to at least 0.
UnkReflValue fn_710075db78(void* data, void* object, base::reflection::FunctionArguments* args) {
    auto* target = static_cast<UnkTileVector_b36*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    const f32* v = refl_ArgValue<f32>(args->values);
    target->field_0x4 = WholeNonNegative(v[0]);
    target->field_0x8 = WholeNonNegative(v[1]);
    return refl_EmptyValue();
}
