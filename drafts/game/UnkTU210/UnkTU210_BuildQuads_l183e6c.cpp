// Unit 210 (a GPU particle system's emitters): writes one camera-facing quad per live particle into the
// shared vertex buffer (this variant sizes, rotates and scales the UVs of each particle on its own, and
// gives all of them the default colour). Names and layouts are placeholders.
#include <math.h>

#include "base/math/Vector3.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkVec2f_l183e6c {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l183e6c {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkEmitter_l183e6c {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l183e6c<base::math::Vector3> position;    // 0x68
    UnkParticleAttr_l183e6c<base::math::Vector3> velocity;    // 0x90
    UnkParticleAttr_l183e6c<base::math::Vector3> size_a;      // 0xb8
    UnkParticleAttr_l183e6c<base::math::Vector3> size_b;      // 0xe0
    u8 pad_0x108[0x130 - 0x108];
    UnkParticleAttr_l183e6c<base::math::Vector3> color;       // 0x130
    UnkParticleAttr_l183e6c<f32> alpha;                       // 0x158
    UnkParticleAttr_l183e6c<UnkVec2f_l183e6c> uv_offset;      // 0x178
    UnkParticleAttr_l183e6c<f32> rotation;                    // 0x198
    UnkParticleAttr_l183e6c<UnkVec2f_l183e6c> uv_scale;       // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 size_flags;                 // 0x348
    UnkVec2f_l183e6c corners[4];    // 0x34c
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
static_assert(__builtin_offsetof(UnkEmitter_l183e6c, uv_scale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l183e6c, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l183e6c, local_space) == 0x43a, "layout");

struct UnkVertex_l183e6c {
    f32 x, y, z;
    f32 u, v;
    f32 r, g, b, a;
};

struct UnkQuad_l183e6c {
    UnkVertex_l183e6c v[4];
};

void fn_710016fa84(UnkEmitter_l183e6c* self, const base::math::Vector3* dir, const base::math::Vector3* velocity,
                   base::math::Vector3* axis_a, base::math::Vector3* axis_b);

void fn_7100183e6c(UnkEmitter_l183e6c* self, const base::math::Vector3& view) {
    UnkQuad_l183e6c* out = static_cast<UnkQuad_l183e6c*>(g_unk_716e34c3d0);
    base::math::Vector3 axis_a(0.0f, 0.0f, 0.0f);
    base::math::Vector3 axis_b(0.0f, 0.0f, 0.0f);
    base::math::Vector3 dir = view;
    if (!self->local_space) {
        dir = TransformDirectionByMatrix3x3(self->frame, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    fn_710016fa84(self, &dir, &self->velocity.value, &axis_a, &axis_b);

    u32 count = self->count;
    s32 flags = self->size_flags;
    f32 width = self->width;
    f32 height = self->height;
    f32 sum_scale = flags & 2;
    f32 sum_w = width * sum_scale;
    f32 sum_h = height * sum_scale;
    f32 product_scale = flags & 1;
    f32 product_w = width * product_scale;
    f32 product_h = height * product_scale;
    for (u32 i = 0; i < count; ++i) {
        UnkQuad_l183e6c* q = &out[i];

        u32 particle = self->indices[i];
        const base::math::Vector3& a = self->size_a.Get(particle);
        const base::math::Vector3& b = self->size_b.Get(particle);
        const base::math::Vector3& p = self->position.data[particle];
        f32 w = sum_w * (a.x + b.x) + product_w * (a.x * b.x);
        f32 h = sum_h * (a.y + b.y) + product_h * (a.y * b.y);
        f32 wx = axis_b.x * w, wy = w * axis_b.y, wz = w * axis_b.z;
        f32 hx = h * axis_a.x, hy = h * axis_a.y, hz = h * axis_a.z;

        const UnkVec2f_l183e6c* c = self->corners;
        q->v[0].x = p.x + wx * c[0].x + hx * c[0].y;
        q->v[0].y = p.y + wy * c[0].x + hy * c[0].y;
        q->v[0].z = p.z + wz * c[0].x + hz * c[0].y;
        q->v[1].x = p.x + wx * c[1].x + hx * c[1].y;
        q->v[1].y = p.y + wy * c[1].x + hy * c[1].y;
        q->v[1].z = p.z + wz * c[1].x + hz * c[1].y;
        q->v[2].x = p.x + wx * c[2].x + hx * c[2].y;
        q->v[2].y = p.y + wy * c[2].x + hy * c[2].y;
        q->v[2].z = p.z + wz * c[2].x + hz * c[2].y;
        q->v[3].x = p.x + wx * c[3].x + hx * c[3].y;
        q->v[3].y = p.y + wy * c[3].x + hy * c[3].y;
        q->v[3].z = p.z + wz * c[3].x + hz * c[3].y;

        const base::math::Vector3& rgb = self->color.value;
        const f32& alpha = self->alpha.value;
        q->v[0].r = q->v[1].r = q->v[2].r = q->v[3].r = rgb.x;
        q->v[0].g = q->v[1].g = q->v[2].g = q->v[3].g = rgb.y;
        q->v[0].b = q->v[1].b = q->v[2].b = q->v[3].b = rgb.z;
        q->v[0].a = q->v[1].a = q->v[2].a = q->v[3].a = alpha;

        particle = self->indices[i];
        const UnkVec2f_l183e6c& off = self->uv_offset.value;
        const UnkVec2f_l183e6c& scale = self->uv_scale.Get(particle);
        f32 angle = self->rotation.Get(particle);
        f32 s = sinf(angle);
        f32 co = cosf(angle);
        f32 hs = s * 0.5f, hc = co * 0.5f, nhs = s * -0.5f, nhc = co * -0.5f;
        q->v[0].u = (hc - hs - off.x) * scale.x + 0.5f;
        q->v[0].v = (nhs + nhc - off.y) * scale.y + 0.5f;
        q->v[1].u = (nhc - hs - off.x) * scale.x + 0.5f;
        q->v[1].v = (hs + nhc - off.y) * scale.y + 0.5f;
        q->v[2].u = (hc - nhs - off.x) * scale.x + 0.5f;
        q->v[2].v = (nhs + hc - off.y) * scale.y + 0.5f;
        q->v[3].u = (nhc - nhs - off.x) * scale.x + 0.5f;
        q->v[3].v = (hs + hc - off.y) * scale.y + 0.5f;
    }
}
