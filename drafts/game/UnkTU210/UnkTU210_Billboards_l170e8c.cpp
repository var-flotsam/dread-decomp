// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, for emitters with one rotation and a per-particle size, colour, alpha,
// texture pivot, scale and angle. Names and layouts are placeholders.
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
struct UnkPerParticle_l170e8c {
    T value;
    T* values;
    const T& Get(u32 i) const { return values ? values[i] : value; }
};

struct UnkColor_l170e8c {
    u32 rgb[3];
};

struct UnkEmitter_l170e8c {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    CVector3D rotation;  // 0xa0
    u8 pad_0xac[0x1c];
    UnkPerParticle_l170e8c<CVector3D> sizeA;  // 0xc8
    u8 pad_0xe0[0x10];
    UnkPerParticle_l170e8c<CVector3D> sizeB;  // 0xf0
    u8 pad_0x108[0x38];
    UnkPerParticle_l170e8c<UnkColor_l170e8c> color;  // 0x140
    u8 pad_0x158[0x10];
    UnkPerParticle_l170e8c<u32> alpha;  // 0x168
    u8 pad_0x178[0x10];
    UnkPerParticle_l170e8c<CVector2D> uvPivot;  // 0x188
    u8 pad_0x198[0x10];
    UnkPerParticle_l170e8c<f32> angle;  // 0x1a8
    u8 pad_0x1b8[0x10];
    UnkPerParticle_l170e8c<CVector2D> uvScale;  // 0x1c8
    u8 pad_0x1d8[0x170];
    s32 sizeFlags;  // 0x348
    CVector2D corners[4];  // 0x34c
    u8 pad_0x36c[8];
    CVector2D scale;  // 0x374
    u8 pad_0x37c[0x14];
    u32 count;  // 0x390
    u32* indices;  // 0x398
    u8 pad_0x3a0[0x50];
    base::math::Matrix44 field_0x3f0;
    u8 pad_0x430[0xa];
    bool field_0x43a;
};
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, rotation) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, sizeA) == 0xc8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, sizeB) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, color) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, alpha) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, uvPivot) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, angle) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, uvScale) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, scale) == 0x374, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l170e8c, field_0x43a) == 0x43a, "layout");

struct UnkVertex_l170e8c {
    f32 x, y, z;
    f32 u, v;
    u32 color[4];
};

struct UnkQuad_l170e8c {
    UnkVertex_l170e8c v[4];
};

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

void fn_7100170e8c(UnkEmitter_l170e8c* self, const base::math::Vector3& direction) {
    UnkQuad_l170e8c* quads = (UnkQuad_l170e8c*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    base::math::Vector3 dir = direction;
    if (!self->field_0x43a) {
        dir = TransformDirectionByMatrix3x3(self->field_0x3f0, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rotation, &side, &fwd);
    s32 flags = self->sizeFlags;
    f32 scaleX = self->scale.x;
    f32 scaleY = self->scale.y;

    // The quad's size factors: the two sizes added, multiplied, or both, as the flags say, then scaled.
    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 addX = scaleX * add;
    f32 addY = scaleY * add;
    f32 mulX = scaleX * mul;
    f32 mulY = scaleY * mul;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        UnkQuad_l170e8c& q = quads[i];

        const CVector3D& p = self->positions[indices[i]];
        const CVector3D& a = self->sizeA.Get(indices[i]);
        const CVector3D& b = self->sizeB.Get(indices[i]);
        f32 sumX = a.x + b.x;
        f32 sumY = a.y + b.y;
        f32 productX = a.x * b.x;
        f32 productY = a.y * b.y;
        f32 sumPartX = addX * sumX;
        f32 sumPartY = addY * sumY;
        f32 productPartX = mulX * productX;
        f32 productPartY = mulY * productY;
        f32 width = sumPartX + productPartX;
        f32 height = sumPartY + productPartY;
        f32 rx = fwd.x * width;
        f32 ry = width * fwd.y;
        f32 rz = width * fwd.z;
        f32 ux = height * side.x;
        f32 uy = height * side.y;
        f32 uz = height * side.z;

        // The four corners: the particle's position moved along the two quad axes.
        q.v[0].x = p.x + rx * self->corners[0].x + ux * self->corners[0].y;
        q.v[0].y = p.y + ry * self->corners[0].x + uy * self->corners[0].y;
        q.v[0].z = p.z + rz * self->corners[0].x + uz * self->corners[0].y;
        q.v[1].x = p.x + rx * self->corners[1].x + ux * self->corners[1].y;
        q.v[1].y = p.y + ry * self->corners[1].x + uy * self->corners[1].y;
        q.v[1].z = p.z + rz * self->corners[1].x + uz * self->corners[1].y;
        q.v[2].x = p.x + rx * self->corners[2].x + ux * self->corners[2].y;
        q.v[2].y = p.y + ry * self->corners[2].x + uy * self->corners[2].y;
        q.v[2].z = p.z + rz * self->corners[2].x + uz * self->corners[2].y;
        q.v[3].x = p.x + rx * self->corners[3].x + ux * self->corners[3].y;
        q.v[3].y = p.y + ry * self->corners[3].x + uy * self->corners[3].y;
        q.v[3].z = p.z + rz * self->corners[3].x + uz * self->corners[3].y;

        const UnkColor_l170e8c& color = self->color.Get(indices[i]);
        const u32& alpha = self->alpha.Get(indices[i]);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = alpha;

        // The texture's corners (+-0.5, +-0.5), turned by the particle's angle about its pivot.
        const CVector2D& pivot = self->uvPivot.Get(indices[i]);
        const CVector2D& uvScale = self->uvScale.Get(indices[i]);
        f32 angle = self->angle.Get(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 sinHalf = s * 0.5f;
        f32 sinNegHalf = s * -0.5f;
        f32 cosHalf = c * 0.5f;
        f32 cosNegHalf = c * -0.5f;
        q.v[0].u = uvScale.x * (cosHalf - sinHalf - pivot.x) + 0.5f;
        q.v[0].v = (sinNegHalf + cosNegHalf - pivot.y) * uvScale.y + 0.5f;
        q.v[1].u = (cosNegHalf - sinHalf - pivot.x) * uvScale.x + 0.5f;
        q.v[1].v = (sinHalf + cosNegHalf - pivot.y) * uvScale.y + 0.5f;
        q.v[2].u = (cosHalf - sinNegHalf - pivot.x) * uvScale.x + 0.5f;
        q.v[2].v = (sinNegHalf + cosHalf - pivot.y) * uvScale.y + 0.5f;
        q.v[3].u = (cosNegHalf - sinNegHalf - pivot.x) * uvScale.x + 0.5f;
        q.v[3].v = (sinHalf + cosHalf - pivot.y) * uvScale.y + 0.5f;
    }
}
