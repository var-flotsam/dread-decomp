// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, with a per-particle size, colour, texture angle, pivot and scale.
// Names and layouts are placeholders.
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
struct UnkPerParticle_l171f20 {
    T value;
    T* values;
    const T* At(u32 i) const { return values ? &values[i] : &value; }
};

struct UnkColor_l171f20 {
    u32 r, g, b;
};

struct UnkEmitter_l171f20 {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    UnkPerParticle_l171f20<CVector3D> rotation;  // 0xa0
    u8 pad_0xb8[0x10];
    UnkPerParticle_l171f20<CVector3D> sizeA;  // 0xc8
    u8 pad_0xe0[0x10];
    UnkPerParticle_l171f20<CVector3D> sizeB;  // 0xf0
    u8 pad_0x108[0x38];
    UnkPerParticle_l171f20<UnkColor_l171f20> color;  // 0x140
    u8 pad_0x158[0x10];
    UnkPerParticle_l171f20<u32> alpha;  // 0x168
    u8 pad_0x178[0x10];
    UnkPerParticle_l171f20<CVector2D> uvPivot;  // 0x188
    u8 pad_0x198[0x10];
    UnkPerParticle_l171f20<f32> angle;  // 0x1a8
    u8 pad_0x1b8[0x10];
    UnkPerParticle_l171f20<CVector2D> uvScale;  // 0x1c8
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
static_assert(__builtin_offsetof(UnkEmitter_l171f20, sizeA) == 0xc8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171f20, color) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171f20, alpha) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171f20, uvPivot) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171f20, angle) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171f20, uvScale) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171f20, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171f20, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171f20, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l171f20, field_0x43a) == 0x43a, "layout");

// One vertex of the frame's vertex buffer.
struct UnkVertex_l171f20 {
    CVector3D pos;
    f32 u;
    f32 v;
    u32 color[4];
};

struct UnkQuad_l171f20 {
    UnkVertex_l171f20 v[4];
};

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

void fn_7100171f20(UnkEmitter_l171f20* self, const base::math::Vector3& dir) {
    UnkQuad_l171f20* quads = (UnkQuad_l171f20*)g_unk_716e34c3d0;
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
        base::math::Vector3 transformed = TransformDirectionByMatrix3x3(self->field_0x3f0, up);
        up = transformed;
        f32 inv = 1.0f / (sqrtf(up.x * up.x + up.y * up.y + up.z * up.z) + 0.0001f);
        up.x = up.x * inv;
        up.y = inv * up.y;
        up.z = inv * up.z;
    }
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&up, &self->rotation.value, &side,
                  &fwd);

    s32 flags = self->sizeFlags;
    f32 scaleX = self->scaleX;
    f32 scaleY = self->scaleY;
    f32 sumX = scaleX * (flags & 2);
    f32 sumY = scaleY * (flags & 2);
    f32 prodX = scaleX * (flags & 1);
    f32 prodY = scaleY * (flags & 1);

    // The exit counts the particles left down to zero while i indexes them.
    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 particle = indices[i];
        const CVector3D* a = self->sizeA.At(particle);
        const CVector3D* b = self->sizeB.At(particle);
        f32 height = sumY * (a->y + b->y) + prodY * (a->y * b->y);
        f32 width = sumX * (a->x + b->x) + prodX * (a->x * b->x);
        CVector3D right = fwd * width;
        CVector3D along = side * height;
        f32 rx = right.x;
        f32 ry = right.y;
        f32 rz = right.z;
        f32 ux = along.x;
        f32 uy = along.y;
        f32 uz = along.z;
        const CVector3D& center = self->positions[indices[i]];
        UnkQuad_l171f20& quad = quads[i];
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

        const UnkColor_l171f20* color = self->color.At(indices[i]);
        quad.v[0].color[0] = quad.v[1].color[0] = quad.v[2].color[0] = quad.v[3].color[0] = color->r;
        quad.v[0].color[1] = quad.v[1].color[1] = quad.v[2].color[1] = quad.v[3].color[1] = color->g;
        quad.v[0].color[2] = quad.v[1].color[2] = quad.v[2].color[2] = quad.v[3].color[2] = color->b;
        quad.v[0].color[3] = quad.v[1].color[3] = quad.v[2].color[3] = quad.v[3].color[3] =
            self->alpha.value;

        u32 uvParticle = indices[i];
        const CVector2D* pivot = self->uvPivot.At(uvParticle);
        const CVector2D* scale = self->uvScale.At(uvParticle);
        f32 angle = *self->angle.At(uvParticle);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 hs = s * 0.5f;
        f32 nhs = s * -0.5f;
        f32 hc = c * 0.5f;
        f32 nhc = c * -0.5f;
        quad.v[0].u = scale->x * (hc - hs - pivot->x) + 0.5f;
        quad.v[0].v = (nhs + nhc - pivot->y) * scale->y + 0.5f;
        quad.v[1].u = (nhc - hs - pivot->x) * scale->x + 0.5f;
        quad.v[1].v = (hs + nhc - pivot->y) * scale->y + 0.5f;
        quad.v[2].u = (hc - nhs - pivot->x) * scale->x + 0.5f;
        quad.v[2].v = (nhs + hc - pivot->y) * scale->y + 0.5f;
        quad.v[3].u = (nhc - nhs - pivot->x) * scale->x + 0.5f;
        quad.v[3].v = (hs + hc - pivot->y) * scale->y + 0.5f;
    }
}
