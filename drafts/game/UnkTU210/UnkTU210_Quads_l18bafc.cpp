// A unit with no known name (unit 210): writes one camera-facing quad per live particle into the frame's
// vertex buffer, each particle with its own size, scale and UV scale when the emitter keeps them.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkOwner_710016fa84;

struct UnkQuadVertex_18bafc {
    f32 pos[3];
    f32 uv[2];
    u32 color[3];
    u32 alpha;
};
static_assert(sizeof(UnkQuadVertex_18bafc) == 0x24, "");

struct UnkQuad_18bafc {
    UnkQuadVertex_18bafc v[4];
};

struct UnkQuadCorner_18bafc {
    f32 up;
    f32 side;
};

struct UnkEmitter_18bafc {
    u8 pad_0x0[0x88];
    CVector3D* positions;
    u8 pad_0x90[0x10];
    CVector3D rotation;
    u8 pad_0xac[0x1c];
    CVector3D defaultSize;
    u8 pad_0xd4[4];
    CVector3D* sizes;
    u8 pad_0xe0[0x10];
    CVector3D defaultScale;
    u8 pad_0xfc[4];
    CVector3D* scales;
    u8 pad_0x108[0x38];
    u32 defaultColor[3];
    u8 pad_0x14c[4];
    u32* colors;
    u8 pad_0x158[0x10];
    u32 defaultAlpha;
    u8 pad_0x16c[4];
    u32* alphas;
    u8 pad_0x178[0x10];
    f32 uvOffset[2];
    u8 pad_0x190[0x18];
    f32 uvAngle;
    u8 pad_0x1ac[0x1c];
    CVector2D uvScale;
    CVector2D* uvScales;
    u8 pad_0x1d8[0x170];
    s32 sizeFlags;
    UnkQuadCorner_18bafc corners[4];
    u8 pad_0x36c[8];
    f32 sizeX;
    f32 sizeY;
    u8 pad_0x37c[0x14];
    u32 count;
    u32* indices;
    u8 pad_0x3a0[0x50];
    base::math::Matrix44 matrix;
    u8 pad_0x430[0xa];
    bool field_0x43a;
};
static_assert(__builtin_offsetof(UnkEmitter_18bafc, defaultColor) == 0x140, "");
static_assert(__builtin_offsetof(UnkEmitter_18bafc, defaultAlpha) == 0x168, "");
static_assert(__builtin_offsetof(UnkEmitter_18bafc, uvOffset) == 0x188, "");
static_assert(__builtin_offsetof(UnkEmitter_18bafc, uvAngle) == 0x1a8, "");
static_assert(__builtin_offsetof(UnkEmitter_18bafc, uvScales) == 0x1d0, "");
static_assert(__builtin_offsetof(UnkEmitter_18bafc, sizeFlags) == 0x348, "");
static_assert(__builtin_offsetof(UnkEmitter_18bafc, count) == 0x390, "");
static_assert(__builtin_offsetof(UnkEmitter_18bafc, field_0x43a) == 0x43a, "");

void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

// The particle's own value when the emitter keeps one per particle, else the emitter's.
template <class T>
inline const T& PerParticle(const T* values, const T& fallback, u32 index) {
    return values != nullptr ? values[index] : fallback;
}

void fn_710018bafc(UnkEmitter_18bafc* self, const base::math::Vector3* dir) {
    UnkQuad_18bafc* quads = (UnkQuad_18bafc*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    base::math::Vector3 up = *dir;
    if (!self->field_0x43a) {
        up = TransformDirectionByMatrix3x3(self->matrix, up);
        f32 inv = 1.0f / (sqrtf(up.x * up.x + up.y * up.y + up.z * up.z) + 0.0001f);
        up.x = up.x * inv;
        up.y = inv * up.y;
        up.z = inv * up.z;
    }
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&up, &self->rotation, &side, &fwd);

    f32 angle = self->uvAngle;
    f32 sizeX = self->sizeX;
    f32 sizeY = self->sizeY;
    s32 flags = self->sizeFlags;
    f32 s = sinf(angle);
    f32 c = cosf(angle);

    f32 additive = flags & 2;
    f32 multiplied = flags & 1;
    f32 addX = sizeX * additive;
    f32 addY = sizeY * additive;
    f32 mulX = sizeX * multiplied;
    f32 mulY = sizeY * multiplied;
    // The UV square's corners (+-0.5), rotated by the UV angle and offset; each particle scales them.
    f32 cos_half = c * 0.5f;
    f32 sin_half = s * 0.5f;
    f32 sin_neg_half = s * -0.5f;
    f32 cos_neg_half = c * -0.5f;
    f32 u0 = cos_half - sin_half - self->uvOffset[0];
    f32 v0 = sin_neg_half + cos_neg_half - self->uvOffset[1];
    f32 u1 = cos_neg_half - sin_half - self->uvOffset[0];
    f32 v1 = sin_half + cos_neg_half - self->uvOffset[1];
    f32 u2 = cos_half - sin_neg_half - self->uvOffset[0];
    f32 v2 = sin_neg_half + cos_half - self->uvOffset[1];
    f32 u3 = cos_neg_half - sin_neg_half - self->uvOffset[0];
    f32 v3 = sin_half + cos_half - self->uvOffset[1];

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 index = indices[i];
        UnkQuadVertex_18bafc* out = quads[i].v;
        const CVector3D& base = PerParticle(self->sizes, self->defaultSize, index);
        const CVector3D& p = self->positions[index];
        const CVector3D& scale = PerParticle(self->scales, self->defaultScale, index);
        f32 height = addY * (base.y + scale.y) + mulY * (base.y * scale.y);
        f32 width = addX * (base.x + scale.x) + mulX * (base.x * scale.x);
        f32 ux = fwd.x * width;
        f32 uy = width * fwd.y;
        f32 uz = width * fwd.z;
        f32 rx = height * side.x;
        f32 ry = height * side.y;
        f32 rz = height * side.z;
        for (u32 k = 0; k < 4; k++) {
            out[k].pos[0] = p.x + ux * self->corners[k].up + rx * self->corners[k].side;
            out[k].pos[1] = p.y + uy * self->corners[k].up + ry * self->corners[k].side;
            out[k].pos[2] = p.z + uz * self->corners[k].up + rz * self->corners[k].side;
        }
        out[0].color[0] = out[1].color[0] = out[2].color[0] = out[3].color[0] = self->defaultColor[0];
        out[0].color[1] = out[1].color[1] = out[2].color[1] = out[3].color[1] = self->defaultColor[1];
        out[0].color[2] = out[1].color[2] = out[2].color[2] = out[3].color[2] = self->defaultColor[2];
        out[0].alpha = out[1].alpha = out[2].alpha = out[3].alpha = self->defaultAlpha;

        const CVector2D& uvScale = PerParticle(self->uvScales, self->uvScale, indices[i]);
        out[0].uv[0] = u0 * uvScale.x + 0.5f;
        out[0].uv[1] = v0 * uvScale.y + 0.5f;
        out[1].uv[0] = u1 * uvScale.x + 0.5f;
        out[1].uv[1] = v1 * uvScale.y + 0.5f;
        out[2].uv[0] = u2 * uvScale.x + 0.5f;
        out[2].uv[1] = v2 * uvScale.y + 0.5f;
        out[3].uv[0] = u3 * uvScale.x + 0.5f;
        out[3].uv[1] = v3 * uvScale.y + 0.5f;
    }
}
