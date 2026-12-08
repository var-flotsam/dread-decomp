// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, with a per-particle size, colour, alpha and texture pivot and one
// texture angle. Names and layouts are placeholders.
#include <math.h>
#include <nn/util/util_MathTypes.h>

#include "base/math/Matrix44.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A per-particle value, or one value for every particle when there is no array.
template <class T>
struct UnkPerParticle_l17cfac {
    T value;
    T* values;
    const T& Get(u32 i) const { return values ? values[i] : value; }
};

struct UnkColor_l17cfac {
    u32 rgb[3];
};

struct UnkEmitter_l17cfac {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    UnkPerParticle_l17cfac<CVector3D> rotation;  // 0xa0
    u8 pad_0xb8[0x10];
    UnkPerParticle_l17cfac<CVector3D> sizeA;  // 0xc8
    u8 pad_0xe0[0x10];
    UnkPerParticle_l17cfac<CVector3D> sizeB;  // 0xf0
    u8 pad_0x108[0x38];
    UnkPerParticle_l17cfac<UnkColor_l17cfac> color;  // 0x140
    u8 pad_0x158[0x10];
    UnkPerParticle_l17cfac<u32> alpha;  // 0x168
    u8 pad_0x178[0x10];
    UnkPerParticle_l17cfac<CVector2D> uvPivot;  // 0x188
    u8 pad_0x198[0x10];
    UnkPerParticle_l17cfac<f32> angle;  // 0x1a8
    u8 pad_0x1b8[0x10];
    CVector2D uvScale;  // 0x1c8
    u8 pad_0x1d0[0x178];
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
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, rotation) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, sizeA) == 0xc8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, sizeB) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, color) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, alpha) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, uvPivot) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, angle) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, uvScale) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17cfac, field_0x43a) == 0x43a, "layout");

// One vertex of the GPU buffer, in the SDK's vector types.
struct UnkVertex_l17cfac {
    nn::util::Float3 pos;
    nn::util::Float2 uv;
    u32 color[4];
};

struct UnkQuad_l17cfac {
    UnkVertex_l17cfac v[4];
};

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

void fn_710017cfac(UnkEmitter_l17cfac* self, const base::math::Vector3& direction) {
    UnkQuad_l17cfac* quads = (UnkQuad_l17cfac*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    base::math::Vector3 dir = direction;
    if (!self->field_0x43a) {
        dir = TransformDirectionByMatrix3x3(self->field_0x3f0, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rotation.value, &side, &fwd);

    f32 angle = self->angle.value;
    f32 scaleX = self->scaleX;
    f32 scaleY = self->scaleY;
    s32 flags = self->sizeFlags;
    f32 s = sinf(angle);
    f32 c = cosf(angle);

    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 add_x = scaleX * add;
    f32 add_y = scaleY * add;
    f32 mul_x = scaleX * mul;
    f32 mul_y = scaleY * mul;
    // The corners (+-0.5, +-0.5) of the unit square turned by the angle.
    f32 sin_half = s * 0.5f;
    f32 sin_neg_half = s * -0.5f;
    f32 cos_half = c * 0.5f;
    f32 cos_neg_half = c * -0.5f;
    f32 u0 = cos_half - sin_half;
    f32 v0 = sin_neg_half + cos_neg_half;
    f32 u1 = cos_neg_half - sin_half;
    f32 v1 = sin_half + cos_neg_half;
    f32 u2 = cos_half - sin_neg_half;
    f32 v2 = sin_neg_half + cos_half;
    f32 u3 = cos_neg_half - sin_neg_half;
    f32 v3 = sin_half + cos_half;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 index = indices[i];
        UnkQuad_l17cfac& q = quads[i];

        const CVector3D& a = self->sizeA.Get(index);
        const CVector3D& b = self->sizeB.Get(index);
        const CVector3D& p = self->positions[index];
        f32 fx = add_x * (a.x + b.x) + mul_x * (a.x * b.x);
        f32 fy = add_y * (a.y + b.y) + mul_y * (a.y * b.y);
        f32 rx = fwd.x * fx;
        f32 ry = fx * fwd.y;
        f32 rz = fx * fwd.z;
        f32 ux = fy * side.x;
        f32 uy = fy * side.y;
        f32 uz = fy * side.z;

        for (u32 k = 0; k < 4; ++k) {
            q.v[k].pos.x = p.x + rx * self->corners[k].x + ux * self->corners[k].y;
            q.v[k].pos.y = p.y + ry * self->corners[k].x + uy * self->corners[k].y;
            q.v[k].pos.z = p.z + rz * self->corners[k].x + uz * self->corners[k].y;
        }

        const UnkColor_l17cfac& color = self->color.Get(indices[i]);
        const u32& alpha = self->alpha.Get(indices[i]);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = alpha;

        const CVector2D& pivot = self->uvPivot.Get(indices[i]);
        q.v[0].uv.x = (u0 - pivot.x) * self->uvScale.x + 0.5f;
        q.v[0].uv.y = (v0 - pivot.y) * self->uvScale.y + 0.5f;
        q.v[1].uv.x = (u1 - pivot.x) * self->uvScale.x + 0.5f;
        q.v[1].uv.y = (v1 - pivot.y) * self->uvScale.y + 0.5f;
        q.v[2].uv.x = (u2 - pivot.x) * self->uvScale.x + 0.5f;
        q.v[2].uv.y = (v2 - pivot.y) * self->uvScale.y + 0.5f;
        q.v[3].uv.x = (u3 - pivot.x) * self->uvScale.x + 0.5f;
        q.v[3].uv.y = (v3 - pivot.y) * self->uvScale.y + 0.5f;
    }
}
