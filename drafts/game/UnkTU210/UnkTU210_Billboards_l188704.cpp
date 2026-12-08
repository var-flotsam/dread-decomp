// A unit with no known name (unit 210): writes one quad per live particle of an emitter into the frame's
// vertex buffer, each particle with its own rotation, size, colour, alpha and texture scale, and one
// texture angle and pivot for the whole emitter. Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A per-particle value, or one value for every particle when there is no array.
template <class T>
struct UnkPerParticle_l188704 {
    T value;
    T* values;
    const T& Get(u32 i) const { return values ? values[i] : value; }
};

struct UnkColor_l188704 {
    u32 rgb[3];
};

struct UnkEmitter_l188704 {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    UnkPerParticle_l188704<CVector3D> rotation;  // 0xa0
    u8 pad_0xb8[0x10];
    UnkPerParticle_l188704<CVector3D> sizeA;  // 0xc8
    u8 pad_0xe0[0x10];
    UnkPerParticle_l188704<CVector3D> sizeB;  // 0xf0
    u8 pad_0x108[0x38];
    UnkPerParticle_l188704<UnkColor_l188704> color;  // 0x140
    u8 pad_0x158[0x10];
    UnkPerParticle_l188704<u32> alpha;  // 0x168
    u8 pad_0x178[0x10];
    CVector2D uvPivot;  // 0x188
    u8 pad_0x190[0x18];
    f32 angle;  // 0x1a8
    u8 pad_0x1ac[0x1c];
    UnkPerParticle_l188704<CVector2D> uvScale;  // 0x1c8
    u8 pad_0x1d8[0x170];
    s32 sizeFlags;  // 0x348
    CVector2D corners[4];  // 0x34c
    u8 pad_0x36c[8];
    f32 scaleX;  // 0x374
    f32 scaleY;  // 0x378
    u8 pad_0x37c[0x14];
    u32 count;  // 0x390
    u32* indices;  // 0x398
    u8 pad_0x3a0[0x50];
    base::math::Matrix44 field_0x3f0;
    u8 pad_0x430[0xa];
    bool field_0x43a;
};
static_assert(__builtin_offsetof(UnkEmitter_l188704, rotation) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188704, sizeA) == 0xc8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188704, sizeB) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188704, color) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188704, alpha) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188704, uvPivot) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188704, angle) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188704, uvScale) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188704, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188704, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188704, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188704, field_0x43a) == 0x43a, "layout");

struct UnkVertex_l188704 {
    f32 pos[3];
    f32 uv[2];
    u32 color[4];
};

struct UnkQuad_l188704 {
    UnkVertex_l188704 v[4];
};

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

void fn_7100188704(UnkEmitter_l188704* self, const base::math::Vector3& direction) {
    UnkQuad_l188704* quads = (UnkQuad_l188704*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    s32 flags = self->sizeFlags;
    f32 scaleX = self->scaleX;
    f32 scaleY = self->scaleY;
    base::math::Vector3 dir = direction;
    if (!self->field_0x43a) {
        dir = TransformDirectionByMatrix3x3(self->field_0x3f0, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }

    // The corners of the unit square turned by the texture angle, taken from the pivot.
    f32 angle = self->angle;
    f32 s = sinf(angle);
    f32 c = cosf(angle);

    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 add_x = scaleX * add;
    f32 add_y = scaleY * add;
    f32 mul_x = scaleX * mul;
    f32 mul_y = scaleY * mul;
    f32 sin_half = s * 0.5f;
    f32 sin_neg_half = s * -0.5f;
    f32 cos_half = c * 0.5f;
    f32 cos_neg_half = c * -0.5f;
    const CVector2D& pivot = self->uvPivot;
    f32 u0 = cos_half - sin_half - pivot.x;
    f32 v0 = sin_neg_half + cos_neg_half - pivot.y;
    f32 u1 = cos_neg_half - sin_half - pivot.x;
    f32 v1 = sin_half + cos_neg_half - pivot.y;
    f32 u2 = cos_half - sin_neg_half - pivot.x;
    f32 v2 = sin_neg_half + cos_half - pivot.y;
    f32 u3 = cos_neg_half - sin_neg_half - pivot.x;
    f32 v3 = sin_half + cos_half - pivot.y;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 index = indices[i];
        UnkQuad_l188704& q = quads[i];

        const CVector3D& a = self->sizeA.Get(index);
        const CVector3D& b = self->sizeB.Get(index);
        const CVector3D& p = self->positions[index];
        f32 fx = add_x * (a.x + b.x) + mul_x * (a.x * b.x);
        f32 fy = add_y * (a.y + b.y) + mul_y * (a.y * b.y);
        fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rotation.Get(index),
                      &side, &fwd);
        f32 rx = fx * fwd.x;
        f32 ry = fx * fwd.y;
        f32 rz = fx * fwd.z;
        f32 ux = fy * side.x;
        f32 uy = fy * side.y;
        f32 uz = fy * side.z;

        for (u32 k = 0; k < 4; ++k) {
            q.v[k].pos[0] = p.x + rx * self->corners[k].x + ux * self->corners[k].y;
            q.v[k].pos[1] = p.y + ry * self->corners[k].x + uy * self->corners[k].y;
            q.v[k].pos[2] = p.z + rz * self->corners[k].x + uz * self->corners[k].y;
        }

        const UnkColor_l188704& color = self->color.Get(indices[i]);
        const u32& alpha = self->alpha.Get(indices[i]);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = alpha;

        const CVector2D& scale = self->uvScale.Get(indices[i]);
        q.v[0].uv[0] = u0 * scale.x + 0.5f;
        q.v[0].uv[1] = v0 * scale.y + 0.5f;
        q.v[1].uv[0] = u1 * scale.x + 0.5f;
        q.v[1].uv[1] = v1 * scale.y + 0.5f;
        q.v[2].uv[0] = u2 * scale.x + 0.5f;
        q.v[2].uv[1] = v2 * scale.y + 0.5f;
        q.v[3].uv[0] = u3 * scale.x + 0.5f;
        q.v[3].uv[1] = v3 * scale.y + 0.5f;
    }
}
