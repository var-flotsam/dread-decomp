// Unit 210 (a GPU particle system's emitters): writes four camera-facing vertices per live particle
// into the shared vertex buffer; this variant has a per-particle rotation, alpha and UV scale and one UV angle and offset.
// Names and layouts are placeholders.
#include <math.h>

#include <nn/util/util_MathTypes.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector3D;

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

struct UnkVec2f_l18a638 {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l18a638 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkEmitter_l18a638 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l18a638<base::math::Vector3> position;          // 0x68
    UnkParticleAttr_l18a638<CVector3D> rotation;                    // 0x90
    UnkParticleAttr_l18a638<base::math::Vector3> size;              // 0xb8
    UnkParticleAttr_l18a638<base::math::Vector3> size_scale;        // 0xe0
    UnkParticleAttr_l18a638<base::math::Vector3> field_0x108;
    UnkParticleAttr_l18a638<base::math::Vector3> color;             // 0x130
    UnkParticleAttr_l18a638<f32> alpha;                  // 0x158
    UnkParticleAttr_l18a638<UnkVec2f_l18a638> uv_offset; // 0x178
    UnkParticleAttr_l18a638<f32> uv_angle;               // 0x198
    UnkParticleAttr_l18a638<UnkVec2f_l18a638> uv_scale;  // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 size_mode;  // 0x348: bit 0 multiplies the two sizes, bit 1 adds them
    UnkVec2f_l18a638 corners[4];  // 0x34c
    u8 pad_0x36c[0x374 - 0x36c];
    f32 size_x;  // 0x374
    f32 size_y;  // 0x378
    u8 pad_0x37c[0x390 - 0x37c];
    u32 count;  // 0x390
    u8 pad_0x394[4];
    u32* indices;  // 0x398
    u8 pad_0x3a0[0x3f0 - 0x3a0];
    base::math::Matrix44 matrix;  // 0x3f0
    u8 pad_0x430[0xa];
    bool field_0x43a;
};
static_assert(__builtin_offsetof(UnkEmitter_l18a638, uv_scale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l18a638, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l18a638, field_0x43a) == 0x43a, "layout");

struct UnkParticleVertex_l18a638 {
    nn::util::Float3 pos;
    nn::util::Float2 uv;
    nn::util::Float4 color;
};

struct UnkParticleQuad_l18a638 {
    UnkParticleVertex_l18a638 v[4];
};

void fn_710018a638(UnkEmitter_l18a638* self, const base::math::Vector3& view) {
    UnkParticleQuad_l18a638* quads = static_cast<UnkParticleQuad_l18a638*>(g_unk_716e34c3d0);
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    s32 mode = self->size_mode;
    f32 size_x = self->size_x;
    f32 size_y = self->size_y;
    base::math::Vector3 dir = view;
    if (!self->field_0x43a) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    f32 angle = self->uv_angle.value;
    f32 s = sinf(angle);
    f32 c = cosf(angle);

    f32 add = mode & 2;
    f32 mul = mode & 1;
    f32 add_x = size_x * add;
    f32 add_y = size_y * add;
    f32 mul_x = size_x * mul;
    f32 mul_y = size_y * mul;

    // The UV of each corner, rotated by the emitter's UV angle about the texture's centre, as offsets
    // from the UV offset.
    f32 cos_half = c * 0.5f;
    f32 sin_half = s * 0.5f;
    f32 sin_neg_half = s * -0.5f;
    f32 cos_neg_half = c * -0.5f;
    const UnkVec2f_l18a638& offset = self->uv_offset.value;
    f32 u0 = cos_half - sin_half - offset.x;
    f32 v0 = sin_neg_half + cos_neg_half - offset.y;
    f32 u1 = cos_neg_half - sin_half - offset.x;
    f32 v1 = sin_half + cos_neg_half - offset.y;
    f32 u2 = cos_half - sin_neg_half - offset.x;
    f32 v2 = sin_neg_half + cos_half - offset.y;
    f32 u3 = cos_neg_half - sin_neg_half - offset.x;
    f32 v3 = sin_half + cos_half - offset.y;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 particle = indices[i];
        UnkParticleQuad_l18a638& q = quads[i];

        const base::math::Vector3& a = self->size.Get(particle);
        const base::math::Vector3& b = self->size_scale.Get(particle);
        const CVector3D& rot = self->rotation.Get(particle);
        f32 fx = add_x * (a.x + b.x) + mul_x * (a.x * b.x);
        f32 fy = add_y * (a.y + b.y) + mul_y * (a.y * b.y);
        const base::math::Vector3& p = self->position.data[particle];
        fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &rot, &side, &fwd);
        f32 rx = fx * fwd.x;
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

        const f32& alpha = self->alpha.Get(indices[i]);
        q.v[0].color.x = q.v[1].color.x = q.v[2].color.x = q.v[3].color.x = self->color.value.x;
        q.v[0].color.y = q.v[1].color.y = q.v[2].color.y = q.v[3].color.y = self->color.value.y;
        q.v[0].color.z = q.v[1].color.z = q.v[2].color.z = q.v[3].color.z = self->color.value.z;
        q.v[0].color.w = q.v[1].color.w = q.v[2].color.w = q.v[3].color.w = alpha;

        const UnkVec2f_l18a638& scale = self->uv_scale.Get(indices[i]);
        q.v[0].uv.x = u0 * scale.x + 0.5f;
        q.v[0].uv.y = v0 * scale.y + 0.5f;
        q.v[1].uv.x = u1 * scale.x + 0.5f;
        q.v[1].uv.y = v1 * scale.y + 0.5f;
        q.v[2].uv.x = u2 * scale.x + 0.5f;
        q.v[2].uv.y = v2 * scale.y + 0.5f;
        q.v[3].uv.x = u3 * scale.x + 0.5f;
        q.v[3].uv.y = v3 * scale.y + 0.5f;
    }
}
