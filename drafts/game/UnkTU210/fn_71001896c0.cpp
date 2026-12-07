// Unit 210 (a GPU particle system's emitters): writes four camera-facing vertices per live particle
// into the shared vertex buffer; this variant has a per-particle rotation, colour and UV scale and one UV angle and offset.
// Names and layouts are placeholders.
#include <math.h>

#include <nn/util/util_MathTypes.h>

#include "base/math/CVector.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkOwner_710016fa84;
void fn_710016fa84(UnkOwner_710016fa84* self, const base::math::CVector3D* up,
                   const base::math::CVector3D* rot, base::math::CVector3D* side,
                   base::math::CVector3D* fwd);

struct UnkVec2f_l1896c0 {
    f32 x, y;
};

// One per-particle attribute: its default value and the per-particle values (null when unused).
template <class T>
struct UnkParticleAttr_l1896c0 {
    u8 pad_0x0[0x10];
    T value;
    T* data;

    const T& Get(u32 particle) const { return data ? data[particle] : value; }
};

struct UnkEmitter_l1896c0 {
    u8 pad_0x0[0x68];
    UnkParticleAttr_l1896c0<base::math::CVector3D> position;          // 0x68
    UnkParticleAttr_l1896c0<base::math::CVector3D> rotation;          // 0x90
    UnkParticleAttr_l1896c0<base::math::CVector3D> size;              // 0xb8
    UnkParticleAttr_l1896c0<base::math::CVector3D> size_scale;        // 0xe0
    UnkParticleAttr_l1896c0<base::math::CVector3D> field_0x108;
    UnkParticleAttr_l1896c0<base::math::CVector3D> color;             // 0x130
    UnkParticleAttr_l1896c0<f32> alpha;                  // 0x158
    UnkParticleAttr_l1896c0<UnkVec2f_l1896c0> uv_offset; // 0x178
    UnkParticleAttr_l1896c0<f32> uv_angle;               // 0x198
    UnkParticleAttr_l1896c0<UnkVec2f_l1896c0> uv_scale;  // 0x1b8
    u8 pad_0x1d8[0x348 - 0x1d8];
    s32 size_mode;  // 0x348: bit 0 multiplies the two sizes, bit 1 adds them
    UnkVec2f_l1896c0 corners[4];  // 0x34c
    u8 pad_0x36c[0x374 - 0x36c];
    f32 size_x;  // 0x374
    f32 size_y;  // 0x378
    u8 pad_0x37c[0x390 - 0x37c];
    u32 count;  // 0x390
    u8 pad_0x394[4];
    u32* indices;  // 0x398
    u8 pad_0x3a0[0x3f0 - 0x3a0];
    base::math::Matrix44 matrix;  // 0x3f0
    u8 pad_0x430[0xa];
    bool field_0x43a;
};
static_assert(__builtin_offsetof(UnkEmitter_l1896c0, uv_scale) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1896c0, indices) == 0x398, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l1896c0, field_0x43a) == 0x43a, "layout");

struct UnkParticleVertex_l1896c0 {
    nn::util::Float3 pos;
    nn::util::Float2 uv;
    nn::util::Float4 color;
};

struct UnkParticleQuad_l1896c0 {
    UnkParticleVertex_l1896c0 v[4];
};

void fn_71001896c0(UnkEmitter_l1896c0* self, const base::math::CVector3D& view) {
    UnkParticleQuad_l1896c0* out = static_cast<UnkParticleQuad_l1896c0*>(g_unk_716e34c3d0);
    base::math::CVector3D side(0.0f, 0.0f, 0.0f);
    base::math::CVector3D fwd(0.0f, 0.0f, 0.0f);
    s32 mode = self->size_mode;
    f32 size_x = self->size_x;
    f32 size_y = self->size_y;
    base::math::CVector3D dir = view;
    if (!self->field_0x43a) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    }

    // The UV of each corner, rotated by the emitter's UV angle about the texture's centre.
    f32 angle = self->uv_angle.value;
    f32 s = sinf(angle);
    f32 c = cosf(angle);

    u32 count = self->count;
    f32 add = mode & 2;
    f32 mul = mode & 1;
    f32 add_x = size_x * add;
    f32 add_y = size_y * add;
    f32 mul_x = size_x * mul;
    f32 mul_y = size_y * mul;
    f32 u0 = c * 0.5f - s * 0.5f;
    f32 v0 = s * -0.5f + c * -0.5f;
    f32 u1 = c * -0.5f - s * 0.5f;
    f32 v1 = s * 0.5f + c * -0.5f;
    f32 u2 = c * 0.5f - s * -0.5f;
    f32 v2 = s * -0.5f + c * 0.5f;
    f32 u3 = c * -0.5f - s * -0.5f;
    f32 v3 = s * 0.5f + c * 0.5f;
    const UnkVec2f_l1896c0& offset = self->uv_offset.value;
    u0 -= offset.x;
    v0 -= offset.y;
    u1 -= offset.x;
    v1 -= offset.y;
    u2 -= offset.x;
    v2 -= offset.y;
    u3 -= offset.x;
    v3 -= offset.y;

    if (count == 0) {
        return;
    }
    s32 i = 0;
    do {
        UnkParticleVertex_l1896c0* v = out[i].v;
        const u32* indices = self->indices;

        const base::math::CVector3D& a = self->size.Get(indices[i]);
        const base::math::CVector3D& b = self->size_scale.Get(indices[i]);
        const base::math::CVector3D& rot = self->rotation.Get(indices[i]);
        const base::math::CVector3D& p = self->position.data[indices[i]];
        f32 w = add_x * (a.x + b.x) + mul_x * (a.x * b.x);
        f32 h = add_y * (a.y + b.y) + mul_y * (a.y * b.y);
        fn_710016fa84(reinterpret_cast<UnkOwner_710016fa84*>(self),
                      reinterpret_cast<const base::math::CVector3D*>(&dir),
                      reinterpret_cast<const base::math::CVector3D*>(&rot),
                      reinterpret_cast<base::math::CVector3D*>(&side),
                      reinterpret_cast<base::math::CVector3D*>(&fwd));
        base::math::CVector3D across(fwd.x * w, fwd.y * w, fwd.z * w);
        base::math::CVector3D up(side.x * h, side.y * h, side.z * h);
        for (int k = 0; k < 4; ++k) {
            const UnkVec2f_l1896c0& corner = self->corners[k];
            v[k].pos.x = p.x + across.x * corner.x + up.x * corner.y;
            v[k].pos.y = p.y + across.y * corner.x + up.y * corner.y;
            v[k].pos.z = p.z + across.z * corner.x + up.z * corner.y;
        }

        const base::math::CVector3D& color = self->color.Get(indices[i]);
        const f32& alpha = self->alpha.value;
        v[0].color.x = v[1].color.x = v[2].color.x = v[3].color.x = color.x;
        v[0].color.y = v[1].color.y = v[2].color.y = v[3].color.y = color.y;
        v[0].color.z = v[1].color.z = v[2].color.z = v[3].color.z = color.z;
        v[0].color.w = v[1].color.w = v[2].color.w = v[3].color.w = alpha;

        const UnkVec2f_l1896c0& scale = self->uv_scale.Get(indices[i]);
        v[0].uv.x = u0 * scale.x + 0.5f;
        v[0].uv.y = v0 * scale.y + 0.5f;
        v[1].uv.x = u1 * scale.x + 0.5f;
        v[1].uv.y = v1 * scale.y + 0.5f;
        v[2].uv.x = u2 * scale.x + 0.5f;
        v[2].uv.y = v2 * scale.y + 0.5f;
        v[3].uv.x = u3 * scale.x + 0.5f;
        v[3].uv.y = v3 * scale.y + 0.5f;
    } while (++i < (s32)count);
}
