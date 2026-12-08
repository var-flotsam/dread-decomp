// Unit 210 (a GPU particle system's emitters): writes one camera-facing quad per live particle into the
// shared vertex buffer: corner positions, the particle's colour, and rotated texture coordinates.
// Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

#include <math.h>

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l179fd0 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkVec2f_l179fd0 {
    f32 x, y;
};

struct UnkEmitter_l179fd0 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l179fd0<base::math::Vector3> position;    // 0x68
    UnkParticleAttr_l179fd0<base::math::Vector3> field_0x90;  // 0x90
    UnkParticleAttr_l179fd0<base::math::Vector3> field_0xb8;
    UnkParticleAttr_l179fd0<base::math::Vector3> field_0xe0;
    u8 pad_0x108[0x28];
    UnkParticleAttr_l179fd0<base::math::Vector3> color;  // 0x130
    UnkParticleAttr_l179fd0<f32> alpha;                  // 0x158
    UnkParticleAttr_l179fd0<UnkVec2f_l179fd0> field_0x178;
    UnkParticleAttr_l179fd0<f32> rotation;  // 0x198
    UnkParticleAttr_l179fd0<UnkVec2f_l179fd0> field_0x1b8;
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 flags;                     // 0x348
    UnkVec2f_l179fd0 corners[4];   // 0x34c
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
static_assert(__builtin_offsetof(UnkEmitter_l179fd0, color) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l179fd0, field_0x1b8) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l179fd0, flags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l179fd0, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l179fd0, matrix) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l179fd0, direction_is_local) == 0x43a, "layout");

struct UnkVertex_l179fd0 {
    f32 x, y, z;
    f32 u, v;
    f32 r, g, b, a;
};

struct UnkQuad_l179fd0 {
    UnkVertex_l179fd0 v[4];
};

void fn_710016fa84(UnkEmitter_l179fd0* self, const base::math::Vector3& dir, const base::math::Vector3& ref,
                   base::math::Vector3& up, base::math::Vector3& right);

void fn_7100179fd0(UnkEmitter_l179fd0* self, const base::math::Vector3& direction) {
    UnkQuad_l179fd0* quads = static_cast<UnkQuad_l179fd0*>(g_unk_716e34c3d0);
    base::math::Vector3 up(0.0f, 0.0f, 0.0f);
    base::math::Vector3 right(0.0f, 0.0f, 0.0f);
    base::math::Vector3 dir = direction;
    if (!self->direction_is_local) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    fn_710016fa84(self, dir, self->field_0x90.value, up, right);

    f32 angle = self->rotation.value;
    f32 size_x = self->size_x;
    f32 size_y = self->size_y;
    s32 flags = self->flags;
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    u32 count = self->count;
    if (count == 0)
        return;

    f32 add = flags & 2;
    f32 mul = flags & 1;
    // The texture's corners, turned by the particle rotation angle.
    f32 cos_half = c * 0.5f;
    f32 sin_half = s * 0.5f;
    f32 sin_neg_half = s * -0.5f;
    f32 cos_neg_half = c * -0.5f;
    f32 v0 = sin_neg_half + cos_neg_half;
    f32 u0 = cos_half - sin_half;
    f32 v1 = sin_half + cos_neg_half;
    f32 u2 = cos_half - sin_neg_half;
    f32 v2 = sin_neg_half + cos_half;
    f32 u3 = cos_neg_half - sin_neg_half;
    f32 v3 = sin_half + cos_half;
    f32 u1 = cos_neg_half - sin_half;
    for (u32 i = 0, left = count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        const u32& particle = indices[i];
        UnkQuad_l179fd0& q = quads[i];

        const base::math::Vector3& p = self->position.data[particle];
        const base::math::Vector3& a = self->field_0xb8.Get(particle);
        const base::math::Vector3& b = self->field_0xe0.Get(particle);
        f32 fy = size_y * add * (a.y + b.y) + size_y * mul * (a.y * b.y);
        f32 fx = size_x * add * (a.x + b.x) + size_x * mul * (a.x * b.x);
        f32 rx = right.x * fx;
        f32 ry = fx * right.y;
        f32 rz = fx * right.z;
        f32 ux = fy * up.x;
        f32 uy = fy * up.y;
        f32 uz = fy * up.z;

        for (u32 k = 0; k < 4; ++k) {
            q.v[k].x = p.x + rx * self->corners[k].x + ux * self->corners[k].y;
            q.v[k].y = p.y + ry * self->corners[k].x + uy * self->corners[k].y;
            q.v[k].z = p.z + rz * self->corners[k].x + uz * self->corners[k].y;
        }

        const base::math::Vector3& color = self->color.Get(particle);
        q.v[0].r = q.v[1].r = q.v[2].r = q.v[3].r = color.x;
        q.v[0].g = q.v[1].g = q.v[2].g = q.v[3].g = color.y;
        q.v[0].b = q.v[1].b = q.v[2].b = q.v[3].b = color.z;
        q.v[0].a = q.v[1].a = q.v[2].a = q.v[3].a = self->alpha.value;

        const UnkVec2f_l179fd0& offset = self->field_0x178.Get(particle);
        const UnkVec2f_l179fd0& scale = self->field_0x1b8.Get(particle);
        q.v[0].u = (u0 - offset.x) * scale.x + 0.5f;
        q.v[0].v = (v0 - offset.y) * scale.y + 0.5f;
        q.v[1].u = (u1 - offset.x) * scale.x + 0.5f;
        q.v[1].v = (v1 - offset.y) * scale.y + 0.5f;
        q.v[2].u = (u2 - offset.x) * scale.x + 0.5f;
        q.v[2].v = (v2 - offset.y) * scale.y + 0.5f;
        q.v[3].u = (u3 - offset.x) * scale.x + 0.5f;
        q.v[3].v = (v3 - offset.y) * scale.y + 0.5f;
    }
}
