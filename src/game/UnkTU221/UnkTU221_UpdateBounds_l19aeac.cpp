// Unit 221: refreshes a box's bounding radius and, when enabled, its eight corners moved by its matrix.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/Vector3.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkBox_l19aeac {
    u8 pad_0x0[0x14];
    u32 field_0x14;
    u8 pad_0x18[0x18];
    base::math::Vector3 field_0x30;
    base::math::Vector3 field_0x3c;
    base::math::Vector3 field_0x48;
    base::math::Vector3 field_0x54;
    f32 field_0x60;
    UnkMat4f field_0x64;
    base::math::Vector3 field_0xa4[8];
};

inline f32 Length_l19aeac(const base::math::Vector3& v) {
    f32 x = v.x;
    f32 y = v.y;
    f32 z = v.z;
    return sqrtf(x * x + y * y + z * z);
}

void fn_710019aeac(UnkBox_l19aeac* self) {
    base::math::Vector3 center = self->field_0x30;
    f32 length = Length_l19aeac(self->field_0x3c);
    self->field_0x48 = center;
    self->field_0x60 = length * 0.5f;
    if (!self->field_0x14)
        return;

    f32 x = self->field_0x54.x;
    f32 y = self->field_0x54.y;
    f32 z = self->field_0x54.z;
    base::math::Vector3 corners[8] = {
        base::math::Vector3(x, y, z),   base::math::Vector3(-x, y, z),
        base::math::Vector3(-x, y, -z), base::math::Vector3(x, y, -z),
        base::math::Vector3(x, -y, z),  base::math::Vector3(-x, -y, z),
        base::math::Vector3(-x, -y, -z), base::math::Vector3(x, -y, -z),
    };
    for (s32 i = 0; i < 8; i++) {
        self->field_0xa4[i] = corners[i];
        self->field_0xa4[i] = TransformPointByMatrixWithPerspectiveDivide(&self->field_0x64, &self->field_0xa4[i]);
    }
}
