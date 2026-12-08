// Unit 210 (a GPU particle system's emitters): writes one camera-facing quad of four vertices per live
// particle (position, rotated texture coordinates, color) into the current vertex buffer.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkVec2f_l184e20 {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l184e20 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T* At(u32 particle) const { return data ? &data[particle] : &value; }
};

struct UnkEmitter_l184e20 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l184e20<base::math::Vector3> position;    // 0x68
    UnkParticleAttr_l184e20<base::math::Vector3> field_0x90;
    UnkParticleAttr_l184e20<base::math::Vector3> size_a;      // 0xb8
    UnkParticleAttr_l184e20<base::math::Vector3> size_b;      // 0xe0
    u8 pad_0x108[0x28];
    UnkParticleAttr_l184e20<base::math::Vector3> color;       // 0x130
    UnkParticleAttr_l184e20<f32> alpha;                       // 0x158
    UnkParticleAttr_l184e20<UnkVec2f_l184e20> uv_offset;      // 0x178
    UnkParticleAttr_l184e20<f32> rotation;                    // 0x198
    UnkParticleAttr_l184e20<UnkVec2f_l184e20> uv_scale;       // 0x1b8
    u8 pad_0x1d8[0x170];
    s32 flags;                       // 0x348
    UnkVec2f_l184e20 corners[4];     // 0x34c
    u8 pad_0x36c[0x8];
    f32 scale_x;                     // 0x374
    f32 scale_y;                     // 0x378
    u8 pad_0x37c[0x14];
    u32 count;                       // 0x390
    u32* particles;                  // 0x398
    u8 pad_0x3a0[0x50];
    base::math::Matrix44 matrix;     // 0x3f0
    u8 pad_0x430[0xa];
    bool world_space;                // 0x43a
};
static_assert(__builtin_offsetof(UnkEmitter_l184e20, uv_scale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l184e20, flags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l184e20, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l184e20, matrix) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l184e20, world_space) == 0x43a, "layout");

struct UnkVertex_l184e20 {
    f32 x, y, z;
    f32 u, v;
    f32 r, g, b, a;
};

struct UnkQuad_l184e20 {
    UnkVertex_l184e20 v[4];
};

void fn_710016fa84(UnkEmitter_l184e20* self, const base::math::Vector3* dir, const base::math::Vector3* frame,
                   base::math::Vector3* up, base::math::Vector3* right);

void fn_7100184e20(UnkEmitter_l184e20* self, const base::math::Vector3& direction) {
    UnkQuad_l184e20* quads = static_cast<UnkQuad_l184e20*>(g_unk_716e34c3d0);
    base::math::Vector3 up(0.0f, 0.0f, 0.0f);
    base::math::Vector3 right(0.0f, 0.0f, 0.0f);
    base::math::Vector3 dir = direction;
    if (!self->world_space) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    fn_710016fa84(self, &dir, &self->field_0x90.value, &up, &right);

    s32 flags = self->flags;
    f32 add = flags & 2;
    f32 addX = self->scale_x * add;
    f32 addY = self->scale_y * add;
    f32 mul = flags & 1;
    f32 mulX = self->scale_x * mul;
    f32 mulY = self->scale_y * mul;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        UnkQuad_l184e20* quad = &quads[i];
        const u32* particles = self->particles;
        u32 particle = particles[i];
        const base::math::Vector3& pos = self->position.data[particle];
        const base::math::Vector3* a = self->size_a.At(particle);
        const base::math::Vector3* b = self->size_b.At(particle);
        f32 sy = addY * (a->y + b->y) + mulY * (a->y * b->y);
        f32 sx = addX * (a->x + b->x) + mulX * (a->x * b->x);

        f32 rx = right.x * sx;
        f32 ry = sx * right.y;
        f32 rz = sx * right.z;
        f32 ux = sy * up.x;
        f32 uy = sy * up.y;
        f32 uz = sy * up.z;
        for (int k = 0; k < 4; k++) {
            UnkVertex_l184e20& vtx = quad->v[k];
            vtx.x = pos.x + rx * self->corners[k].x + ux * self->corners[k].y;
            vtx.y = pos.y + ry * self->corners[k].x + uy * self->corners[k].y;
            vtx.z = pos.z + rz * self->corners[k].x + uz * self->corners[k].y;
        }

        const base::math::Vector3* rgb = self->color.At(particles[i]);
        const f32* alpha = self->alpha.At(particles[i]);
        quad->v[0].r = quad->v[1].r = quad->v[2].r = quad->v[3].r = rgb->x;
        quad->v[0].g = quad->v[1].g = quad->v[2].g = quad->v[3].g = rgb->y;
        quad->v[0].b = quad->v[1].b = quad->v[2].b = quad->v[3].b = rgb->z;
        quad->v[0].a = quad->v[1].a = quad->v[2].a = quad->v[3].a = *alpha;

        f32 angle = *self->rotation.At(particles[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 hs = s * 0.5f;
        f32 nhs = s * -0.5f;
        f32 hc = c * 0.5f;
        f32 nhc = c * -0.5f;
        const UnkVec2f_l184e20& off = self->uv_offset.value;
        const UnkVec2f_l184e20& scl = self->uv_scale.value;
        quad->v[0].u = (hc - hs - off.x) * scl.x + 0.5f;
        quad->v[0].v = (nhs + nhc - off.y) * scl.y + 0.5f;
        quad->v[1].u = (nhc - hs - off.x) * scl.x + 0.5f;
        quad->v[1].v = (hs + nhc - off.y) * scl.y + 0.5f;
        quad->v[2].u = (hc - nhs - off.x) * scl.x + 0.5f;
        quad->v[2].v = (nhs + hc - off.y) * scl.y + 0.5f;
        quad->v[3].u = (nhc - nhs - off.x) * scl.x + 0.5f;
        quad->v[3].v = (hs + hc - off.y) * scl.y + 0.5f;
    }
}
