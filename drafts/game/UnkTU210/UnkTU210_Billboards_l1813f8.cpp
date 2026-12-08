// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, for emitters with one size and texture pivot and a per-particle colour,
// alpha, angle and texture scale. Names and layouts are placeholders.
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
struct UnkPerParticle_l1813f8 {
    T value;
    T* values;
    const T& Get(u32 i) const { return values ? values[i] : value; }
};

struct UnkColor_l1813f8 {
    u32 rgb[3];
};

struct UnkEmitter_l1813f8 {
    u8 pad_0x0[0x88];
    CVector3D* positions;  // 0x88
    u8 pad_0x90[0x10];
    CVector3D rotation;  // 0xa0
    u8 pad_0xac[0x1c];
    UnkPerParticle_l1813f8<CVector3D> sizeA;  // 0xc8
    u8 pad_0xe0[0x10];
    UnkPerParticle_l1813f8<CVector3D> sizeB;  // 0xf0
    u8 pad_0x108[0x38];
    UnkPerParticle_l1813f8<UnkColor_l1813f8> color;  // 0x140
    u8 pad_0x158[0x10];
    UnkPerParticle_l1813f8<u32> alpha;  // 0x168
    u8 pad_0x178[0x10];
    CVector2D uvPivot;  // 0x188
    u8 pad_0x190[0x18];
    UnkPerParticle_l1813f8<f32> angle;  // 0x1a8
    u8 pad_0x1b8[0x10];
    UnkPerParticle_l1813f8<CVector2D> uvScale;  // 0x1c8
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
static_assert(__builtin_offsetof(UnkEmitter_l1813f8, sizeA) == 0xc8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1813f8, sizeB) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1813f8, color) == 0x140, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1813f8, alpha) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1813f8, uvPivot) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1813f8, angle) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1813f8, uvScale) == 0x1c8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1813f8, sizeFlags) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1813f8, count) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1813f8, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1813f8, field_0x43a) == 0x43a, "layout");

struct UnkVertex_l1813f8 {
    CVector3D pos;
    CVector2D uv;
    u32 color[4];
};

struct UnkQuad_l1813f8 {
    UnkVertex_l1813f8 v[4];
};

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd);

// One corner's position: the particle's position moved by the corner offset.
inline void SetPos_l1813f8(UnkVertex_l1813f8* vertex, const CVector3D& corner, const CVector3D& pos) {
    vertex->pos.x = corner.x + pos.x;
    vertex->pos.y = corner.y + pos.y;
    vertex->pos.z = corner.z + pos.z;
}

void fn_71001813f8(UnkEmitter_l1813f8* self, const base::math::Vector3& dir) {
    UnkQuad_l1813f8* quads = (UnkQuad_l1813f8*)g_unk_716e34c3d0;
    CVector3D side;
    side.x = 1.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 1.0f;
    fwd.z = 0.0f;
    base::math::Vector3 up = dir;
    if (!self->field_0x43a) {
        up = TransformDirectionByMatrix3x3(self->field_0x3f0, up);
        f32 inv = 1.0f / (sqrtf(up.x * up.x + up.y * up.y + up.z * up.z) + 0.0001f);
        up.x = up.x * inv;
        up.y = inv * up.y;
        up.z = inv * up.z;
    }
    f32 size_x = self->scaleX;
    f32 size_y = self->scaleY;
    s32 flags = self->sizeFlags;
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&up, &self->rotation, &side, &fwd);

    f32 add = flags & 2;
    f32 mul = flags & 1;
    const CVector3D& a = self->sizeA.value;
    const CVector3D& b = self->sizeB.value;
    f32 sum_x = a.x + b.x;
    f32 sum_y = a.y + b.y;
    f32 prod_x = a.x * b.x;
    f32 prod_y = a.y * b.y;
    f32 add_x = size_x * add;
    f32 add_y = size_y * add;
    f32 mul_x = size_x * mul;
    f32 mul_y = size_y * mul;
    f32 fx = add_x * sum_x + mul_x * prod_x;
    f32 fy = add_y * sum_y + mul_y * prod_y;

    CVector3D right;
    right.x = fwd.x * fx;
    right.y = fx * fwd.y;
    right.z = fx * fwd.z;
    CVector3D down;
    down.x = fy * side.x;
    down.y = fy * side.y;
    down.z = fy * side.z;
    CVector3D corner0 = right * self->corners[0].x + down * self->corners[0].y;
    CVector3D corner1 = right * self->corners[1].x + down * self->corners[1].y;
    CVector3D corner2 = right * self->corners[2].x + down * self->corners[2].y;
    CVector3D corner3 = right * self->corners[3].x + down * self->corners[3].y;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        UnkQuad_l1813f8* quad = &quads[i];
        const CVector3D& pos = self->positions[indices[i]];
        SetPos_l1813f8(&quad->v[0], corner0, pos);
        SetPos_l1813f8(&quad->v[1], corner1, pos);
        SetPos_l1813f8(&quad->v[2], corner2, pos);
        SetPos_l1813f8(&quad->v[3], corner3, pos);

        const UnkColor_l1813f8& color = self->color.Get(indices[i]);
        const u32& alpha = self->alpha.Get(indices[i]);
        quad->v[0].color[0] = quad->v[1].color[0] = quad->v[2].color[0] = quad->v[3].color[0] = color.rgb[0];
        quad->v[0].color[1] = quad->v[1].color[1] = quad->v[2].color[1] = quad->v[3].color[1] = color.rgb[1];
        quad->v[0].color[2] = quad->v[1].color[2] = quad->v[2].color[2] = quad->v[3].color[2] = color.rgb[2];
        quad->v[0].color[3] = quad->v[1].color[3] = quad->v[2].color[3] = quad->v[3].color[3] = alpha;

        // The texture's corners, turned by the particle's angle about the pivot.
        const CVector2D& scale = self->uvScale.Get(indices[i]);
        f32 angle = self->angle.Get(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 sin_half = s * 0.5f;
        f32 sin_neg_half = s * -0.5f;
        f32 cos_half = c * 0.5f;
        f32 cos_neg_half = c * -0.5f;
        quad->v[0].uv.x = scale.x * (cos_half - sin_half - self->uvPivot.x) + 0.5f;
        quad->v[0].uv.y = (sin_neg_half + cos_neg_half - self->uvPivot.y) * scale.y + 0.5f;
        quad->v[1].uv.x = (cos_neg_half - sin_half - self->uvPivot.x) * scale.x + 0.5f;
        quad->v[1].uv.y = (sin_half + cos_neg_half - self->uvPivot.y) * scale.y + 0.5f;
        quad->v[2].uv.x = (cos_half - sin_neg_half - self->uvPivot.x) * scale.x + 0.5f;
        quad->v[2].uv.y = (sin_neg_half + cos_half - self->uvPivot.y) * scale.y + 0.5f;
        quad->v[3].uv.x = (cos_neg_half - sin_neg_half - self->uvPivot.x) * scale.x + 0.5f;
        quad->v[3].uv.y = (sin_half + cos_half - self->uvPivot.y) * scale.y + 0.5f;
    }
}
