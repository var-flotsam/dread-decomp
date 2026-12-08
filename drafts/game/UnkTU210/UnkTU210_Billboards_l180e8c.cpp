// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, for emitters with one rotation and a per-particle size, colour,
// alpha, texture angle and texture scale. Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A per-particle value, or one value for every particle when there is no array.
template <class T>
struct UnkPerParticle_l180e8c {
    T value;
    T* values;
    const T& Get(u32 i) const { return values ? values[i] : value; }
};

struct UnkColor_l180e8c {
    u32 r, g, b;
};

struct UnkEmitter_l180e8c {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    UnkPerParticle_l180e8c<CVector3D> rotation;  // 0xa0
    u8 pad_0xb8[0x10];
    UnkPerParticle_l180e8c<CVector3D> sizeA;  // 0xc8
    u8 pad_0xe0[0x10];
    UnkPerParticle_l180e8c<CVector3D> sizeB;  // 0xf0
    u8 pad_0x108[0x38];
    UnkPerParticle_l180e8c<UnkColor_l180e8c> color;  // 0x140
    u8 pad_0x158[0x10];
    UnkPerParticle_l180e8c<u32> alpha;  // 0x168
    u8 pad_0x178[0x10];
    CVector2D uvPivot;  // 0x188
    u8 pad_0x190[0x18];
    UnkPerParticle_l180e8c<f32> angle;  // 0x1a8
    u8 pad_0x1b8[0x10];
    UnkPerParticle_l180e8c<CVector2D> uvScale;  // 0x1c8
    u8 pad_0x1d8[0x170];
    s32 sizeFlags;  // 0x348
    CVector2D corners[4];  // 0x34c
    u8 pad_0x36c[8];
    f32 scaleX;  // 0x374
    f32 scaleY;  // 0x378
    u8 pad_0x37c[0x14];
    u32 count;  // 0x390
    u32* indices;  // 0x398
    u8 pad_0x3a0[0x50];
    base::math::Matrix44 field_0x3f0;
    u8 pad_0x430[0xa];
    bool field_0x43a;
};
static_assert(__builtin_offsetof(UnkEmitter_l180e8c, sizeA) == 0xc8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l180e8c, color) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l180e8c, alpha) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l180e8c, angle) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l180e8c, uvScale) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l180e8c, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l180e8c, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l180e8c, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l180e8c, field_0x43a) == 0x43a, "layout");

// One vertex of the frame's vertex buffer.
struct UnkVertex_l180e8c {
    CVector3D pos;
    f32 u;
    f32 v;
    u32 color[4];
};

struct UnkQuad_l180e8c {
    UnkVertex_l180e8c v[4];
};

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

void fn_7100180e8c(UnkEmitter_l180e8c* self, const base::math::Vector3& dir) {
    UnkQuad_l180e8c* quads = (UnkQuad_l180e8c*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    base::math::Vector3 up = dir;
    if (!self->field_0x43a) {
        up = TransformDirectionByMatrix3x3(self->field_0x3f0, up);
        f32 inv = 1.0f / (sqrtf(up.x * up.x + up.y * up.y + up.z * up.z) + 0.0001f);
        up.x = up.x * inv;
        up.y = inv * up.y;
        up.z = inv * up.z;
    }
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&up, &self->rotation.value, &side,
                  &fwd);

    u32 count = self->count;
    if (count == 0) {
        return;
    }
    s32 flags = self->sizeFlags;
    f32 scaleX = self->scaleX;
    f32 scaleY = self->scaleY;
    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 addX = scaleX * add;
    f32 addY = scaleY * add;
    f32 mulX = scaleX * mul;
    f32 mulY = scaleY * mul;

    for (u32 i = 0, left = count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 particle = indices[i];
        UnkQuad_l180e8c& q = quads[i];

        const CVector3D& a = self->sizeA.Get(particle);
        const CVector3D& b = self->sizeB.Get(particle);
        f32 width = addX * (a.x + b.x) + mulX * (a.x * b.x);
        f32 height = addY * (a.y + b.y) + mulY * (a.y * b.y);
        const CVector3D& pos = self->positions[particle];
        CVector3D right = fwd * width;
        CVector3D down = side * height;
        for (u32 k = 0; k < 4; ++k) {
            q.v[k].pos.x = pos.x + right.x * self->corners[k].x + down.x * self->corners[k].y;
            q.v[k].pos.y = pos.y + right.y * self->corners[k].x + down.y * self->corners[k].y;
            q.v[k].pos.z = pos.z + right.z * self->corners[k].x + down.z * self->corners[k].y;
        }

        const UnkColor_l180e8c& color = self->color.Get(indices[i]);
        const u32& alpha = self->alpha.Get(indices[i]);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.r;
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.g;
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.b;
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = alpha;

        // The texture's corners, turned by the particle's angle about the pivot and scaled.
        const CVector2D& scale = self->uvScale.Get(indices[i]);
        f32 angle = self->angle.Get(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 sin_half = s * 0.5f;
        f32 sin_neg_half = s * -0.5f;
        f32 cos_half = c * 0.5f;
        f32 cos_neg_half = c * -0.5f;
        q.v[0].u = scale.x * (cos_half - sin_half - self->uvPivot.x) + 0.5f;
        q.v[0].v = (sin_neg_half + cos_neg_half - self->uvPivot.y) * scale.y + 0.5f;
        q.v[1].u = (cos_neg_half - sin_half - self->uvPivot.x) * scale.x + 0.5f;
        q.v[1].v = (sin_half + cos_neg_half - self->uvPivot.y) * scale.y + 0.5f;
        q.v[2].u = (cos_half - sin_neg_half - self->uvPivot.x) * scale.x + 0.5f;
        q.v[2].v = (sin_neg_half + cos_half - self->uvPivot.y) * scale.y + 0.5f;
        q.v[3].u = (cos_neg_half - sin_neg_half - self->uvPivot.x) * scale.x + 0.5f;
        q.v[3].v = (sin_half + cos_half - self->uvPivot.y) * scale.y + 0.5f;
    }
}
