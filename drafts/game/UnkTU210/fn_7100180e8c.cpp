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

// One vertex of the frame's vertex buffer. The buffer is raw memory the renderer reads back, so its
// fields may alias anything.
struct __attribute__((may_alias)) UnkVertex_l180e8c {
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

// One corner's position: the particle's position moved along the two quad axes.
inline void SetPos_l180e8c(UnkVertex_l180e8c* vertex, const CVector3D* pos, const CVector3D& right,
                           const CVector3D& down, const CVector2D& corner) {
    vertex->pos.x = pos->x + right.x * corner.x + down.x * corner.y;
    vertex->pos.y = pos->y + right.y * corner.x + down.y * corner.y;
    vertex->pos.z = pos->z + right.z * corner.x + down.z * corner.y;
}

// The texture coordinates of one corner: its point on the unit square turned by the particle's angle,
// moved by the pivot and scaled about the centre of the texture.
inline void SetUV_l180e8c(UnkVertex_l180e8c* vertex, const UnkEmitter_l180e8c* self, f32 u, f32 v,
                          const CVector2D& scale) {
    vertex->u = (u - self->uvPivot.x) * scale.x + 0.5f;
    vertex->v = (v - self->uvPivot.y) * scale.y + 0.5f;
}

void fn_7100180e8c(UnkEmitter_l180e8c* self, const base::math::CVector3D& dir) {
    UnkQuad_l180e8c* quad = (UnkQuad_l180e8c*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    base::math::CVector3D up = dir;
    if (!self->field_0x43a) {
        up = TransformDirectionByMatrix3x3(self->field_0x3f0, up);
        f32 inv = 1.0f / (sqrtf(up.x * up.x + up.y * up.y + up.z * up.z) + 0.0001f);
        up.x *= inv;
        up.y *= inv;
        up.z *= inv;
    }
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&up, &self->rotation.value, &side,
                  &fwd);

    s32 count = self->count;
    s32 flags = self->sizeFlags;
    f32 scaleX = self->scaleX;
    f32 scaleY = self->scaleY;
    f32 add = (f32)(flags & 2);
    f32 mul = (f32)(flags & 1);
    f32 addX = scaleX * add;
    f32 addY = scaleY * add;
    f32 mulX = scaleX * mul;
    f32 mulY = scaleY * mul;

    for (s32 i = 0; i < count; i++, quad++) {
        const u32& index = self->indices[i];
        const CVector3D* a = &self->sizeA.Get(index);
        const CVector3D* b = &self->sizeB.Get(index);
        f32 width = addX * (a->x + b->x) + mulX * (a->x * b->x);
        f32 height = addY * (a->y + b->y) + mulY * (a->y * b->y);
        const CVector3D* pos = &self->positions[index];
        CVector3D right = fwd * width;
        CVector3D down = side * height;
        SetPos_l180e8c(&quad->v[0], pos, right, down, self->corners[0]);
        SetPos_l180e8c(&quad->v[1], pos, right, down, self->corners[1]);
        SetPos_l180e8c(&quad->v[2], pos, right, down, self->corners[2]);
        SetPos_l180e8c(&quad->v[3], pos, right, down, self->corners[3]);

        const UnkColor_l180e8c& color = self->color.Get(index);
        const u32& alpha = self->alpha.Get(index);
        quad->v[0].color[0] = quad->v[1].color[0] = quad->v[2].color[0] = quad->v[3].color[0] = color.r;
        quad->v[0].color[1] = quad->v[1].color[1] = quad->v[2].color[1] = quad->v[3].color[1] = color.g;
        quad->v[0].color[2] = quad->v[1].color[2] = quad->v[2].color[2] = quad->v[3].color[2] = color.b;
        quad->v[0].color[3] = quad->v[1].color[3] = quad->v[2].color[3] = quad->v[3].color[3] = alpha;

        const CVector2D& scale = self->uvScale.Get(index);
        f32 angle = self->angle.Get(index);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 u0 = c * 0.5f - s * 0.5f;
        f32 v0 = s * -0.5f + c * -0.5f;
        f32 u1 = c * -0.5f - s * 0.5f;
        f32 v1 = s * 0.5f + c * -0.5f;
        f32 u2 = c * 0.5f - s * -0.5f;
        f32 v2 = s * -0.5f + c * 0.5f;
        f32 u3 = c * -0.5f - s * -0.5f;
        f32 v3 = s * 0.5f + c * 0.5f;
        SetUV_l180e8c(&quad->v[0], self, u0, v0, scale);
        SetUV_l180e8c(&quad->v[1], self, u1, v1, scale);
        SetUV_l180e8c(&quad->v[2], self, u2, v2, scale);
        SetUV_l180e8c(&quad->v[3], self, u3, v3, scale);
    }
}
