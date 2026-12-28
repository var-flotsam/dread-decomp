// Unit 1159: when the level rises, places the object at a point tilted by a random angle and picks a
// random speed and its duration.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkTU1159Obj {
    u8 pad_0x0[0x28];
    s32 field_0x28;
    u8 pad_0x2c[0xc];
    f32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
    u8 pad_0x44[0x114];
    f32 field_0x158;
    f32 field_0x15c;
    f32 field_0x160;
    f32 field_0x164;
};

static inline f32 RandUnit() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

// The matrix turned by `angle` about z (the rotation applied first).
inline void RotateAboutZ(base::math::Matrix44* m, f32 angle) {
    base::math::CopyMatrix(m, fn_71000127c8(fn_7100078e54(0.0f, 0.0f, angle), *m));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710074547c(UnkTU1159Obj* self, const base::math::Vector3* pos, s32 level, f32 scale, f32 lo, f32 hi) {
    if (self->field_0x28 < level) {
        UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(*pos);
        f32 angle = RandUnit() * 0.7853982f + -0.3926991f;
        base::math::Matrix44& m = reinterpret_cast<base::math::Matrix44&>(xf);
        RotateAboutZ(&m, angle);
        self->field_0x158 = scale;
        self->field_0x15c = scale;
        self->field_0x28 = level;
        self->field_0x38 = m.m[3];
        self->field_0x3c = m.m[7];
        self->field_0x40 = m.m[11];
        f32 t = RandUnit();
        f32 speed = (hi - lo) * t + lo;
        self->field_0x160 = speed;
        self->field_0x164 = speed / (scale * -0.66f);
    }
}
