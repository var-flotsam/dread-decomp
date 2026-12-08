// Unit 210 of tools/tu_map.py: particle emitters. Builds one textured quad (four vertices) per live
// particle into the shared vertex buffer, facing along a direction, with per-particle texture angles
// and offsets. Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkOwner_710016fa84;

void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

// One vertex of a particle quad: position, texture coordinate and colour.
struct UnkVertex_l1784c8 {
    f32 pos[3];
    f32 uv[2];
    u32 color[4];  // colour bits, copied as they are
};
static_assert(sizeof(UnkVertex_l1784c8) == 0x24, "UnkVertex_l1784c8 layout");

struct UnkQuad_l1784c8 {
    UnkVertex_l1784c8 v[4];
};

struct UnkEmitter_l1784c8 {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    CVector3D rot;  // 0xa0
    u8 pad_0xac[0x1c];
    f32 field_0xc8;
    f32 field_0xcc;
    u8 pad_0xd0[0x20];
    f32 field_0xf0;
    f32 field_0xf4;
    u8 pad_0xf8[0x48];
    u32 r, g, b;  // 0x140
    u8 pad_0x14c[0x1c];
    u32 a;  // 0x168
    u8 pad_0x16c[0x1c];
    CVector2D uvOffset;    // 0x188
    CVector2D* uvOffsets;  // 0x190, per particle when set
    u8 pad_0x198[0x10];
    f32 angle;    // 0x1a8
    u8 pad_0x1ac[0x4];
    f32* angles;  // 0x1b0, per particle when set
    u8 pad_0x1b8[0x10];
    CVector2D uvScale;  // 0x1c8
    u8 pad_0x1d0[0x178];
    s32 flags;               // 0x348
    CVector2D corners[4];    // 0x34c
    u8 pad_0x36c[0x8];
    f32 width;   // 0x374
    f32 height;  // 0x378
    u8 pad_0x37c[0x14];
    u32 count;     // 0x390
    u32* indices;  // 0x398
    u8 pad_0x3a0[0x50];
    base::math::Matrix44 field_0x3f0;
    u8 pad_0x430[0xa];
    bool field_0x43a;
};
static_assert(__builtin_offsetof(UnkEmitter_l1784c8, flags) == 0x348, "flags");
static_assert(__builtin_offsetof(UnkEmitter_l1784c8, count) == 0x390, "count");
static_assert(__builtin_offsetof(UnkEmitter_l1784c8, field_0x43a) == 0x43a, "field_0x43a");

void fn_71001784c8(UnkEmitter_l1784c8* self, const base::math::Vector3* direction) {
    UnkQuad_l1784c8* quads = (UnkQuad_l1784c8*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 1.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 1.0f;
    fwd.z = 0.0f;
    base::math::Vector3 dir = *direction;
    if (!self->field_0x43a) {
        dir = TransformDirectionByMatrix3x3(self->field_0x3f0, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    f32 width = self->width;
    f32 height = self->height;
    s32 flags = self->flags;
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rot, &side, &fwd);

    // Bit 1 scales the size by the sum of the two factors, bit 0 by their product.
    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 sum_x = self->field_0xc8 + self->field_0xf0;
    f32 sum_y = self->field_0xcc + self->field_0xf4;
    f32 prod_x = self->field_0xc8 * self->field_0xf0;
    f32 prod_y = self->field_0xcc * self->field_0xf4;
    f32 width_add = width * add;
    f32 height_add = height * add;
    f32 width_mul = width * mul;
    f32 height_mul = height * mul;
    f32 w = width_add * sum_x + width_mul * prod_x;
    f32 h = height_add * sum_y + height_mul * prod_y;
    CVector3D up = fwd * w;
    CVector3D right = side * h;
    CVector3D c0 = up * self->corners[0].x + right * self->corners[0].y;
    CVector3D c1 = up * self->corners[1].x + right * self->corners[1].y;
    CVector3D c2 = up * self->corners[2].x + right * self->corners[2].y;
    CVector3D c3 = up * self->corners[3].x + right * self->corners[3].y;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        UnkQuad_l1784c8& q = quads[i];
        const CVector3D& p = self->positions[indices[i]];
        q.v[0].pos[0] = c0.x + p.x;
        q.v[0].pos[1] = c0.y + p.y;
        q.v[0].pos[2] = c0.z + p.z;
        q.v[1].pos[0] = c1.x + p.x;
        q.v[1].pos[1] = c1.y + p.y;
        q.v[1].pos[2] = c1.z + p.z;
        q.v[2].pos[0] = c2.x + p.x;
        q.v[2].pos[1] = c2.y + p.y;
        q.v[2].pos[2] = c2.z + p.z;
        q.v[3].pos[0] = c3.x + p.x;
        q.v[3].pos[1] = c3.y + p.y;
        q.v[3].pos[2] = c3.z + p.z;
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = self->r;
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = self->g;
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = self->b;
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = self->a;

        u32 index = indices[i];
        const CVector2D* offset = self->uvOffsets ? &self->uvOffsets[index] : &self->uvOffset;
        const f32* angle = self->angles ? &self->angles[index] : &self->angle;
        f32 a = *angle;
        f32 s = sinf(a);
        f32 c = cosf(a);
        // The texture square's corners turned by the angle (v runs the other way).
        f32 sin_half = s * 0.5f;
        f32 sin_neg_half = s * -0.5f;
        f32 cos_half = c * 0.5f;
        f32 cos_neg_half = c * -0.5f;
        q.v[0].uv[0] = self->uvScale.x * (cos_half - sin_half - offset->x) + 0.5f;
        q.v[0].uv[1] = (sin_neg_half + cos_neg_half - offset->y) * self->uvScale.y + 0.5f;
        q.v[1].uv[0] = (cos_neg_half - sin_half - offset->x) * self->uvScale.x + 0.5f;
        q.v[1].uv[1] = (sin_half + cos_neg_half - offset->y) * self->uvScale.y + 0.5f;
        q.v[2].uv[0] = (cos_half - sin_neg_half - offset->x) * self->uvScale.x + 0.5f;
        q.v[2].uv[1] = (sin_neg_half + cos_half - offset->y) * self->uvScale.y + 0.5f;
        q.v[3].uv[0] = (cos_neg_half - sin_neg_half - offset->x) * self->uvScale.x + 0.5f;
        q.v[3].uv[1] = (sin_half + cos_half - offset->y) * self->uvScale.y + 0.5f;
    }
}
