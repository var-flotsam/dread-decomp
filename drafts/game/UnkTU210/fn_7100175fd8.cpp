// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, for emitters with a per-particle size, colour, per-particle
// texture angle and pivot and one fixed texture scale. Names and layouts are placeholders.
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
struct UnkPerParticle_l175fd8 {
    T value;
    T* values;
    const T& Get(u32 i) const { return values ? values[i] : value; }
};

struct UnkColor_l175fd8 {
    u32 rgb[3];
};

struct UnkEmitter_l175fd8 {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    CVector3D rotation;  // 0xa0
    u8 pad_0xac[0x1c];
    UnkPerParticle_l175fd8<CVector3D> sizeA;  // 0xc8
    u8 pad_0xe0[0x10];
    UnkPerParticle_l175fd8<CVector3D> sizeB;  // 0xf0
    u8 pad_0x108[0x38];
    UnkPerParticle_l175fd8<UnkColor_l175fd8> color;  // 0x140
    u8 pad_0x158[0x10];
    u32 alpha;  // 0x168
    u8 pad_0x16c[0x1c];
    UnkPerParticle_l175fd8<CVector2D> uvPivot;  // 0x188
    u8 pad_0x198[0x10];
    UnkPerParticle_l175fd8<f32> angle;  // 0x1a8
    u8 pad_0x1b8[0x10];
    UnkPerParticle_l175fd8<CVector2D> uvScale;  // 0x1c8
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
static_assert(__builtin_offsetof(UnkEmitter_l175fd8, sizeB) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l175fd8, color) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l175fd8, alpha) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l175fd8, uvPivot) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l175fd8, angle) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l175fd8, uvScale) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l175fd8, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l175fd8, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l175fd8, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l175fd8, field_0x43a) == 0x43a, "layout");

struct UnkVertex_l175fd8 {
    f32 pos[3];
    f32 uv[2];
    u32 color[4];
};

struct UnkQuad_l175fd8 {
    UnkVertex_l175fd8 v[4];
};

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

// One corner's position: the particle's position moved along both quad axes by the corner offset.
inline void SetPos_l175fd8(UnkVertex_l175fd8* vertex, const CVector3D* pos, const CVector3D& right,
                           const CVector3D& down, const CVector2D& corner) {
    vertex->pos[0] = pos->x + right.x * corner.x + down.x * corner.y;
    vertex->pos[1] = pos->y + right.y * corner.x + down.y * corner.y;
    vertex->pos[2] = pos->z + right.z * corner.x + down.z * corner.y;
}

// The texture offset of one corner, from the corner's coordinates turned by the angle.
inline CVector2D UVOffset_l175fd8(f32 x, f32 y) {
    CVector2D uv;
    uv.x = x;
    uv.y = y;
    return uv;
}

// Texture coordinates of one corner: its offset from the pivot, scaled about the centre of the texture.
inline void SetUV_l175fd8(UnkVertex_l175fd8* vertex, const CVector2D& offset, const CVector2D* pivot,
                          const CVector2D* scale) {
    vertex->uv[0] = (offset.x - pivot->x) * scale->x + 0.5f;
    vertex->uv[1] = (offset.y - pivot->y) * scale->y + 0.5f;
}

void fn_7100175fd8(UnkEmitter_l175fd8* self, const base::math::CVector3D& dir) {
    UnkQuad_l175fd8* quads = (UnkQuad_l175fd8*)g_unk_716e34c3d0;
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
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&up, &self->rotation, &side, &fwd);

    f32 scaleX = self->scaleX;
    f32 scaleY = self->scaleY;
    s32 flags = self->sizeFlags;
    f32 add = (f32)(flags & 2);
    f32 mul = (f32)(flags & 1);
    // How much the sum and the product of the two sizes count, per axis.
    f32 sumScaleX = scaleX * add;
    f32 sumScaleY = scaleY * add;
    f32 productScaleX = scaleX * mul;
    f32 productScaleY = scaleY * mul;

    u32 count = self->count;
    for (u32 i = 0; i < count; i++) {
        UnkQuad_l175fd8* quad = &quads[i];
        u32 index = self->indices[i];
        const CVector3D& sizeA = self->sizeA.Get(index);
        const CVector3D& sizeB = self->sizeB.Get(index);
        f32 width = sumScaleX * (sizeA.x + sizeB.x) + productScaleX * (sizeA.x * sizeB.x);
        f32 height = sumScaleY * (sizeA.y + sizeB.y) + productScaleY * (sizeA.y * sizeB.y);
        CVector3D right = fwd * width;
        CVector3D down = side * height;
        const CVector3D* pos = &self->positions[index];
        SetPos_l175fd8(&quad->v[0], pos, right, down, self->corners[0]);
        SetPos_l175fd8(&quad->v[1], pos, right, down, self->corners[1]);
        SetPos_l175fd8(&quad->v[2], pos, right, down, self->corners[2]);
        SetPos_l175fd8(&quad->v[3], pos, right, down, self->corners[3]);

        const UnkColor_l175fd8* color = &self->color.Get(self->indices[i]);
        quad->v[0].color[0] = quad->v[1].color[0] = quad->v[2].color[0] = quad->v[3].color[0] = color->rgb[0];
        quad->v[0].color[1] = quad->v[1].color[1] = quad->v[2].color[1] = quad->v[3].color[1] = color->rgb[1];
        quad->v[0].color[2] = quad->v[1].color[2] = quad->v[2].color[2] = quad->v[3].color[2] = color->rgb[2];
        quad->v[0].color[3] = quad->v[1].color[3] = quad->v[2].color[3] = quad->v[3].color[3] = self->alpha;

        u32 uvIndex = self->indices[i];
        const CVector2D* pivot = &self->uvPivot.Get(uvIndex);
        f32 angle = self->angle.Get(uvIndex);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        // The corners (+-0.5, +-0.5) of the texture square, turned by the angle.
        f32 sinHalf = s * 0.5f;
        f32 sinNegHalf = s * -0.5f;
        f32 cosHalf = c * 0.5f;
        f32 cosNegHalf = c * -0.5f;
        const CVector2D* scale = &self->uvScale.value;
        SetUV_l175fd8(&quad->v[0], UVOffset_l175fd8(cosHalf - sinHalf, sinNegHalf + cosNegHalf), pivot, scale);
        SetUV_l175fd8(&quad->v[1], UVOffset_l175fd8(cosNegHalf - sinHalf, sinHalf + cosNegHalf), pivot, scale);
        SetUV_l175fd8(&quad->v[2], UVOffset_l175fd8(cosHalf - sinNegHalf, sinNegHalf + cosHalf), pivot, scale);
        SetUV_l175fd8(&quad->v[3], UVOffset_l175fd8(cosNegHalf - sinNegHalf, sinHalf + cosHalf), pivot, scale);
    }
}
