// Unit 210 (a GPU particle system's emitters): writes one camera-facing quad per live particle into the
// shared vertex buffer: corners from the particle's position and size, colour and alpha, rotated UVs
// (this variant scales every particle's UVs by the attribute's default). Names and layouts are placeholders.
#include <math.h>

#include "base/math/Vector3.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkVec2f_l17d4d4 {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l17d4d4 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkEmitter_l17d4d4 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l17d4d4<base::math::Vector3> position;    // 0x68
    UnkParticleAttr_l17d4d4<base::math::Vector3> velocity;    // 0x90
    UnkParticleAttr_l17d4d4<base::math::Vector3> size_a;      // 0xb8
    UnkParticleAttr_l17d4d4<base::math::Vector3> size_b;      // 0xe0
    u8 pad_0x108[0x130 - 0x108];
    UnkParticleAttr_l17d4d4<base::math::Vector3> color;       // 0x130
    UnkParticleAttr_l17d4d4<f32> alpha;                       // 0x158
    UnkParticleAttr_l17d4d4<UnkVec2f_l17d4d4> uv_offset;      // 0x178
    UnkParticleAttr_l17d4d4<f32> rotation;                    // 0x198
    UnkParticleAttr_l17d4d4<UnkVec2f_l17d4d4> uv_scale;       // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 size_flags;                 // 0x348
    UnkVec2f_l17d4d4 corners[4];    // 0x34c
    u8 pad_0x36c[0x374 - 0x36c];
    f32 width;   // 0x374
    f32 height;  // 0x378
    u8 pad_0x37c[0x390 - 0x37c];
    u32 count;     // 0x390
    u8 pad_0x394[4];
    u32* indices;  // 0x398
    u8 pad_0x3a0[0x3f0 - 0x3a0];
    base::math::Matrix44 frame;  // 0x3f0
    u8 pad_0x430[0x43a - 0x3f0 - sizeof(base::math::Matrix44)];
    bool local_space;  // 0x43a
};
static_assert(__builtin_offsetof(UnkEmitter_l17d4d4, uv_scale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17d4d4, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l17d4d4, local_space) == 0x43a, "layout");

struct UnkVertex_l17d4d4 {
    f32 x, y, z;
    f32 u, v;
    f32 r, g, b, a;
};

struct UnkQuad_l17d4d4 {
    UnkVertex_l17d4d4 v[4];
};

void fn_710016fa84(UnkEmitter_l17d4d4* self, const base::math::Vector3* dir, const base::math::Vector3* velocity,
                   base::math::Vector3* axis_a, base::math::Vector3* axis_b);

void fn_710017d4d4(UnkEmitter_l17d4d4* self, const base::math::Vector3& view) {
    UnkQuad_l17d4d4* out = static_cast<UnkQuad_l17d4d4*>(g_unk_716e34c3d0);
    base::math::Vector3 axis_a(1.0f, 0.0f, 0.0f);
    base::math::Vector3 axis_b(0.0f, 1.0f, 0.0f);
    base::math::Vector3 dir = view;
    if (!self->local_space) {
        dir = TransformDirectionByMatrix3x3(self->frame, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }

    f32 width = self->width;
    f32 height = self->height;
    s32 flags = self->size_flags;
    fn_710016fa84(self, &dir, &self->velocity.value, &axis_a, &axis_b);

    f32 ax = self->size_a.value.x;
    f32 ay = self->size_a.value.y;
    f32 angle = self->rotation.value;
    f32 bx = self->size_b.value.x;
    f32 by = self->size_b.value.y;
    f32 sum_scale = flags & 2;
    f32 product_scale = flags & 1;
    f32 w = width * sum_scale * (ax + bx) + width * product_scale * (ax * bx);
    f32 h = height * sum_scale * (ay + by) + height * product_scale * (ay * by);
    f32 wx = axis_b.x * w, wy = w * axis_b.y, wz = w * axis_b.z;
    f32 hx = h * axis_a.x, hy = h * axis_a.y, hz = h * axis_a.z;

    const UnkVec2f_l17d4d4* c = self->corners;
    f32 x0 = wx * c[0].x + hx * c[0].y, y0 = wy * c[0].x + hy * c[0].y, z0 = wz * c[0].x + hz * c[0].y;
    f32 x1 = wx * c[1].x + hx * c[1].y, y1 = wy * c[1].x + hy * c[1].y, z1 = wz * c[1].x + hz * c[1].y;
    f32 x2 = wx * c[2].x + hx * c[2].y, y2 = wy * c[2].x + hy * c[2].y, z2 = wz * c[2].x + hz * c[2].y;
    f32 x3 = wx * c[3].x + hx * c[3].y, y3 = wy * c[3].x + hy * c[3].y, z3 = wz * c[3].x + hz * c[3].y;

    f32 s = sinf(angle);
    f32 co = cosf(angle);

    f32 hs = s * 0.5f, hc = co * 0.5f, nhs = s * -0.5f, nhc = co * -0.5f;
    f32 u0 = hc - hs, v0 = nhs + nhc;
    f32 u1 = nhc - hs, v1 = hs + nhc;
    f32 u2 = hc - nhs, v2 = nhs + hc;
    f32 u3 = nhc - nhs, v3 = hs + hc;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        UnkQuad_l17d4d4* q = &out[i];

        const u32* indices = self->indices;
        u32 particle = indices[i];
        const base::math::Vector3& p = self->position.data[particle];
        q->v[0].x = x0 + p.x;
        q->v[0].y = y0 + p.y;
        q->v[0].z = z0 + p.z;
        q->v[1].x = x1 + p.x;
        q->v[1].y = y1 + p.y;
        q->v[1].z = z1 + p.z;
        q->v[2].x = x2 + p.x;
        q->v[2].y = y2 + p.y;
        q->v[2].z = z2 + p.z;
        q->v[3].x = x3 + p.x;
        q->v[3].y = y3 + p.y;
        q->v[3].z = z3 + p.z;

        particle = indices[i];
        const base::math::Vector3& rgb = self->color.Get(particle);
        const f32& alpha = self->alpha.Get(particle);
        q->v[0].r = q->v[1].r = q->v[2].r = q->v[3].r = rgb.x;
        q->v[0].g = q->v[1].g = q->v[2].g = q->v[3].g = rgb.y;
        q->v[0].b = q->v[1].b = q->v[2].b = q->v[3].b = rgb.z;
        q->v[0].a = q->v[1].a = q->v[2].a = q->v[3].a = alpha;

        particle = indices[i];
        const UnkVec2f_l17d4d4& off = self->uv_offset.Get(particle);
        const UnkVec2f_l17d4d4& scale = self->uv_scale.value;
        q->v[0].u = (u0 - off.x) * scale.x + 0.5f;
        q->v[0].v = (v0 - off.y) * scale.y + 0.5f;
        q->v[1].u = (u1 - off.x) * scale.x + 0.5f;
        q->v[1].v = (v1 - off.y) * scale.y + 0.5f;
        q->v[2].u = (u2 - off.x) * scale.x + 0.5f;
        q->v[2].v = (v2 - off.y) * scale.y + 0.5f;
        q->v[3].u = (u3 - off.x) * scale.x + 0.5f;
        q->v[3].v = (v3 - off.y) * scale.y + 0.5f;
    }
}
