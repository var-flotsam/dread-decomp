// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, with a per-particle size, alpha, texture pivot and texture scale
// and one texture angle. Names and layouts are placeholders.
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
struct UnkPerParticle_l17afe0 {
    T value;
    T* values;
    const T& Get(u32 i) const { return values ? values[i] : value; }
};

struct UnkColor_l17afe0 {
    u32 rgb[3];
};

struct UnkEmitter_l17afe0 {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    UnkPerParticle_l17afe0<CVector3D> rotation;  // 0xa0
    u8 pad_0xb8[0x10];
    UnkPerParticle_l17afe0<CVector3D> sizeA;  // 0xc8
    u8 pad_0xe0[0x10];
    UnkPerParticle_l17afe0<CVector3D> sizeB;  // 0xf0
    u8 pad_0x108[0x38];
    UnkPerParticle_l17afe0<UnkColor_l17afe0> color;  // 0x140
    u8 pad_0x158[0x10];
    UnkPerParticle_l17afe0<u32> alpha;  // 0x168
    u8 pad_0x178[0x10];
    UnkPerParticle_l17afe0<CVector2D> uvPivot;  // 0x188
    u8 pad_0x198[0x10];
    UnkPerParticle_l17afe0<f32> angle;  // 0x1a8
    u8 pad_0x1b8[0x10];
    UnkPerParticle_l17afe0<CVector2D> uvScale;  // 0x1c8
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
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, rotation) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, sizeA) == 0xc8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, sizeB) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, color) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, alpha) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, uvPivot) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, angle) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, uvScale) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17afe0, field_0x43a) == 0x43a, "layout");

// One vertex of the GPU buffer, in the SDK's vector types.
struct UnkVertex_l17afe0 {
    nn::util::Float3 pos;
    nn::util::Float2 uv;
    u32 color[4];
};

struct UnkQuad_l17afe0 {
    UnkVertex_l17afe0 v[4];
};

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

void fn_710017afe0(UnkEmitter_l17afe0* self, const base::math::Vector3& dir) {
    UnkQuad_l17afe0* quads = (UnkQuad_l17afe0*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    base::math::Vector3 up = dir;
    if (!self->field_0x43a) {
        up = TransformDirectionByMatrix3x3(self->field_0x3f0, up);
        f32 inv = 1.0f / (sqrtf(up.x * up.x + up.y * up.y + up.z * up.z) + 0.0001f);
        up.x = up.x * inv;
        up.y = inv * up.y;
        up.z = inv * up.z;
    }
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&up, &self->rotation.value, &side, &fwd);

    // One texture angle for every particle: the turned corners are the same for all.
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
    f32 sin_half = s * 0.5f;
    f32 cos_half = c * 0.5f;
    f32 sin_neg_half = s * -0.5f;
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
        u32 particle = indices[i];
        UnkVertex_l17afe0* v = quads[i].v;

        const CVector3D& p = self->positions[particle];
        const CVector3D& a = self->sizeA.Get(particle);
        const CVector3D& b = self->sizeB.Get(particle);
        f32 fx = add_x * (a.x + b.x) + mul_x * (a.x * b.x);
        f32 fy = add_y * (a.y + b.y) + mul_y * (a.y * b.y);
        f32 rx = fwd.x * fx;
        f32 ry = fx * fwd.y;
        f32 rz = fx * fwd.z;
        f32 ux = fy * side.x;
        f32 uy = fy * side.y;
        f32 uz = fy * side.z;
        for (u32 k = 0; k < 4; ++k) {
            v[k].pos.x = p.x + rx * self->corners[k].x + ux * self->corners[k].y;
            v[k].pos.y = p.y + ry * self->corners[k].x + uy * self->corners[k].y;
            v[k].pos.z = p.z + rz * self->corners[k].x + uz * self->corners[k].y;
        }

        const u32& alpha = self->alpha.Get(indices[i]);
        v[0].color[0] = v[1].color[0] = v[2].color[0] = v[3].color[0] = self->color.value.rgb[0];
        v[0].color[1] = v[1].color[1] = v[2].color[1] = v[3].color[1] = self->color.value.rgb[1];
        v[0].color[2] = v[1].color[2] = v[2].color[2] = v[3].color[2] = self->color.value.rgb[2];
        v[0].color[3] = v[1].color[3] = v[2].color[3] = v[3].color[3] = alpha;

        const CVector2D& pivot = self->uvPivot.Get(indices[i]);
        const CVector2D& scale = self->uvScale.Get(indices[i]);
        v[0].uv.x = (u0 - pivot.x) * scale.x + 0.5f;
        v[0].uv.y = (v0 - pivot.y) * scale.y + 0.5f;
        v[1].uv.x = (u1 - pivot.x) * scale.x + 0.5f;
        v[1].uv.y = (v1 - pivot.y) * scale.y + 0.5f;
        v[2].uv.x = (u2 - pivot.x) * scale.x + 0.5f;
        v[2].uv.y = (v2 - pivot.y) * scale.y + 0.5f;
        v[3].uv.x = (u3 - pivot.x) * scale.x + 0.5f;
        v[3].uv.y = (v3 - pivot.y) * scale.y + 0.5f;
    }
}
