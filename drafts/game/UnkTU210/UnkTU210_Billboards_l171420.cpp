// Unit 210 (a GPU particle system's emitters): writes four camera-facing vertices per live particle
// into the shared vertex buffer; this variant has one size for all particles (so the corner offsets
// are worked out once), a per-particle colour, alpha, UV offset, UV angle and UV scale. Names and
// layouts are placeholders.
#include <math.h>

#include <nn/util/util_MathTypes.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector3D;

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

struct UnkVec2f_l171420 {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l171420 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkEmitter_l171420 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l171420<CVector3D> position;     // 0x68
    UnkParticleAttr_l171420<CVector3D> rotation;     // 0x90
    UnkParticleAttr_l171420<CVector3D> size;         // 0xb8
    UnkParticleAttr_l171420<CVector3D> size_scale;   // 0xe0
    UnkParticleAttr_l171420<CVector3D> field_0x108;
    UnkParticleAttr_l171420<CVector3D> color;        // 0x130
    UnkParticleAttr_l171420<f32> alpha;                   // 0x158
    UnkParticleAttr_l171420<UnkVec2f_l171420> uv_offset;  // 0x178
    UnkParticleAttr_l171420<f32> uv_angle;                // 0x198
    UnkParticleAttr_l171420<UnkVec2f_l171420> uv_scale;   // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 size_mode;  // 0x348: bit 0 multiplies the two sizes, bit 1 adds them
    UnkVec2f_l171420 corners[4];  // 0x34c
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
static_assert(__builtin_offsetof(UnkEmitter_l171420, color) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171420, uv_scale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171420, size_mode) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171420, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171420, field_0x43a) == 0x43a, "layout");

struct UnkParticleVertex_l171420 {
    nn::util::Float3 pos;
    nn::util::Float2 uv;
    nn::util::Float4 color;
};

struct UnkParticleQuad_l171420 {
    UnkParticleVertex_l171420 v[4];
};

inline void SetPosition(UnkParticleVertex_l171420& v, const CVector3D& offset, const CVector3D& p) {
    v.pos.x = offset.x + p.x;
    v.pos.y = offset.y + p.y;
    v.pos.z = offset.z + p.z;
}

void fn_7100171420(UnkEmitter_l171420* self, const base::math::Vector3& view) {
    UnkParticleQuad_l171420* out = static_cast<UnkParticleQuad_l171420*>(g_unk_716e34c3d0);
    CVector3D side;
    side.x = 1.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 1.0f;
    fwd.z = 0.0f;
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
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rotation.value, &side, &fwd);

    // Every particle has the same size, so the corner offsets are the same for all.
    f32 add = mode & 2;
    f32 mul = mode & 1;
    const CVector3D& a = self->size.value;
    const CVector3D& b = self->size_scale.value;
    f32 sum_x = a.x + b.x;
    f32 sum_y = a.y + b.y;
    f32 prod_x = a.x * b.x;
    f32 prod_y = a.y * b.y;
    f32 add_x = size_x * add;
    f32 add_y = size_y * add;
    f32 mul_x = size_x * mul;
    f32 mul_y = size_y * mul;
    f32 w = add_x * sum_x + mul_x * prod_x;
    f32 h = add_y * sum_y + mul_y * prod_y;

    CVector3D across;
    across.x = fwd.x * w;
    across.y = w * fwd.y;
    across.z = w * fwd.z;
    CVector3D up;
    up.x = h * side.x;
    up.y = h * side.y;
    up.z = h * side.z;
    CVector3D offset0 = across * self->corners[0].x + up * self->corners[0].y;
    CVector3D offset1 = across * self->corners[1].x + up * self->corners[1].y;
    CVector3D offset2 = across * self->corners[2].x + up * self->corners[2].y;
    CVector3D offset3 = across * self->corners[3].x + up * self->corners[3].y;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        UnkParticleVertex_l171420* v = out[i].v;

        const CVector3D& p = self->position.data[indices[i]];
        SetPosition(v[0], offset0, p);
        SetPosition(v[1], offset1, p);
        SetPosition(v[2], offset2, p);
        SetPosition(v[3], offset3, p);

        const CVector3D& color = self->color.Get(indices[i]);
        const f32& alpha = self->alpha.Get(indices[i]);
        v[0].color.x = v[1].color.x = v[2].color.x = v[3].color.x = color.x;
        v[0].color.y = v[1].color.y = v[2].color.y = v[3].color.y = color.y;
        v[0].color.z = v[1].color.z = v[2].color.z = v[3].color.z = color.z;
        v[0].color.w = v[1].color.w = v[2].color.w = v[3].color.w = alpha;

        // The UV of each corner, rotated by the particle's angle about the texture's centre.
        const UnkVec2f_l171420& offset = self->uv_offset.Get(indices[i]);
        const UnkVec2f_l171420& scale = self->uv_scale.Get(indices[i]);
        f32 angle = self->uv_angle.Get(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 sin_half = s * 0.5f;
        f32 sin_neg_half = s * -0.5f;
        f32 cos_half = c * 0.5f;
        f32 cos_neg_half = c * -0.5f;
        v[0].uv.x = scale.x * (cos_half - sin_half - offset.x) + 0.5f;
        v[0].uv.y = (sin_neg_half + cos_neg_half - offset.y) * scale.y + 0.5f;
        v[1].uv.x = (cos_neg_half - sin_half - offset.x) * scale.x + 0.5f;
        v[1].uv.y = (sin_half + cos_neg_half - offset.y) * scale.y + 0.5f;
        v[2].uv.x = (cos_half - sin_neg_half - offset.x) * scale.x + 0.5f;
        v[2].uv.y = (sin_neg_half + cos_half - offset.y) * scale.y + 0.5f;
        v[3].uv.x = (cos_neg_half - sin_neg_half - offset.x) * scale.x + 0.5f;
        v[3].uv.y = (sin_half + cos_half - offset.y) * scale.y + 0.5f;
    }
}
