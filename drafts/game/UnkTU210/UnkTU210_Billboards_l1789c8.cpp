// Unit 210 (a GPU particle system's emitters): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, each particle with its own rotation, size, colour, alpha, texture pivot
// and texture scale, and one texture angle for the emitter. Names and layouts are placeholders.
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
struct UnkPerParticle_l1789c8 {
    T value;
    T* values;
    const T& Get(u32 i) const { return values ? values[i] : value; }
};

struct UnkColor_l1789c8 {
    u32 rgb[3];
};

struct UnkEmitter_l1789c8 {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    UnkPerParticle_l1789c8<CVector3D> rotation;  // 0xa0
    u8 pad_0xb8[0x10];
    UnkPerParticle_l1789c8<CVector3D> sizeA;  // 0xc8
    u8 pad_0xe0[0x10];
    UnkPerParticle_l1789c8<CVector3D> sizeB;  // 0xf0
    u8 pad_0x108[0x38];
    UnkPerParticle_l1789c8<UnkColor_l1789c8> color;  // 0x140
    u8 pad_0x158[0x10];
    UnkPerParticle_l1789c8<u32> alpha;  // 0x168
    u8 pad_0x178[0x10];
    UnkPerParticle_l1789c8<CVector2D> uvPivot;  // 0x188
    u8 pad_0x198[0x10];
    f32 angle;  // 0x1a8
    u8 pad_0x1ac[0x1c];
    UnkPerParticle_l1789c8<CVector2D> uvScale;  // 0x1c8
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
static_assert(__builtin_offsetof(UnkEmitter_l1789c8, sizeA) == 0xc8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1789c8, sizeB) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1789c8, color) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1789c8, alpha) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1789c8, uvPivot) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1789c8, angle) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1789c8, uvScale) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1789c8, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1789c8, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1789c8, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1789c8, field_0x43a) == 0x43a, "layout");

struct UnkVertex_l1789c8 {
    f32 pos[3];
    f32 uv[2];
    u32 color[4];
};

struct UnkQuad_l1789c8 {
    UnkVertex_l1789c8 v[4];
};

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

void fn_71001789c8(UnkEmitter_l1789c8* self, const base::math::Vector3& direction) {
    UnkQuad_l1789c8* quads = (UnkQuad_l1789c8*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    s32 flags = self->sizeFlags;
    f32 size_x = self->scaleX;
    f32 size_y = self->scaleY;
    base::math::Vector3 dir = direction;
    if (!self->field_0x43a) {
        dir = TransformDirectionByMatrix3x3(self->field_0x3f0, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }

    f32 angle = self->angle;
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 add_x = size_x * add;
    f32 add_y = size_y * add;
    f32 mul_x = size_x * mul;
    f32 mul_y = size_y * mul;
    // The four corners of the texture around its centre, turned by the angle.
    f32 cos_half = c * 0.5f;
    f32 sin_half = s * 0.5f;
    f32 sin_neg_half = s * -0.5f;
    f32 cos_neg_half = c * -0.5f;
    CVector2D uv0 = {cos_half - sin_half, sin_neg_half + cos_neg_half};
    CVector2D uv1 = {cos_neg_half - sin_half, sin_half + cos_neg_half};
    CVector2D uv2 = {cos_half - sin_neg_half, sin_neg_half + cos_half};
    CVector2D uv3 = {cos_neg_half - sin_neg_half, sin_half + cos_half};

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 particle = indices[i];
        UnkQuad_l1789c8& q = quads[i];

        const CVector3D& p = self->positions[particle];
        const CVector3D& a = self->sizeA.Get(particle);
        const CVector3D& b = self->sizeB.Get(particle);
        f32 width = add_x * (a.x + b.x) + mul_x * (a.x * b.x);
        f32 height = add_y * (a.y + b.y) + mul_y * (a.y * b.y);
        fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rotation.Get(particle), &side,
                      &fwd);
        f32 rx = width * fwd.x;
        f32 ry = width * fwd.y;
        f32 rz = width * fwd.z;
        f32 ux = height * side.x;
        f32 uy = height * side.y;
        f32 uz = height * side.z;

        for (u32 k = 0; k < 4; ++k) {
            q.v[k].pos[0] = p.x + rx * self->corners[k].x + ux * self->corners[k].y;
            q.v[k].pos[1] = p.y + ry * self->corners[k].x + uy * self->corners[k].y;
            q.v[k].pos[2] = p.z + rz * self->corners[k].x + uz * self->corners[k].y;
        }

        u32 color_particle = indices[i];
        const UnkColor_l1789c8& color = self->color.Get(color_particle);
        const u32& alpha = self->alpha.Get(color_particle);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = alpha;

        u32 uv_particle = indices[i];
        const CVector2D& pivot = self->uvPivot.Get(uv_particle);
        const CVector2D& scale = self->uvScale.Get(uv_particle);
        q.v[0].uv[0] = (uv0.x - pivot.x) * scale.x + 0.5f;
        q.v[0].uv[1] = (uv0.y - pivot.y) * scale.y + 0.5f;
        q.v[1].uv[0] = (uv1.x - pivot.x) * scale.x + 0.5f;
        q.v[1].uv[1] = (uv1.y - pivot.y) * scale.y + 0.5f;
        q.v[2].uv[0] = (uv2.x - pivot.x) * scale.x + 0.5f;
        q.v[2].uv[1] = (uv2.y - pivot.y) * scale.y + 0.5f;
        q.v[3].uv[0] = (uv3.x - pivot.x) * scale.x + 0.5f;
        q.v[3].uv[1] = (uv3.y - pivot.y) * scale.y + 0.5f;
    }
}
