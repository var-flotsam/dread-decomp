// UnkTU227: cosine of half the larger of two extents times a scale (degrees).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "types.h"

struct UnkExtents_19fcf0 {
    u8 pad_0x0[0x84];
    f32 field_0x84;
    f32 field_0x88;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
f32 fn_710019fcf0(UnkExtents_19fcf0* obj, f32 scale) {
    f32 a = obj->field_0x84;
    f32 b = obj->field_0x88;
    f32 larger = a > b ? a : b;
    f32 degrees = larger * scale * 0.5f;
    return cosf(static_cast<f32>(static_cast<double>(degrees) * 3.141592653589793 / 180.0));
}
