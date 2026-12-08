// Unit 210 (a GPU particle system's emitters): writes four camera-facing vertices per live particle
// into the shared vertex buffer; this variant has one UV angle for all, and a per-particle colour,
// alpha, UV offset and UV scale. Names and layouts are placeholders.
#include <math.h>

#include <nn/util/util_MathTypes.h>

#include "base/math/CVector.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const base::math::CVector3D* up,
                   const base::math::CVector3D* rot, base::math::CVector3D* side,
                   base::math::CVector3D* fwd);

struct UnkVec2f_l178f94 {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l178f94 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkEmitter_l178f94 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l178f94<base::math::Vector3> position;          // 0x68
    UnkParticleAttr_l178f94<base::math::Vector3> rotation;          // 0x90
    UnkParticleAttr_l178f94<base::math::Vector3> size;              // 0xb8
    UnkParticleAttr_l178f94<base::math::Vector3> size_scale;        // 0xe0
    UnkParticleAttr_l178f94<base::math::Vector3> field_0x108;
    UnkParticleAttr_l178f94<base::math::Vector3> color;             // 0x130
    UnkParticleAttr_l178f94<f32> alpha;                  // 0x158
    UnkParticleAttr_l178f94<UnkVec2f_l178f94> uv_offset; // 0x178
    UnkParticleAttr_l178f94<f32> uv_angle;               // 0x198
    UnkParticleAttr_l178f94<UnkVec2f_l178f94> uv_scale;  // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 size_mode;  // 0x348: bit 0 multiplies the two sizes, bit 1 adds them
    UnkVec2f_l178f94 corners[4];  // 0x34c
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
static_assert(__builtin_offsetof(UnkEmitter_l178f94, uv_scale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l178f94, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l178f94, field_0x43a) == 0x43a, "layout");

struct UnkParticleVertex_l178f94 {
    nn::util::Float3 pos;
    nn::util::Float2 uv;
    nn::util::Float4 color;
};

struct UnkParticleQuad_l178f94 {
    UnkParticleVertex_l178f94 v[4];
};

void fn_7100178f94(UnkEmitter_l178f94* self, const base::math::Vector3& view) {
    UnkParticleQuad_l178f94* out = static_cast<UnkParticleQuad_l178f94*>(g_unk_716e34c3d0);
    base::math::Vector3 side(0.0f, 0.0f, 0.0f);
    base::math::Vector3 fwd(0.0f, 0.0f, 0.0f);
    base::math::Vector3 dir = view;
    if (!self->field_0x43a) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    fn_710016fa84(reinterpret_cast<UnkOwner_710016fa84*>(self),
                  reinterpret_cast<const base::math::CVector3D*>(&dir),
                  reinterpret_cast<const base::math::CVector3D*>(&self->rotation.value),
                  reinterpret_cast<base::math::CVector3D*>(&side),
                  reinterpret_cast<base::math::CVector3D*>(&fwd));

    // One UV angle for every particle: the rotated corners are the same for all.
    f32 angle = self->uv_angle.value;
    f32 size_x = self->size_x;
    f32 size_y = self->size_y;
    s32 mode = self->size_mode;
    f32 s = sinf(angle);
    f32 c = cosf(angle);

    f32 add = mode & 2;
    f32 mul = mode & 1;
    f32 cos_half = c * 0.5f;
    f32 sin_half = s * 0.5f;
    f32 sin_neg_half = s * -0.5f;
    f32 cos_neg_half = c * -0.5f;
    f32 u0 = cos_half - sin_half;
    f32 add_x = size_x * add;
    f32 add_y = size_y * add;
    f32 mul_x = size_x * mul;
    f32 mul_y = size_y * mul;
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
        UnkParticleVertex_l178f94* v = out[i].v;

        const base::math::Vector3& p = self->position.data[particle];
        const base::math::Vector3& a = self->size.Get(particle);
        const base::math::Vector3& b = self->size_scale.Get(particle);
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

        const base::math::Vector3& color = self->color.Get(indices[i]);
        const f32& alpha = self->alpha.Get(indices[i]);
        v[0].color.x = v[1].color.x = v[2].color.x = v[3].color.x = color.x;
        v[0].color.y = v[1].color.y = v[2].color.y = v[3].color.y = color.y;
        v[0].color.z = v[1].color.z = v[2].color.z = v[3].color.z = color.z;
        v[0].color.w = v[1].color.w = v[2].color.w = v[3].color.w = alpha;

        const UnkVec2f_l178f94& offset = self->uv_offset.Get(indices[i]);
        const UnkVec2f_l178f94& scale = self->uv_scale.Get(indices[i]);
        v[0].uv.x = (u0 - offset.x) * scale.x + 0.5f;
        v[0].uv.y = (v0 - offset.y) * scale.y + 0.5f;
        v[1].uv.x = (u1 - offset.x) * scale.x + 0.5f;
        v[1].uv.y = (v1 - offset.y) * scale.y + 0.5f;
        v[2].uv.x = (u2 - offset.x) * scale.x + 0.5f;
        v[2].uv.y = (v2 - offset.y) * scale.y + 0.5f;
        v[3].uv.x = (u3 - offset.x) * scale.x + 0.5f;
        v[3].uv.y = (v3 - offset.y) * scale.y + 0.5f;
    }
}
