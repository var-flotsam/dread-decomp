// Unit 307: the centre of a pool box, the midpoint of its paired f32 bounds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkTU307.h"
#include "types.h"

// The box's bounds as this unit stores them (the constructor fn_7100215dcc writes each axis's minimum and
// maximum side by side).
struct UnkPoolBoxBounds_l215ef4 {
    u8 pad_0x0[0x8];
    f32 field_0x8, field_0xc;
    f32 field_0x10, field_0x14;
    f32 field_0x18, field_0x1c;
};

static inline f32 Mid(f32 a, f32 b) { return (a + b) * 0.5f; }

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
base::math::Vector3 fn_7100215ef4(UnkPoolBox* box) {
    // This unit's view of the box: the shared header spells out only its virtual accessors.
    const UnkPoolBoxBounds_l215ef4* self = reinterpret_cast<const UnkPoolBoxBounds_l215ef4*>(box);
    f32 x = Mid(self->field_0x8, self->field_0xc);
    f32 y = Mid(self->field_0x10, self->field_0x14);
    f32 z = Mid(self->field_0x18, self->field_0x1c);
    return base::math::Vector3(x, y, z);
}
