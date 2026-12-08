// Unit 210 (a GPU particle system's emitters): writes four camera-facing vertices per live particle
// into the shared vertex buffer; this variant has one size, colour and UV offset for all, and a
// per-particle UV scale and UV angle. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const base::math::CVector3D* up,
                   const base::math::CVector3D* rot, base::math::CVector3D* side,
                   base::math::CVector3D* fwd);

struct UnkVec2f_l1843a0 {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l1843a0 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkEmitter_l1843a0 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l1843a0<base::math::Vector3> position;    // 0x68
    UnkParticleAttr_l1843a0<base::math::Vector3> rotation;    // 0x90
    UnkParticleAttr_l1843a0<base::math::Vector3> size;        // 0xb8
    UnkParticleAttr_l1843a0<base::math::Vector3> size_scale;  // 0xe0
    UnkParticleAttr_l1843a0<base::math::Vector3> field_0x108;
    UnkParticleAttr_l1843a0<base::math::Vector3> color;   // 0x130
    UnkParticleAttr_l1843a0<f32> alpha;                   // 0x158
    UnkParticleAttr_l1843a0<UnkVec2f_l1843a0> uv_offset;  // 0x178
    UnkParticleAttr_l1843a0<f32> uv_angle;                // 0x198
    UnkParticleAttr_l1843a0<UnkVec2f_l1843a0> uv_scale;   // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 size_mode;                // 0x348: bit 0 multiplies the two sizes, bit 1 adds them
    UnkVec2f_l1843a0 corners[4];  // 0x34c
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
static_assert(__builtin_offsetof(UnkEmitter_l1843a0, uv_scale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1843a0, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1843a0, field_0x43a) == 0x43a, "layout");

struct UnkParticleVertex_l1843a0 {
    f32 x, y, z;
    f32 u, v;
    f32 r, g, b, a;
};

struct UnkParticleQuad_l1843a0 {
    UnkParticleVertex_l1843a0 v[4];
};

struct UnkVec3f_l1843a0 {
    f32 x, y, z;
};

inline UnkVec3f_l1843a0 operator*(const UnkVec3f_l1843a0& v, f32 s) {
    UnkVec3f_l1843a0 r = {v.x * s, v.y * s, v.z * s};
    return r;
}

inline UnkVec3f_l1843a0 operator+(const UnkVec3f_l1843a0& a, const UnkVec3f_l1843a0& b) {
    UnkVec3f_l1843a0 r = {a.x + b.x, a.y + b.y, a.z + b.z};
    return r;
}

void fn_71001843a0(UnkEmitter_l1843a0* self, const base::math::Vector3& view) {
    UnkParticleQuad_l1843a0* quads = static_cast<UnkParticleQuad_l1843a0*>(g_unk_716e34c3d0);
    base::math::Vector3 up(1.0f, 0.0f, 0.0f);
    base::math::Vector3 right(0.0f, 1.0f, 0.0f);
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
                  reinterpret_cast<base::math::CVector3D*>(&up),
                  reinterpret_cast<base::math::CVector3D*>(&right));

    // Every particle has the same size, so the corner offsets are the same for all.
    f32 add = mode & 2;
    f32 mul = mode & 1;
    const base::math::Vector3& a = self->size.value;
    const base::math::Vector3& b = self->size_scale.value;
    f32 sum_x = a.x + b.x;
    f32 sum_y = a.y + b.y;
    f32 prod_x = a.x * b.x;
    f32 prod_y = a.y * b.y;
    f32 add_x = size_x * add;
    f32 add_y = size_y * add;
    f32 mul_x = size_x * mul;
    f32 mul_y = size_y * mul;
    f32 added_x = add_x * sum_x;
    f32 added_y = add_y * sum_y;
    f32 multiplied_x = mul_x * prod_x;
    f32 multiplied_y = mul_y * prod_y;
    f32 fx = added_x + multiplied_x;
    f32 fy = added_y + multiplied_y;
    f32 rx = right.x * fx;
    f32 ry = fx * right.y;
    f32 rz = fx * right.z;
    f32 ux = fy * up.x;
    f32 uy = fy * up.y;
    f32 uz = fy * up.z;
    UnkVec3f_l1843a0 across = {rx, ry, rz};
    UnkVec3f_l1843a0 along = {ux, uy, uz};
    const UnkVec2f_l1843a0* corners = self->corners;
    UnkVec3f_l1843a0 o0 = across * corners[0].x + along * corners[0].y;
    UnkVec3f_l1843a0 o1 = across * corners[1].x + along * corners[1].y;
    UnkVec3f_l1843a0 o2 = across * corners[2].x + along * corners[2].y;
    UnkVec3f_l1843a0 o3 = across * corners[3].x + along * corners[3].y;
    f32 x0 = o0.x, y0 = o0.y, z0 = o0.z;
    f32 x1 = o1.x, y1 = o1.y, z1 = o1.z;
    f32 x2 = o2.x, y2 = o2.y, z2 = o2.z;
    f32 x3 = o3.x, y3 = o3.y, z3 = o3.z;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        UnkParticleQuad_l1843a0& q = quads[i];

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

        // The texture's corners, turned by the particle's angle about the texture's centre.
        const UnkVec2f_l1843a0& scale = self->uv_scale.Get(indices[i]);
        f32 angle = self->uv_angle.Get(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 sin_half = s * 0.5f;
        f32 sin_neg_half = s * -0.5f;
        f32 cos_half = c * 0.5f;
        f32 cos_neg_half = c * -0.5f;
        q.v[0].u = scale.x * (cos_half - sin_half - self->uv_offset.value.x) + 0.5f;
        q.v[0].v = (sin_neg_half + cos_neg_half - self->uv_offset.value.y) * scale.y + 0.5f;
        q.v[1].u = (cos_neg_half - sin_half - self->uv_offset.value.x) * scale.x + 0.5f;
        q.v[1].v = (sin_half + cos_neg_half - self->uv_offset.value.y) * scale.y + 0.5f;
        q.v[2].u = (cos_half - sin_neg_half - self->uv_offset.value.x) * scale.x + 0.5f;
        q.v[2].v = (sin_neg_half + cos_half - self->uv_offset.value.y) * scale.y + 0.5f;
        q.v[3].u = (cos_neg_half - sin_neg_half - self->uv_offset.value.x) * scale.x + 0.5f;
        q.v[3].v = (sin_half + cos_half - self->uv_offset.value.y) * scale.y + 0.5f;
    }
}
