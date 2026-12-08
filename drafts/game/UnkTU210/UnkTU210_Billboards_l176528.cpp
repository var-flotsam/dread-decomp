// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, with a per-particle colour, texture angle and texture pivot.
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
struct UnkPerParticle_l176528 {
    T value;
    T* values;
    const T& Get(u32 i) const { return values ? values[i] : value; }
};

struct UnkColor_l176528 {
    u32 rgb[3];
};

struct UnkEmitter_l176528 {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    CVector3D rotation;  // 0xa0
    u8 pad_0xac[0x1c];
    CVector2D sizeA;  // 0xc8
    u8 pad_0xd0[0x20];
    CVector2D sizeB;  // 0xf0
    u8 pad_0xf8[0x48];
    UnkPerParticle_l176528<UnkColor_l176528> color;  // 0x140
    u8 pad_0x158[0x10];
    u32 alpha;  // 0x168
    u8 pad_0x16c[0x1c];
    UnkPerParticle_l176528<CVector2D> uvPivot;  // 0x188
    u8 pad_0x198[0x10];
    UnkPerParticle_l176528<f32> angle;  // 0x1a8
    u8 pad_0x1b8[0x10];
    CVector2D uvScale;  // 0x1c8
    u8 pad_0x1d0[0x178];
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
static_assert(__builtin_offsetof(UnkEmitter_l176528, color) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l176528, alpha) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l176528, uvPivot) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l176528, angle) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l176528, uvScale) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l176528, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l176528, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l176528, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l176528, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l176528, field_0x43a) == 0x43a, "layout");

struct UnkVertex_l176528 {
    f32 x, y, z;
    f32 u, v;
    u32 color[4];
};

struct UnkQuad_l176528 {
    UnkVertex_l176528 v[4];
};

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

void fn_7100176528(UnkEmitter_l176528* self, const base::math::Vector3& direction) {
    UnkQuad_l176528* quads = (UnkQuad_l176528*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 1.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 1.0f;
    fwd.z = 0.0f;
    base::math::Vector3 dir = direction;
    if (!self->field_0x43a) {
        dir = TransformDirectionByMatrix3x3(self->field_0x3f0, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    f32 scaleX = self->scaleX;
    f32 scaleY = self->scaleY;
    s32 flags = self->sizeFlags;
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rotation, &side, &fwd);

    // The quad's size: the two sizes added, multiplied, or both, as the flags say, then scaled.
    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 sumX = self->sizeA.x + self->sizeB.x;
    f32 sumY = self->sizeA.y + self->sizeB.y;
    f32 productX = self->sizeA.x * self->sizeB.x;
    f32 productY = self->sizeA.y * self->sizeB.y;
    f32 addX = scaleX * add;
    f32 addY = scaleY * add;
    f32 mulX = scaleX * mul;
    f32 mulY = scaleY * mul;
    f32 sumPartX = addX * sumX;
    f32 sumPartY = addY * sumY;
    f32 productPartX = mulX * productX;
    f32 productPartY = mulY * productY;
    f32 height = sumPartY + productPartY;
    f32 width = sumPartX + productPartX;
    f32 rx = fwd.x * width;
    f32 ry = width * fwd.y;
    f32 rz = width * fwd.z;
    f32 ux = height * side.x;
    f32 uy = height * side.y;
    f32 uz = height * side.z;

    // The four corners' offsets from the particle: the right vector times the corner's x plus the
    // down vector times its y.
    f32 r0x = rx * self->corners[0].x, r0y = ry * self->corners[0].x, r0z = rz * self->corners[0].x;
    f32 d0x = ux * self->corners[0].y, d0y = uy * self->corners[0].y, d0z = uz * self->corners[0].y;
    f32 c0x = r0x + d0x, c0y = r0y + d0y, c0z = r0z + d0z;
    f32 r1x = rx * self->corners[1].x, r1y = ry * self->corners[1].x, r1z = rz * self->corners[1].x;
    f32 d1x = ux * self->corners[1].y, d1y = uy * self->corners[1].y, d1z = uz * self->corners[1].y;
    f32 c1x = r1x + d1x, c1y = r1y + d1y, c1z = r1z + d1z;
    f32 r2x = rx * self->corners[2].x, r2y = ry * self->corners[2].x, r2z = rz * self->corners[2].x;
    f32 d2x = ux * self->corners[2].y, d2y = uy * self->corners[2].y, d2z = uz * self->corners[2].y;
    f32 c2x = r2x + d2x, c2y = r2y + d2y, c2z = r2z + d2z;
    f32 r3x = rx * self->corners[3].x, r3y = ry * self->corners[3].x, r3z = rz * self->corners[3].x;
    f32 d3x = ux * self->corners[3].y, d3y = uy * self->corners[3].y, d3z = uz * self->corners[3].y;
    f32 c3x = r3x + d3x, c3y = r3y + d3y, c3z = r3z + d3z;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        UnkQuad_l176528& q = *(quads + i);

        const CVector3D& p = self->positions[indices[i]];
        q.v[0].x = c0x + p.x;
        q.v[0].y = c0y + p.y;
        q.v[0].z = c0z + p.z;
        q.v[1].x = c1x + p.x;
        q.v[1].y = c1y + p.y;
        q.v[1].z = c1z + p.z;
        q.v[2].x = c2x + p.x;
        q.v[2].y = c2y + p.y;
        q.v[2].z = c2z + p.z;
        q.v[3].x = c3x + p.x;
        q.v[3].y = c3y + p.y;
        q.v[3].z = c3z + p.z;

        const UnkColor_l176528& color = self->color.Get(indices[i]);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = self->alpha;

        // The texture's corners (+-0.5, +-0.5), turned by the particle's angle about its pivot.
        const CVector2D& pivot = self->uvPivot.Get(indices[i]);
        f32 angle = self->angle.Get(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 sinHalf = s * 0.5f;
        f32 sinNegHalf = s * -0.5f;
        f32 cosHalf = c * 0.5f;
        f32 cosNegHalf = c * -0.5f;
        q.v[0].u = (cosHalf - sinHalf - pivot.x) * self->uvScale.x + 0.5f;
        q.v[0].v = (sinNegHalf + cosNegHalf - pivot.y) * self->uvScale.y + 0.5f;
        q.v[1].u = (cosNegHalf - sinHalf - pivot.x) * self->uvScale.x + 0.5f;
        q.v[1].v = (sinHalf + cosNegHalf - pivot.y) * self->uvScale.y + 0.5f;
        q.v[2].u = (cosHalf - sinNegHalf - pivot.x) * self->uvScale.x + 0.5f;
        q.v[2].v = (sinNegHalf + cosHalf - pivot.y) * self->uvScale.y + 0.5f;
        q.v[3].u = (cosNegHalf - sinNegHalf - pivot.x) * self->uvScale.x + 0.5f;
        q.v[3].v = (sinHalf + cosHalf - pivot.y) * self->uvScale.y + 0.5f;
    }
}
