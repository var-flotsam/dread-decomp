// Unit 210 (a GPU particle system's emitters): writes one camera-facing quad (four vertices) per live
// particle into the shared vertex buffer, with rotated texture coordinates, colour and per-particle alpha.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkVec2f_l18c4c8 {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l18c4c8 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T* At(u32 particle) const { return data ? &data[particle] : &value; }
};

struct UnkEmitter_l18c4c8 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l18c4c8<base::math::Vector3> position;  // 0x68
    UnkParticleAttr_l18c4c8<base::math::Vector3> field_0x90;
    UnkParticleAttr_l18c4c8<base::math::Vector3> field_0xb8;
    UnkParticleAttr_l18c4c8<base::math::Vector3> field_0xe0;
    UnkParticleAttr_l18c4c8<base::math::Vector3> field_0x108;
    UnkParticleAttr_l18c4c8<base::math::Vector3> color;  // 0x130
    UnkParticleAttr_l18c4c8<f32> alpha;                  // 0x158
    UnkParticleAttr_l18c4c8<UnkVec2f_l18c4c8> uv_offset;  // 0x178
    UnkParticleAttr_l18c4c8<f32> uv_angle;               // 0x198
    UnkParticleAttr_l18c4c8<UnkVec2f_l18c4c8> uv_scale;   // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 flags;                        // 0x348
    UnkVec2f_l18c4c8 corners[4];      // 0x34c
    u8 pad_0x36c[0x8];
    UnkVec2f_l18c4c8 size;            // 0x374
    u8 pad_0x37c[0x390 - 0x37c];
    u32 count;                        // 0x390
    u32* indices;                     // 0x398
    u8 pad_0x3a0[0x3f0 - 0x3a0];
    base::math::Matrix44 matrix;      // 0x3f0
    u8 pad_0x430[0xa];
    u8 world_space;                   // 0x43a
};
static_assert(__builtin_offsetof(UnkEmitter_l18c4c8, flags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l18c4c8, size) == 0x374, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l18c4c8, matrix) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l18c4c8, world_space) == 0x43a, "layout");

struct UnkVertex_l18c4c8 {
    base::math::Vector3 pos;
    f32 u, v;
    f32 r, g, b;
    f32 a;
};

struct UnkQuad_l18c4c8 {
    UnkVertex_l18c4c8 v[4];
};

void fn_710016fa84(UnkEmitter_l18c4c8* self, const base::math::Vector3* dir, const base::math::Vector3* v,
                   base::math::Vector3* up, base::math::Vector3* right);

void fn_710018c4c8(UnkEmitter_l18c4c8* self, const base::math::Vector3* direction) {
    base::math::Vector3 up(0.0f, 0.0f, 0.0f);
    base::math::Vector3 right(0.0f, 0.0f, 0.0f);
    UnkQuad_l18c4c8* quads = static_cast<UnkQuad_l18c4c8*>(g_unk_716e34c3d0);
    s32 flags = self->flags;
    f32 sizeX = self->size.x;
    f32 sizeY = self->size.y;
    base::math::Vector3 dir = *direction;

    if (!self->world_space) {
        base::math::Vector3 transformed = TransformDirectionByMatrix3x3(self->matrix, dir);
        dir = transformed;
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }

    f32 angle = self->uv_angle.value;
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    u32 count = self->count;
    if (count == 0)
        return;

    f32 hc = c * 0.5f;
    f32 nhs = s * -0.5f;
    f32 nhc = c * -0.5f;
    f32 hs = s * 0.5f;
    f32 offX = self->uv_offset.value.x;
    f32 scaleX = self->uv_scale.value.x;
    f32 offY = self->uv_offset.value.y;
    f32 scaleY = self->uv_scale.value.y;
    f32 u0 = scaleX * ((hc - hs) - offX) + 0.5f;
    f32 v0 = ((nhs + nhc) - offY) * scaleY + 0.5f;
    f32 u1 = scaleX * ((nhc - hs) - offX) + 0.5f;
    f32 v1 = ((hs + nhc) - offY) * scaleY + 0.5f;
    f32 u2 = scaleX * ((hc - nhs) - offX) + 0.5f;
    f32 v2 = ((nhs + hc) - offY) * scaleY + 0.5f;
    f32 u3 = scaleX * ((nhc - nhs) - offX) + 0.5f;
    f32 v3 = ((hs + hc) - offY) * scaleY + 0.5f;
    f32 sumX = sizeX * (f32)(flags & 2);
    f32 sumY = sizeY * (f32)(flags & 2);
    f32 prodX = sizeX * (f32)(flags & 1);
    f32 prodY = sizeY * (f32)(flags & 1);

    for (u32 i = 0, left = count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 particle = indices[i];
        const base::math::Vector3* a = self->field_0xb8.At(particle);
        const base::math::Vector3* b = self->field_0xe0.At(particle);
        f32 width = sumX * (a->x + b->x) + prodX * (a->x * b->x);
        f32 height = sumY * (a->y + b->y) + prodY * (a->y * b->y);
        const base::math::Vector3* positions = self->position.data;
        fn_710016fa84(self, &dir, self->field_0x90.At(particle), &up, &right);
        f32 rx = width * right.x;
        f32 ry = width * right.y;
        f32 rz = width * right.z;
        f32 ux = height * up.x;
        f32 uy = height * up.y;
        f32 uz = height * up.z;
        const base::math::Vector3& center = positions[particle];
        UnkQuad_l18c4c8& quad = quads[i];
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

        u32 current = indices[i];
        const base::math::Vector3* color = self->color.At(current);
        const f32* alpha = self->alpha.At(current);
        quad.v[0].r = quad.v[1].r = quad.v[2].r = quad.v[3].r = color->x;
        quad.v[0].g = quad.v[1].g = quad.v[2].g = quad.v[3].g = color->y;
        quad.v[0].b = quad.v[1].b = quad.v[2].b = quad.v[3].b = color->z;
        quad.v[0].u = u0;
        quad.v[0].v = v0;
        quad.v[1].u = u1;
        quad.v[1].v = v1;
        quad.v[2].u = u2;
        quad.v[2].v = v2;
        quad.v[3].u = u3;
        quad.v[3].v = v3;
        quad.v[0].a = quad.v[1].a = quad.v[2].a = quad.v[3].a = *alpha;
    }
}
