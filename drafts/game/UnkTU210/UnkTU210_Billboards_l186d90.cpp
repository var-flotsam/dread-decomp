// Unit 210 (a GPU particle system's emitters): writes one camera-facing quad (four vertices) per live
// particle into the shared vertex buffer, with per-particle alpha and texture rotation.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkVec2f_l186d90 {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l186d90 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T* At(u32 particle) const { return data ? &data[particle] : &value; }
};

struct UnkEmitter_l186d90 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l186d90<base::math::Vector3> position;  // 0x68
    UnkParticleAttr_l186d90<base::math::Vector3> field_0x90;
    UnkParticleAttr_l186d90<base::math::Vector3> field_0xb8;
    UnkParticleAttr_l186d90<base::math::Vector3> field_0xe0;
    UnkParticleAttr_l186d90<base::math::Vector3> field_0x108;
    UnkParticleAttr_l186d90<base::math::Vector3> color;  // 0x130
    UnkParticleAttr_l186d90<f32> alpha;                  // 0x158
    UnkParticleAttr_l186d90<UnkVec2f_l186d90> uv_offset;  // 0x178
    UnkParticleAttr_l186d90<f32> uv_angle;               // 0x198
    UnkParticleAttr_l186d90<UnkVec2f_l186d90> uv_scale;   // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 flags;                        // 0x348
    UnkVec2f_l186d90 corners[4];      // 0x34c
    u8 pad_0x36c[0x8];
    UnkVec2f_l186d90 size;            // 0x374
    u8 pad_0x37c[0x390 - 0x37c];
    u32 count;                        // 0x390
    u32* indices;                     // 0x398
    u8 pad_0x3a0[0x3f0 - 0x3a0];
    base::math::Matrix44 matrix;      // 0x3f0
    u8 pad_0x430[0xa];
    u8 world_space;                   // 0x43a
};
static_assert(__builtin_offsetof(UnkEmitter_l186d90, flags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l186d90, size) == 0x374, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l186d90, matrix) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l186d90, world_space) == 0x43a, "layout");

struct UnkVertex_l186d90 {
    base::math::Vector3 pos;
    f32 u, v;
    f32 r, g, b;
    f32 a;
};

struct UnkQuad_l186d90 {
    UnkVertex_l186d90 v[4];
};

void fn_710016fa84(UnkEmitter_l186d90* self, const base::math::Vector3* dir, const base::math::Vector3* v,
                   base::math::Vector3* up, base::math::Vector3* right);

void fn_7100186d90(UnkEmitter_l186d90* self, const base::math::Vector3* direction) {
    base::math::Vector3 up(0.0f, 0.0f, 0.0f);
    base::math::Vector3 right(0.0f, 0.0f, 0.0f);
    UnkQuad_l186d90* quads = static_cast<UnkQuad_l186d90*>(g_unk_716e34c3d0);
    base::math::Vector3 dir = *direction;

    if (!self->world_space) {
        base::math::Vector3 transformed = TransformDirectionByMatrix3x3(self->matrix, dir);
        dir = transformed;
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }

    fn_710016fa84(self, &dir, &self->field_0x90.value, &up, &right);

    u32 count = self->count;
    if (count == 0)
        return;

    s32 flags = self->flags;
    f32 sizeX = self->size.x;
    f32 sizeY = self->size.y;
    f32 sumX = sizeX * (f32)(flags & 2);
    f32 sumY = sizeY * (f32)(flags & 2);
    f32 prodX = sizeX * (f32)(flags & 1);
    f32 prodY = sizeY * (f32)(flags & 1);

    for (u32 i = 0; i < count; i++) {
        const u32* indices = self->indices;
        u32 particle = indices[i];
        const base::math::Vector3* a = self->field_0xb8.At(particle);
        const base::math::Vector3* b = self->field_0xe0.At(particle);
        const base::math::Vector3& center = self->position.data[particle];
        f32 width = sumX * (a->x + b->x) + prodX * (a->x * b->x);
        f32 height = sumY * (a->y + b->y) + prodY * (a->y * b->y);
        f32 rx = right.x * width;
        f32 ry = width * right.y;
        f32 rz = width * right.z;
        f32 ux = height * up.x;
        f32 uy = height * up.y;
        f32 uz = height * up.z;
        UnkQuad_l186d90& quad = quads[i];
        quad.v[0].pos.x = center.x + rx * self->corners[0].x + ux * self->corners[0].y;
        quad.v[0].pos.y = center.y + ry * self->corners[0].x + uy * self->corners[0].y;
        quad.v[0].pos.z = center.z + rz * self->corners[0].x + uz * self->corners[0].y;
        quad.v[1].pos.x = center.x + rx * self->corners[1].x + ux * self->corners[1].y;
        quad.v[1].pos.y = center.y + ry * self->corners[1].x + uy * self->corners[1].y;
        quad.v[1].pos.z = center.z + rz * self->corners[1].x + uz * self->corners[1].y;
        quad.v[2].pos.x = center.x + rx * self->corners[2].x + ux * self->corners[2].y;
        quad.v[2].pos.y = center.y + ry * self->corners[2].x + uy * self->corners[2].y;
        quad.v[2].pos.z = center.z + rz * self->corners[2].x + uz * self->corners[2].y;
        quad.v[3].pos.x = center.x + rx * self->corners[3].x + ux * self->corners[3].y;
        quad.v[3].pos.y = center.y + ry * self->corners[3].x + uy * self->corners[3].y;
        quad.v[3].pos.z = center.z + rz * self->corners[3].x + uz * self->corners[3].y;

        const f32* alpha = self->alpha.At(indices[i]);
        quad.v[0].r = quad.v[1].r = quad.v[2].r = quad.v[3].r = self->color.value.x;
        quad.v[0].g = quad.v[1].g = quad.v[2].g = quad.v[3].g = self->color.value.y;
        quad.v[0].b = quad.v[1].b = quad.v[2].b = quad.v[3].b = self->color.value.z;
        quad.v[0].a = quad.v[1].a = quad.v[2].a = quad.v[3].a = *alpha;

        f32 angle = *self->uv_angle.At(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 hs = s * 0.5f;
        f32 nhs = s * -0.5f;
        f32 hc = c * 0.5f;
        f32 nhc = c * -0.5f;
        quad.v[0].u = (hc - hs - self->uv_offset.value.x) * self->uv_scale.value.x + 0.5f;
        quad.v[0].v = (nhs + nhc - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
        quad.v[1].u = (nhc - hs - self->uv_offset.value.x) * self->uv_scale.value.x + 0.5f;
        quad.v[1].v = (hs + nhc - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
        quad.v[2].u = (hc - nhs - self->uv_offset.value.x) * self->uv_scale.value.x + 0.5f;
        quad.v[2].v = (nhs + hc - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
        quad.v[3].u = (nhc - nhs - self->uv_offset.value.x) * self->uv_scale.value.x + 0.5f;
        quad.v[3].v = (hs + hc - self->uv_offset.value.y) * self->uv_scale.value.y + 0.5f;
    }
}
