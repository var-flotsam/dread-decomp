// Engine unit 258 (graphics draw-pass handlers): draws the shared billboard primitive with one
// material. Binds the material's render item, then sets the world matrix, the two colours and, for a
// lit material, the light directions in the material's space.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkGfx258_b0247.h"
#include "game/UnkTU180.h"
#include "game/UnkTU181.h"
#include "game/UnkTU220.h"
#include "game/UnkTU230.h"
#include "game/UnkTU258.h"
#include "game/UnkTU259.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkBillboardGlobal_ovb0259;
extern UnkBillboardGlobal_ovb0259 g_unk_716e352530;
extern __attribute__((visibility("hidden"))) const base::math::Vector3 g_unk_7101a1e774;
extern __attribute__((visibility("hidden"))) const base::math::Vector3 g_unk_7101a1e780;
extern __attribute__((visibility("hidden"))) const base::math::CVector4D g_unk_7101a1e78c;

struct UnkPrimitiveDraw_l1c5f44 {
    u8 pad_0x0[0x20];
    UnkRenderItem_b0247* item;  // 0x20
    base::math::Matrix44 matrix;  // 0x28
    u8 pad_0x68[4];
    u32 unlit;  // 0x6c
    f32 alpha;  // 0x70
};

void fn_71001c5f44(UnkGfx258_b0247* self, UnkRenderEntry_b0247* entry) {
    UnkPrimitiveDraw_l1c5f44* draw = reinterpret_cast<UnkPrimitiveDraw_l1c5f44*>(entry->cmd);
    UnkRenderItem_b0247* item = draw->item;
    self->field_0x317ab28 = entry->field_0x30;
    if (self->field_0x317acc0 == item) {
        g_unk_716e554938++;
    } else if (self->field_0x318366b) {
        fn_71001d010c(reinterpret_cast<UnkGfx_l1d010c*>(self), reinterpret_cast<UnkDrawItem_l1d010c*>(item), false);
    }

    u64 location = 0;
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0x118, &location)) {
        base::math::Matrix44 matrix;
        base::math::CopyMatrix(&matrix, draw->matrix);
        fn_710007839c(&matrix);
        fn_710015e4b0(self->field_0x317af68, 1, location, 4, 1, &matrix, 1);
    }
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0x59, &location)) {
        const base::math::CVector4D* base = fn_710019a404(reinterpret_cast<UnkMaterial_dde21c*>(draw), 0);
        base::math::UnkVector4D color(base->x, base->y, base->z, draw->alpha);
        fn_710015e1f0(self->field_0x317af68, 1, location, 4, &color.x);
    }
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0x5a, &location)) {
        const base::math::CVector4D* color = fn_710019a404(reinterpret_cast<UnkMaterial_dde21c*>(draw), 1);
        fn_710015e1f0(self->field_0x317af68, 1, location, 4, &color->x);
    }

    if (draw->unlit == 0) {
        if (self->field_0x317a99c == 12) {
            if (fn_71001aa0b4(self->field_0x317af70, 1, 0x119, &location))
                fn_710015e1f0(self->field_0x317af68, 1, location, 4, &g_unk_7101a1e78c.x);
        }
        if (fn_71001aa0b4(self->field_0x317af70, 1, 0x5b, &location)) {
            base::math::CVector4D light;
            base::math::Vector3 dir = TransformDirectionByMatrix3x3(draw->matrix, g_unk_7101a1e774);
            f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
            dir.x = dir.x * inv;
            dir.y = inv * dir.y;
            dir.z = inv * dir.z;
            light.x = dir.x;
            light.y = dir.y;
            light.z = dir.z;
            light.w = 0.0f;
            fn_710015e1f0(self->field_0x317af68, 1, location, 4, &light.x);
        }
        if (fn_71001aa0b4(self->field_0x317af70, 1, 0xd2, &location)) {
            base::math::CVector4D light;
            base::math::Vector3 dir = TransformDirectionByMatrix3x3(draw->matrix, g_unk_7101a1e780);
            f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
            dir.x = dir.x * inv;
            dir.y = inv * dir.y;
            dir.z = inv * dir.z;
            light.x = dir.x;
            light.y = dir.y;
            light.z = dir.z;
            light.w = 0.0f;
            fn_710015e1f0(self->field_0x317af68, 1, location, 4, &light.x);
        }
    }
    fn_71001d03f8(self, &g_unk_716e352530, true, true);
}
