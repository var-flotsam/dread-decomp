// Unit 210 (a GPU particle system's emitters): writes one quad of four vertices per live particle,
// facing one direction for the whole emitter, sized by each particle's two size attributes, with one
// texture angle and colour, and per-particle alpha and texture offset. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

// A vertex in the frame's GPU vertex buffer.
struct UnkVertex_l17ef58 {
    f32 pos[3];
    f32 uv[2];
    f32 color[4];
};
static_assert(sizeof(UnkVertex_l17ef58) == 0x24, "UnkVertex_l17ef58 layout");

// One particle's four vertices.
struct UnkQuad_l17ef58 {
    UnkVertex_l17ef58 v[4];
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l17ef58 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T* Get(u32 particle) const { return data ? &data[particle] : &value; }
};

struct UnkEmitter_l17ef58 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l17ef58<base::math::Vector3> position;  // 0x68
    UnkParticleAttr_l17ef58<CVector3D> rotation;  // 0x90
    UnkParticleAttr_l17ef58<base::math::Vector3> size_a;     // 0xb8
    UnkParticleAttr_l17ef58<base::math::Vector3> size_b;     // 0xe0
    u8 pad_0x108[0x28];
    UnkParticleAttr_l17ef58<base::math::Vector3> color;  // 0x130
    UnkParticleAttr_l17ef58<f32> alpha;       // 0x158
    UnkParticleAttr_l17ef58<CVector2D> uv_offset;  // 0x178
    UnkParticleAttr_l17ef58<f32> angle;  // 0x198
    u8 pad_0x1b8[0x10];
    f32 uv_scale[2];  // 0x1c8
    u8 pad_0x1d0[0x178];
    s32 flags;          // 0x348
    f32 corners[4][2];  // 0x34c: each corner's position along the two axes
    u8 pad_0x36c[0x8];
    f32 scale_x;  // 0x374
    f32 scale_y;  // 0x378
    u8 pad_0x37c[0x14];
    u32 count;     // 0x390
    u32* indices;  // 0x398
    u8 pad_0x3a0[0x50];
    base::math::Matrix44 matrix;  // 0x3f0
    u8 pad_0x430[0xa];
    bool world_space;  // 0x43a
};
static_assert(__builtin_offsetof(UnkEmitter_l17ef58, size_b) == 0xe0, "UnkEmitter_l17ef58 layout");
static_assert(__builtin_offsetof(UnkEmitter_l17ef58, alpha) == 0x158, "UnkEmitter_l17ef58 layout");
static_assert(__builtin_offsetof(UnkEmitter_l17ef58, angle) == 0x198, "UnkEmitter_l17ef58 layout");
static_assert(__builtin_offsetof(UnkEmitter_l17ef58, uv_scale) == 0x1c8, "UnkEmitter_l17ef58 layout");
static_assert(__builtin_offsetof(UnkEmitter_l17ef58, flags) == 0x348, "UnkEmitter_l17ef58 layout");
static_assert(__builtin_offsetof(UnkEmitter_l17ef58, count) == 0x390, "UnkEmitter_l17ef58 layout");
static_assert(__builtin_offsetof(UnkEmitter_l17ef58, matrix) == 0x3f0, "UnkEmitter_l17ef58 layout");
static_assert(__builtin_offsetof(UnkEmitter_l17ef58, world_space) == 0x43a, "UnkEmitter_l17ef58 layout");

void fn_710017ef58(UnkEmitter_l17ef58* self, const base::math::Vector3& view) {
    UnkQuad_l17ef58* quads = (UnkQuad_l17ef58*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    base::math::Vector3 dir = view;
    if (!self->world_space) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rotation.value, &side, &fwd);

    f32 angle = self->angle.value;
    f32 scale_x = self->scale_x;
    f32 scale_y = self->scale_y;
    s32 flags = self->flags;
    f32 s = sinf(angle);
    f32 c = cosf(angle);

    // Bit 1 scales the size by the sum of the two size attributes, bit 0 by their product.
    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 sin_half = s * 0.5f;
    f32 cos_half = c * 0.5f;
    f32 sin_neg_half = s * -0.5f;
    f32 cos_neg_half = c * -0.5f;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        UnkQuad_l17ef58& q = quads[i];
        u32 particle = indices[i];
        const base::math::Vector3* a = self->size_a.Get(particle);
        const base::math::Vector3* b = self->size_b.Get(particle);
        const base::math::Vector3& p = self->position.data[particle];
        f32 h = scale_y * add * (a->y + b->y) + scale_y * mul * (a->y * b->y);
        f32 w = scale_x * add * (a->x + b->x) + scale_x * mul * (a->x * b->x);
        f32 rx = fwd.x * w;
        f32 ry = w * fwd.y;
        f32 rz = w * fwd.z;
        f32 ux = h * side.x;
        f32 uy = h * side.y;
        f32 uz = h * side.z;

        for (u32 k = 0; k < 4; ++k) {
            q.v[k].pos[0] = p.x + rx * self->corners[k][0] + ux * self->corners[k][1];
            q.v[k].pos[1] = p.y + ry * self->corners[k][0] + uy * self->corners[k][1];
            q.v[k].pos[2] = p.z + rz * self->corners[k][0] + uz * self->corners[k][1];
        }

        const f32& alpha = *self->alpha.Get(indices[i]);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = self->color.value.x;
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = self->color.value.y;
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = self->color.value.z;
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = alpha;

        // The texture's corners, turned by the emitter's angle and moved by the particle's offset.
        const CVector2D* offset = self->uv_offset.Get(indices[i]);
        q.v[0].uv[0] = (cos_half - sin_half - offset->x) * self->uv_scale[0] + 0.5f;
        q.v[0].uv[1] = (sin_neg_half + cos_neg_half - offset->y) * self->uv_scale[1] + 0.5f;
        q.v[1].uv[0] = (cos_neg_half - sin_half - offset->x) * self->uv_scale[0] + 0.5f;
        q.v[1].uv[1] = (sin_half + cos_neg_half - offset->y) * self->uv_scale[1] + 0.5f;
        q.v[2].uv[0] = (cos_half - sin_neg_half - offset->x) * self->uv_scale[0] + 0.5f;
        q.v[2].uv[1] = (sin_neg_half + cos_half - offset->y) * self->uv_scale[1] + 0.5f;
        q.v[3].uv[0] = (cos_neg_half - sin_neg_half - offset->x) * self->uv_scale[0] + 0.5f;
        q.v[3].uv[1] = (sin_half + cos_half - offset->y) * self->uv_scale[1] + 0.5f;
    }
}
