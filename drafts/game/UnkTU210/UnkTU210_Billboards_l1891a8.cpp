// Unit 210 (a GPU particle system's emitters): writes one camera-facing quad per live particle into
// the shared vertex buffer, for emitters with one size, texture angle and texture offset, and a
// per-particle colour, alpha and texture scale. Names and layouts are placeholders.
#include <math.h>
#include <nn/util/util_MathTypes.h>

#include "base/math/CVector.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const base::math::CVector3D* up,
                   const base::math::CVector3D* rot, base::math::CVector3D* side,
                   base::math::CVector3D* fwd);

struct UnkVec2f_l1891a8 {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l1891a8 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkEmitter_l1891a8 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l1891a8<base::math::Vector3> position;    // 0x68
    UnkParticleAttr_l1891a8<base::math::Vector3> rotation;    // 0x90
    UnkParticleAttr_l1891a8<base::math::Vector3> size;        // 0xb8
    UnkParticleAttr_l1891a8<base::math::Vector3> size_scale;  // 0xe0
    UnkParticleAttr_l1891a8<base::math::Vector3> field_0x108;
    UnkParticleAttr_l1891a8<base::math::Vector3> color;   // 0x130
    UnkParticleAttr_l1891a8<f32> alpha;                   // 0x158
    UnkParticleAttr_l1891a8<UnkVec2f_l1891a8> uv_offset;  // 0x178
    UnkParticleAttr_l1891a8<f32> uv_angle;                // 0x198
    UnkParticleAttr_l1891a8<UnkVec2f_l1891a8> uv_scale;   // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 size_mode;  // 0x348: bit 0 multiplies the two sizes, bit 1 adds them
    UnkVec2f_l1891a8 corners[4];  // 0x34c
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
static_assert(__builtin_offsetof(UnkEmitter_l1891a8, uv_scale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1891a8, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1891a8, field_0x43a) == 0x43a, "layout");

struct UnkParticleVertex_l1891a8 {
    nn::util::Float3 pos;
    nn::util::Float2 uv;
    nn::util::Float4 color;
};

struct UnkParticleQuad_l1891a8 {
    UnkParticleVertex_l1891a8 v[4];
};

inline base::math::Vector3 CornerOffset(const base::math::Vector3& across, const base::math::Vector3& up,
                                        const UnkVec2f_l1891a8& corner) {
    return base::math::Vector3(across.x * corner.x + up.x * corner.y, across.y * corner.x + up.y * corner.y,
                               across.z * corner.x + up.z * corner.y);
}

inline void SetPosition(UnkParticleVertex_l1891a8* v, const base::math::Vector3& offset,
                        const base::math::Vector3& p) {
    v->pos.x = offset.x + p.x;
    v->pos.y = offset.y + p.y;
    v->pos.z = offset.z + p.z;
}

void fn_71001891a8(UnkEmitter_l1891a8* self, const base::math::Vector3& view) {
    UnkParticleQuad_l1891a8* quads = static_cast<UnkParticleQuad_l1891a8*>(g_unk_716e34c3d0);
    base::math::Vector3 side(1.0f, 0.0f, 0.0f);
    base::math::Vector3 fwd(0.0f, 1.0f, 0.0f);
    base::math::Vector3 dir = view;
    if (!self->field_0x43a) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    f32 size_x = self->size_x;
    f32 size_y = self->size_y;
    s32 mode = self->size_mode;
    fn_710016fa84(reinterpret_cast<UnkOwner_710016fa84*>(self),
                  reinterpret_cast<const base::math::CVector3D*>(&dir),
                  reinterpret_cast<const base::math::CVector3D*>(&self->rotation.value),
                  reinterpret_cast<base::math::CVector3D*>(&side),
                  reinterpret_cast<base::math::CVector3D*>(&fwd));

    f32 angle = self->uv_angle.value;
    base::math::Vector3 a = self->size.value;
    base::math::Vector3 b = self->size_scale.value;
    f32 add = mode & 2;
    f32 mul = mode & 1;
    f32 add_x = size_x * add;
    f32 mul_x = size_x * mul;
    f32 add_y = size_y * add;
    f32 mul_y = size_y * mul;
    f32 w = add_x * (a.x + b.x) + mul_x * (a.x * b.x);
    f32 h = add_y * (a.y + b.y) + mul_y * (a.y * b.y);
    base::math::Vector3 across(fwd.x * w, w * fwd.y, w * fwd.z);
    base::math::Vector3 up(h * side.x, h * side.y, h * side.z);

    // Each corner's offset from the particle, the same for every particle.
    base::math::Vector3 off0 = CornerOffset(across, up, self->corners[0]);
    base::math::Vector3 off1 = CornerOffset(across, up, self->corners[1]);
    base::math::Vector3 off2 = CornerOffset(across, up, self->corners[2]);
    base::math::Vector3 off3 = CornerOffset(across, up, self->corners[3]);

    // The texture's corners, turned by the angle about its centre and moved by the offset.
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    f32 cos_neg_half = c * -0.5f;
    f32 cos_half = c * 0.5f;
    f32 sin_neg_half = s * -0.5f;
    f32 sin_half = s * 0.5f;
    const UnkVec2f_l1891a8& offset = self->uv_offset.value;
    f32 u0 = cos_half - sin_half - offset.x;
    f32 v0 = sin_neg_half + cos_neg_half - offset.y;
    f32 u1 = cos_neg_half - sin_half - offset.x;
    f32 v1 = sin_half + cos_neg_half - offset.y;
    f32 u2 = cos_half - sin_neg_half - offset.x;
    f32 v2 = sin_neg_half + cos_half - offset.y;
    f32 u3 = cos_neg_half - sin_neg_half - offset.x;
    f32 v3 = sin_half + cos_half - offset.y;

    UnkParticleQuad_l1891a8* quad = quads;
    for (u32 i = 0, left = self->count; left != 0; left--, i++, quad++) {
        const u32* indices = self->indices;
        UnkParticleVertex_l1891a8* v = quad->v;

        const base::math::Vector3& p = self->position.data[indices[i]];
        SetPosition(&v[0], off0, p);
        SetPosition(&v[1], off1, p);
        SetPosition(&v[2], off2, p);
        SetPosition(&v[3], off3, p);

        const base::math::Vector3& color = self->color.Get(indices[i]);
        const f32& alpha = self->alpha.Get(indices[i]);
        v[0].color.x = v[1].color.x = v[2].color.x = v[3].color.x = color.x;
        v[0].color.y = v[1].color.y = v[2].color.y = v[3].color.y = color.y;
        v[0].color.z = v[1].color.z = v[2].color.z = v[3].color.z = color.z;
        v[0].color.w = v[1].color.w = v[2].color.w = v[3].color.w = alpha;

        const UnkVec2f_l1891a8& scale = self->uv_scale.Get(indices[i]);
        v[0].uv.x = u0 * scale.x + 0.5f;
        v[0].uv.y = v0 * scale.y + 0.5f;
        v[1].uv.x = u1 * scale.x + 0.5f;
        v[1].uv.y = v1 * scale.y + 0.5f;
        v[2].uv.x = u2 * scale.x + 0.5f;
        v[2].uv.y = v2 * scale.y + 0.5f;
        v[3].uv.x = u3 * scale.x + 0.5f;
        v[3].uv.y = v3 * scale.y + 0.5f;
    }
}
