// A unit with no known name (unit 210): writes one camera-facing quad per live particle into the frame's
// vertex buffer: corners from the emitter's size and corner table, UVs rotated by each particle's angle.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector3D;

struct UnkOwner_710016fa84;

struct UnkQuadVertex_188220 {
    f32 pos[3];
    f32 uv[2];
    base::math::CVector3D color;
    u32 alpha;
};
static_assert(sizeof(UnkQuadVertex_188220) == 0x24, "");

struct UnkQuadCorner_188220 {
    f32 up;
    f32 side;
};

struct UnkEmitter_188220 {
    u8 pad_0x0[0x88];
    CVector3D* positions;
    u8 pad_0x90[0x10];
    CVector3D rotation;
    u8 pad_0xac[0x1c];
    f32 field_0xc8;
    f32 field_0xcc;
    u8 pad_0xd0[0x20];
    f32 field_0xf0;
    f32 field_0xf4;
    u8 pad_0xf8[0x48];
    base::math::CVector3D defaultColor;
    u8 pad_0x14c[4];
    base::math::CVector3D* colors;
    u8 pad_0x158[0x10];
    u32 defaultAlpha;
    u8 pad_0x16c[4];
    u32* alphas;
    u8 pad_0x178[0x10];
    f32 uvOffset[2];
    u8 pad_0x190[0x18];
    f32 uvAngle;
    u8 pad_0x1ac[4];
    f32* uvAngles;
    u8 pad_0x1b8[0x10];
    f32 uvScale[2];
    u8 pad_0x1d0[0x178];
    s32 sizeFlags;
    UnkQuadCorner_188220 corners[4];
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
static_assert(__builtin_offsetof(UnkEmitter_188220, alphas) == 0x170, "");
static_assert(__builtin_offsetof(UnkEmitter_188220, uvAngles) == 0x1b0, "");
static_assert(__builtin_offsetof(UnkEmitter_188220, sizeFlags) == 0x348, "");
static_assert(__builtin_offsetof(UnkEmitter_188220, count) == 0x390, "");
static_assert(__builtin_offsetof(UnkEmitter_188220, matrix) == 0x3f0, "");
static_assert(__builtin_offsetof(UnkEmitter_188220, field_0x43a) == 0x43a, "");

void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

// The particle's own value when the emitter keeps one per particle, else the emitter's.
template <class T>
inline const T& PerParticle(const T* values, const T& fallback, u32 index) {
    return values != nullptr ? values[index] : fallback;
}

void fn_7100188220(UnkEmitter_188220* self, const base::math::CVector3D* dir) {
    UnkQuadVertex_188220* out = (UnkQuadVertex_188220*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 1.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 1.0f;
    fwd.z = 0.0f;
    base::math::CVector3D up = *dir;
    if (!self->field_0x43a) {
        up = TransformDirectionByMatrix3x3(self->matrix, up);
        f32 inv = 1.0f / (sqrtf(up.x * up.x + up.y * up.y + up.z * up.z) + 0.0001f);
        up.x = up.x * inv;
        up.y = up.y * inv;
        up.z = up.z * inv;
    }
    f32 sizeX = self->sizeX;
    f32 sizeY = self->sizeY;
    s32 flags = self->sizeFlags;
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&up, &self->rotation, &side, &fwd);

    u32 count = self->count;
    if (count == 0)
        return;

    f32 additive = flags & 2;
    f32 multiplied = flags & 1;
    f32 baseX = self->field_0xc8;
    f32 baseY = self->field_0xcc;
    f32 scaleX = self->field_0xf0;
    f32 scaleY = self->field_0xf4;
    f32 width = sizeX * additive * (baseX + scaleX) + sizeX * multiplied * (baseX * scaleX);
    f32 height = sizeY * additive * (baseY + scaleY) + sizeY * multiplied * (baseY * scaleY);
    CVector3D u = {fwd.x * width, width * fwd.y, width * fwd.z};
    CVector3D r = {height * side.x, height * side.y, height * side.z};
    const UnkQuadCorner_188220* corners = self->corners;
    CVector3D p0 = {u.x * corners[0].up + r.x * corners[0].side, u.y * corners[0].up + r.y * corners[0].side,
                    u.z * corners[0].up + r.z * corners[0].side};
    CVector3D p1 = {u.x * corners[1].up + r.x * corners[1].side, u.y * corners[1].up + r.y * corners[1].side,
                    u.z * corners[1].up + r.z * corners[1].side};
    CVector3D p2 = {u.x * corners[2].up + r.x * corners[2].side, u.y * corners[2].up + r.y * corners[2].side,
                    u.z * corners[2].up + r.z * corners[2].side};
    CVector3D p3 = {u.x * corners[3].up + r.x * corners[3].side, u.y * corners[3].up + r.y * corners[3].side,
                    u.z * corners[3].up + r.z * corners[3].side};

    for (u32 i = 0; i < count; i++) {
        const CVector3D& p = self->positions[self->indices[i]];
        out[0].pos[0] = p0.x + p.x;
        out[0].pos[1] = p0.y + p.y;
        out[0].pos[2] = p0.z + p.z;
        out[1].pos[0] = p1.x + p.x;
        out[1].pos[1] = p1.y + p.y;
        out[1].pos[2] = p1.z + p.z;
        out[2].pos[0] = p2.x + p.x;
        out[2].pos[1] = p2.y + p.y;
        out[2].pos[2] = p2.z + p.z;
        out[3].pos[0] = p3.x + p.x;
        out[3].pos[1] = p3.y + p.y;
        out[3].pos[2] = p3.z + p.z;
        base::math::CVector3D color = self->defaultColor;
        out[0].color = color;
        out[1].color = color;
        out[2].color = color;
        out[3].color = color;
        u32 alpha = self->defaultAlpha;
        out[0].alpha = alpha;
        out[1].alpha = alpha;
        out[2].alpha = alpha;
        out[3].alpha = alpha;

        // The UV square's corners (+-0.5), rotated by the particle's angle, then offset and scaled about
        // its centre.
        f32 angle = PerParticle(self->uvAngles, self->uvAngle, self->indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        out[0].uv[0] = self->uvScale[0] * (0.5f * c - 0.5f * s - self->uvOffset[0]) + 0.5f;
        out[0].uv[1] = (-0.5f * s + -0.5f * c - self->uvOffset[1]) * self->uvScale[1] + 0.5f;
        out[1].uv[0] = (-0.5f * c - 0.5f * s - self->uvOffset[0]) * self->uvScale[0] + 0.5f;
        out[1].uv[1] = (0.5f * s + -0.5f * c - self->uvOffset[1]) * self->uvScale[1] + 0.5f;
        out[2].uv[0] = (0.5f * c - -0.5f * s - self->uvOffset[0]) * self->uvScale[0] + 0.5f;
        out[2].uv[1] = (-0.5f * s + 0.5f * c - self->uvOffset[1]) * self->uvScale[1] + 0.5f;
        out[3].uv[0] = (-0.5f * c - -0.5f * s - self->uvOffset[0]) * self->uvScale[0] + 0.5f;
        out[3].uv[1] = (0.5f * s + 0.5f * c - self->uvOffset[1]) * self->uvScale[1] + 0.5f;
        out += 4;
    }
}
