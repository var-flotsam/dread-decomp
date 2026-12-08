// Unit 210 (a GPU particle system's emitters): writes one quad of four vertices per live particle,
// facing one direction for the whole emitter, sized by each particle's two size attributes, with one
// texture angle and per-particle colour, alpha and texture scale. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

struct UnkColor_l188c98 {
    u32 rgb[3];
};

// A vertex in the frame's GPU vertex buffer.
struct UnkVertex_l188c98 {
    f32 pos[3];
    f32 uv[2];
    u32 color[4];
};
static_assert(sizeof(UnkVertex_l188c98) == 0x24, "UnkVertex_l188c98 layout");

struct UnkQuad_l188c98 {
    UnkVertex_l188c98 v[4];
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l188c98 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkEmitter_l188c98 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l188c98<base::math::Vector3> position;  // 0x68
    UnkParticleAttr_l188c98<CVector3D> rotation;            // 0x90
    UnkParticleAttr_l188c98<base::math::Vector3> size_a;    // 0xb8
    UnkParticleAttr_l188c98<base::math::Vector3> size_b;    // 0xe0
    u8 pad_0x108[0x28];
    UnkParticleAttr_l188c98<UnkColor_l188c98> color;  // 0x130
    UnkParticleAttr_l188c98<u32> alpha;               // 0x158
    u8 pad_0x178[0x10];
    f32 uv_offset[2];  // 0x188
    u8 pad_0x190[0x8];
    UnkParticleAttr_l188c98<f32> angle;           // 0x198
    UnkParticleAttr_l188c98<CVector2D> uv_scale;  // 0x1b8
    u8 pad_0x1d8[0x170];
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
static_assert(__builtin_offsetof(UnkEmitter_l188c98, size_b) == 0xe0, "UnkEmitter_l188c98 layout");
static_assert(__builtin_offsetof(UnkEmitter_l188c98, color) == 0x130, "UnkEmitter_l188c98 layout");
static_assert(__builtin_offsetof(UnkEmitter_l188c98, alpha) == 0x158, "UnkEmitter_l188c98 layout");
static_assert(__builtin_offsetof(UnkEmitter_l188c98, angle) == 0x198, "UnkEmitter_l188c98 layout");
static_assert(__builtin_offsetof(UnkEmitter_l188c98, uv_scale) == 0x1b8, "UnkEmitter_l188c98 layout");
static_assert(__builtin_offsetof(UnkEmitter_l188c98, flags) == 0x348, "UnkEmitter_l188c98 layout");
static_assert(__builtin_offsetof(UnkEmitter_l188c98, count) == 0x390, "UnkEmitter_l188c98 layout");
static_assert(__builtin_offsetof(UnkEmitter_l188c98, matrix) == 0x3f0, "UnkEmitter_l188c98 layout");
static_assert(__builtin_offsetof(UnkEmitter_l188c98, world_space) == 0x43a, "UnkEmitter_l188c98 layout");

void fn_7100188c98(UnkEmitter_l188c98* self, const base::math::Vector3& view) {
    UnkQuad_l188c98* quads = (UnkQuad_l188c98*)g_unk_716e34c3d0;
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
    f32 size_x = self->scale_x;
    f32 size_y = self->scale_y;
    s32 flags = self->flags;
    f32 s = sinf(angle);
    f32 c = cosf(angle);

    // The texture's corners, turned by the emitter's angle and moved by its texture offset.
    f32 sin_half = s * 0.5f;
    f32 sin_neg_half = s * -0.5f;
    f32 cos_half = c * 0.5f;
    f32 cos_neg_half = c * -0.5f;
    f32 u0 = cos_half - sin_half - self->uv_offset[0];
    f32 v0 = sin_neg_half + cos_neg_half - self->uv_offset[1];
    f32 u1 = cos_neg_half - sin_half - self->uv_offset[0];
    f32 v1 = sin_half + cos_neg_half - self->uv_offset[1];
    f32 u2 = cos_half - sin_neg_half - self->uv_offset[0];
    f32 v2 = sin_neg_half + cos_half - self->uv_offset[1];
    f32 u3 = cos_neg_half - sin_neg_half - self->uv_offset[0];
    f32 v3 = sin_half + cos_half - self->uv_offset[1];

    f32 add = flags & 2;
    f32 add_x = size_x * add;
    f32 add_y = size_y * add;
    f32 mul = flags & 1;
    f32 mul_x = size_x * mul;
    f32 mul_y = size_y * mul;
    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 particle = indices[i];
        UnkQuad_l188c98& q = quads[i];

        const base::math::Vector3& a = self->size_a.Get(particle);
        const base::math::Vector3& b = self->size_b.Get(particle);
        const base::math::Vector3& p = self->position.data[particle];
        f32 fy = add_y * (a.y + b.y) + mul_y * (a.y * b.y);
        f32 fx = add_x * (a.x + b.x) + mul_x * (a.x * b.x);
        f32 rx = fwd.x * fx;
        f32 ry = fx * fwd.y;
        f32 rz = fx * fwd.z;
        f32 ux = fy * side.x;
        f32 uy = fy * side.y;
        f32 uz = fy * side.z;

        for (u32 k = 0; k < 4; ++k) {
            q.v[k].pos[0] = p.x + rx * self->corners[k][0] + ux * self->corners[k][1];
            q.v[k].pos[1] = p.y + ry * self->corners[k][0] + uy * self->corners[k][1];
            q.v[k].pos[2] = p.z + rz * self->corners[k][0] + uz * self->corners[k][1];
        }

        const UnkColor_l188c98& color = self->color.Get(indices[i]);
        const u32& alpha = self->alpha.Get(indices[i]);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = alpha;

        const CVector2D& scale = self->uv_scale.Get(indices[i]);
        q.v[0].uv[0] = u0 * scale.x + 0.5f;
        q.v[0].uv[1] = v0 * scale.y + 0.5f;
        q.v[1].uv[0] = u1 * scale.x + 0.5f;
        q.v[1].uv[1] = v1 * scale.y + 0.5f;
        q.v[2].uv[0] = u2 * scale.x + 0.5f;
        q.v[2].uv[1] = v2 * scale.y + 0.5f;
        q.v[3].uv[0] = u3 * scale.x + 0.5f;
        q.v[3].uv[1] = v3 * scale.y + 0.5f;
    }
}
