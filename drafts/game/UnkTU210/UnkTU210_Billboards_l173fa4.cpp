// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, for emitters with a per-particle size, one colour and a per-particle
// texture angle, pivot and scale. Names and layouts are placeholders.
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
struct UnkPerParticle_l173fa4 {
    T value;
    T* values;
    const T& Get(u32 i) const { return values ? values[i] : value; }
};

struct UnkColor_l173fa4 {
    u32 rgb[3];
};

struct UnkEmitter_l173fa4 {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    CVector3D rotation;  // 0xa0
    u8 pad_0xac[0x1c];
    UnkPerParticle_l173fa4<CVector3D> sizeA;  // 0xc8
    u8 pad_0xe0[0x10];
    UnkPerParticle_l173fa4<CVector3D> sizeB;  // 0xf0
    u8 pad_0x108[0x38];
    UnkPerParticle_l173fa4<UnkColor_l173fa4> color;  // 0x140
    u8 pad_0x158[0x10];
    u32 alpha;  // 0x168
    u8 pad_0x16c[0x1c];
    UnkPerParticle_l173fa4<CVector2D> uvPivot;  // 0x188
    u8 pad_0x198[0x10];
    UnkPerParticle_l173fa4<f32> angle;  // 0x1a8
    u8 pad_0x1b8[0x10];
    UnkPerParticle_l173fa4<CVector2D> uvScale;  // 0x1c8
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
static_assert(__builtin_offsetof(UnkEmitter_l173fa4, sizeB) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l173fa4, color) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l173fa4, alpha) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l173fa4, uvPivot) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l173fa4, angle) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l173fa4, uvScale) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l173fa4, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l173fa4, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l173fa4, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l173fa4, field_0x43a) == 0x43a, "layout");

struct UnkVertex_l173fa4 {
    f32 pos[3];
    f32 uv[2];
    u32 color[4];
};

struct UnkQuad_l173fa4 {
    UnkVertex_l173fa4 v[4];
};

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

void fn_7100173fa4(UnkEmitter_l173fa4* self, const base::math::Vector3& dir) {
    UnkQuad_l173fa4* quads = (UnkQuad_l173fa4*)g_unk_716e34c3d0;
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
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&up, &self->rotation, &side, &fwd);

    s32 flags = self->sizeFlags;
    // How much the sum and the product of the two sizes count, per axis.
    f32 add = flags & 2;
    f32 sumScaleX = self->scaleX * add;
    f32 sumScaleY = self->scaleY * add;
    f32 mul = flags & 1;
    f32 productScaleX = self->scaleX * mul;
    f32 productScaleY = self->scaleY * mul;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 index = indices[i];
        UnkQuad_l173fa4& q = quads[i];

        const CVector3D& sizeA = self->sizeA.Get(index);
        const CVector3D& sizeB = self->sizeB.Get(index);
        const CVector3D& pos = self->positions[index];
        f32 height = sumScaleY * (sizeA.y + sizeB.y) + productScaleY * (sizeA.y * sizeB.y);
        f32 width = sumScaleX * (sizeA.x + sizeB.x) + productScaleX * (sizeA.x * sizeB.x);
        f32 rx = fwd.x * width;
        f32 ry = fwd.y * width;
        f32 rz = width * fwd.z;
        f32 dx = height * side.x;
        f32 dy = height * side.y;
        f32 dz = height * side.z;

        for (u32 k = 0; k < 4; ++k) {
            q.v[k].pos[0] = pos.x + rx * self->corners[k].x + dx * self->corners[k].y;
            q.v[k].pos[1] = pos.y + ry * self->corners[k].x + dy * self->corners[k].y;
            q.v[k].pos[2] = pos.z + rz * self->corners[k].x + dz * self->corners[k].y;
        }

        const UnkColor_l173fa4& color = self->color.value;
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = self->alpha;

        // The texture's corners, turned by the particle's angle about its pivot.
        const CVector2D& pivot = self->uvPivot.Get(indices[i]);
        const CVector2D& scale = self->uvScale.Get(indices[i]);
        f32 angle = self->angle.Get(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 sin_half = s * 0.5f;
        f32 sin_neg_half = s * -0.5f;
        f32 cos_half = c * 0.5f;
        f32 cos_neg_half = c * -0.5f;
        q.v[0].uv[0] = scale.x * (cos_half - sin_half - pivot.x) + 0.5f;
        q.v[0].uv[1] = (sin_neg_half + cos_neg_half - pivot.y) * scale.y + 0.5f;
        q.v[1].uv[0] = (cos_neg_half - sin_half - pivot.x) * scale.x + 0.5f;
        q.v[1].uv[1] = (sin_half + cos_neg_half - pivot.y) * scale.y + 0.5f;
        q.v[2].uv[0] = (cos_half - sin_neg_half - pivot.x) * scale.x + 0.5f;
        q.v[2].uv[1] = (sin_neg_half + cos_half - pivot.y) * scale.y + 0.5f;
        q.v[3].uv[0] = (cos_neg_half - sin_neg_half - pivot.x) * scale.x + 0.5f;
        q.v[3].uv[1] = (sin_half + cos_half - pivot.y) * scale.y + 0.5f;
    }
}
