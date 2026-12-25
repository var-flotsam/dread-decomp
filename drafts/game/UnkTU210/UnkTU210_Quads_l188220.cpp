// A unit with no known name (unit 210): writes one camera-facing quad per live particle into the frame's
// vertex buffer, every quad the emitter's size and colour, its texture turned by the particle's angle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector3D;

struct UnkOwner_710016fa84;

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l188220 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkVec2f_l188220 {
    f32 x, y;
};

struct UnkEmitter_l188220 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l188220<base::math::Vector3> position;    // 0x68
    UnkParticleAttr_l188220<base::math::Vector3> field_0x90;  // 0x90
    UnkParticleAttr_l188220<base::math::Vector3> field_0xb8;
    UnkParticleAttr_l188220<base::math::Vector3> field_0xe0;
    u8 pad_0x108[0x28];
    UnkParticleAttr_l188220<base::math::Vector3> color;   // 0x130
    UnkParticleAttr_l188220<f32> alpha;                   // 0x158
    UnkParticleAttr_l188220<UnkVec2f_l188220> uv_offset;  // 0x178
    UnkParticleAttr_l188220<f32> rotation;                // 0x198
    UnkParticleAttr_l188220<UnkVec2f_l188220> uv_scale;   // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 flags;                    // 0x348
    UnkVec2f_l188220 corners[4];  // 0x34c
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
    bool direction_is_local;  // 0x43a
};
static_assert(__builtin_offsetof(UnkEmitter_l188220, color) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188220, uv_scale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188220, flags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188220, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188220, matrix) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l188220, direction_is_local) == 0x43a, "layout");

struct UnkVertex_l188220 {
    f32 x, y, z;
    f32 u, v;
    f32 r, g, b, a;
};

struct UnkQuad_l188220 {
    UnkVertex_l188220 v[4];
};

void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

void fn_7100188220(UnkEmitter_l188220* self, const base::math::Vector3* direction) {
    UnkQuad_l188220* quads = static_cast<UnkQuad_l188220*>(g_unk_716e34c3d0);
    CVector3D up;
    up.x = 1.0f;
    up.y = 0.0f;
    up.z = 0.0f;
    CVector3D right;
    right.x = 0.0f;
    right.y = 1.0f;
    right.z = 0.0f;
    base::math::Vector3 dir = *direction;
    if (!self->direction_is_local) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    f32 size_x = self->size_x;
    f32 size_y = self->size_y;
    s32 flags = self->flags;
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir,
                  (const CVector3D*)&self->field_0x90.value, &up, &right);

    u32 left = self->count;
    if (left == 0)
        return;

    // Every quad has the same corners about its particle: work them out once.
    f32 add = flags & 2;
    f32 add_x = size_x * add;
    f32 add_y = size_y * add;
    f32 mul = flags & 1;
    f32 mul_x = size_x * mul;
    f32 mul_y = size_y * mul;
    const base::math::Vector3& a = self->field_0xb8.value;
    const base::math::Vector3& b = self->field_0xe0.value;
    f32 fy = add_y * (a.y + b.y) + mul_y * (a.y * b.y);
    f32 fx = add_x * (a.x + b.x) + mul_x * (a.x * b.x);
    f32 rx = right.x * fx;
    f32 ry = fx * right.y;
    f32 rz = fx * right.z;
    f32 ux = fy * up.x;
    f32 uy = fy * up.y;
    f32 uz = fy * up.z;
    const UnkVec2f_l188220* corners = self->corners;
    f32 x0 = rx * corners[0].x + ux * corners[0].y;
    f32 y0 = ry * corners[0].x + uy * corners[0].y;
    f32 z0 = rz * corners[0].x + uz * corners[0].y;
    f32 x1 = rx * corners[1].x + ux * corners[1].y;
    f32 y1 = ry * corners[1].x + uy * corners[1].y;
    f32 z1 = rz * corners[1].x + uz * corners[1].y;
    f32 x2 = rx * corners[2].x + ux * corners[2].y;
    f32 y2 = ry * corners[2].x + uy * corners[2].y;
    f32 z2 = rz * corners[2].x + uz * corners[2].y;
    f32 x3 = rx * corners[3].x + ux * corners[3].y;
    f32 y3 = ry * corners[3].x + uy * corners[3].y;
    f32 z3 = rz * corners[3].x + uz * corners[3].y;

    for (u32 i = 0; left != 0; left--, i++) {
        const u32* indices = self->indices;
        UnkQuad_l188220& q = quads[i];

        const base::math::Vector3& p = self->position.data[indices[i]];
        q.v[0].x = x0 + p.x;
        q.v[0].y = y0 + p.y;
        q.v[0].z = z0 + p.z;
        q.v[1].x = x1 + p.x;
        q.v[1].y = y1 + p.y;
        q.v[1].z = z1 + p.z;
        q.v[2].x = x2 + p.x;
        q.v[2].y = y2 + p.y;
        q.v[2].z = z2 + p.z;
        q.v[3].x = x3 + p.x;
        q.v[3].y = y3 + p.y;
        q.v[3].z = z3 + p.z;

        q.v[0].r = q.v[1].r = q.v[2].r = q.v[3].r = self->color.value.x;
        q.v[0].g = q.v[1].g = q.v[2].g = q.v[3].g = self->color.value.y;
        q.v[0].b = q.v[1].b = q.v[2].b = q.v[3].b = self->color.value.z;
        q.v[0].a = q.v[1].a = q.v[2].a = q.v[3].a = self->alpha.value;

        // The texture's corners, turned by the particle's rotation angle.
        f32 angle = self->rotation.Get(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 sin_half = s * 0.5f;
        f32 sin_neg_half = s * -0.5f;
        f32 cos_half = c * 0.5f;
        f32 cos_neg_half = c * -0.5f;
        q.v[0].u = self->uv_scale.value.x * (cos_half - sin_half - self->uv_offset.value.x) + 0.5f;
        q.v[0].v = (sin_neg_half + cos_neg_half - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
        q.v[1].u = (cos_neg_half - sin_half - self->uv_offset.value.x) * self->uv_scale.value.x + 0.5f;
        q.v[1].v = (sin_half + cos_neg_half - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
        q.v[2].u = (cos_half - sin_neg_half - self->uv_offset.value.x) * self->uv_scale.value.x + 0.5f;
        q.v[2].v = (sin_neg_half + cos_half - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
        q.v[3].u = (cos_neg_half - sin_neg_half - self->uv_offset.value.x) * self->uv_scale.value.x + 0.5f;
        q.v[3].v = (sin_half + cos_half - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
    }
}
