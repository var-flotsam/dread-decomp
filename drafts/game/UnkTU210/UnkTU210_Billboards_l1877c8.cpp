// Unit 210 (a GPU particle system's emitters): writes four camera-facing vertices per live particle
// into the shared vertex buffer; this variant has a per-particle rotation and UV angle, and one colour
// and alpha for all. Names and layouts are placeholders.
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

struct UnkVec2f_l1877c8 {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l1877c8 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkEmitter_l1877c8 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l1877c8<base::math::Vector3> position;    // 0x68
    UnkParticleAttr_l1877c8<base::math::Vector3> rotation;    // 0x90
    UnkParticleAttr_l1877c8<base::math::Vector3> size;        // 0xb8
    UnkParticleAttr_l1877c8<base::math::Vector3> size_scale;  // 0xe0
    UnkParticleAttr_l1877c8<base::math::Vector3> field_0x108;
    UnkParticleAttr_l1877c8<base::math::Vector3> color;           // 0x130
    UnkParticleAttr_l1877c8<f32> alpha;                           // 0x158
    UnkParticleAttr_l1877c8<UnkVec2f_l1877c8> uv_offset;          // 0x178
    UnkParticleAttr_l1877c8<f32> uv_angle;                        // 0x198
    UnkParticleAttr_l1877c8<UnkVec2f_l1877c8> uv_scale;           // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 size_mode;                // 0x348: bit 0 multiplies the two sizes, bit 1 adds them
    UnkVec2f_l1877c8 corners[4];  // 0x34c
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
static_assert(__builtin_offsetof(UnkEmitter_l1877c8, uv_scale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1877c8, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1877c8, field_0x43a) == 0x43a, "layout");

struct UnkParticleVertex_l1877c8 {
    nn::util::Float3 pos;
    nn::util::Float2 uv;
    nn::util::Float4 color;
};

struct UnkParticleQuad_l1877c8 {
    UnkParticleVertex_l1877c8 v[4];
};

void fn_71001877c8(UnkEmitter_l1877c8* self, const base::math::Vector3& view) {
    UnkParticleQuad_l1877c8* quads = static_cast<UnkParticleQuad_l1877c8*>(g_unk_716e34c3d0);
    base::math::Vector3 side(0.0f, 0.0f, 0.0f);
    base::math::Vector3 fwd(0.0f, 0.0f, 0.0f);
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

    f32 add = mode & 2;
    f32 mul = mode & 1;
    f32 add_x = size_x * add;
    f32 add_y = size_y * add;
    f32 mul_x = size_x * mul;
    f32 mul_y = size_y * mul;
    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 particle = indices[i];
        UnkParticleQuad_l1877c8& q = quads[i];

        const base::math::Vector3& a = self->size.Get(particle);
        const base::math::Vector3& b = self->size_scale.Get(particle);
        f32 h = add_y * (a.y + b.y) + mul_y * (a.y * b.y);
        f32 w = add_x * (a.x + b.x) + mul_x * (a.x * b.x);
        const base::math::Vector3& p = self->position.data[particle];
        // The particle's own rotation gives its billboard axes.
        fn_710016fa84(reinterpret_cast<UnkOwner_710016fa84*>(self),
                      reinterpret_cast<const base::math::CVector3D*>(&dir),
                      reinterpret_cast<const base::math::CVector3D*>(&self->rotation.Get(particle)),
                      reinterpret_cast<base::math::CVector3D*>(&side),
                      reinterpret_cast<base::math::CVector3D*>(&fwd));
        f32 ax = w * fwd.x;
        f32 ay = w * fwd.y;
        f32 az = w * fwd.z;
        f32 ux = h * side.x;
        f32 uy = h * side.y;
        f32 uz = h * side.z;

        for (u32 k = 0; k < 4; ++k) {
            q.v[k].pos.x = p.x + ax * self->corners[k].x + ux * self->corners[k].y;
            q.v[k].pos.y = p.y + ay * self->corners[k].x + uy * self->corners[k].y;
            q.v[k].pos.z = p.z + az * self->corners[k].x + uz * self->corners[k].y;
        }

        q.v[0].color.x = q.v[1].color.x = q.v[2].color.x = q.v[3].color.x = self->color.value.x;
        q.v[0].color.y = q.v[1].color.y = q.v[2].color.y = q.v[3].color.y = self->color.value.y;
        q.v[0].color.z = q.v[1].color.z = q.v[2].color.z = q.v[3].color.z = self->color.value.z;
        q.v[0].color.w = q.v[1].color.w = q.v[2].color.w = q.v[3].color.w = self->alpha.value;

        // The UV of each corner, rotated by the particle's angle about the texture's centre.
        f32 angle = self->uv_angle.Get(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 sin_half = s * 0.5f;
        f32 sin_neg_half = s * -0.5f;
        f32 cos_half = c * 0.5f;
        f32 cos_neg_half = c * -0.5f;
        q.v[0].uv.x = self->uv_scale.value.x * (cos_half - sin_half - self->uv_offset.value.x) + 0.5f;
        q.v[0].uv.y = (sin_neg_half + cos_neg_half - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
        q.v[1].uv.x = (cos_neg_half - sin_half - self->uv_offset.value.x) * self->uv_scale.value.x + 0.5f;
        q.v[1].uv.y = (sin_half + cos_neg_half - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
        q.v[2].uv.x = (cos_half - sin_neg_half - self->uv_offset.value.x) * self->uv_scale.value.x + 0.5f;
        q.v[2].uv.y = (sin_neg_half + cos_half - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
        q.v[3].uv.x = (cos_neg_half - sin_neg_half - self->uv_offset.value.x) * self->uv_scale.value.x + 0.5f;
        q.v[3].uv.y = (sin_half + cos_half - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
    }
}
