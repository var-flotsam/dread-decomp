// Unit 266: rebuilds a camera's view and projection from its parameter block, then stores them in its
// target's view, or gives the target the parameters through its setters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU178.h"
#include "game/UnkTU244.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CopyMatrix;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkVec3_197;
struct UnkMatrix44_197 {
    f32 m[16];

    UnkMatrix44_197& operator=(const UnkMatrix44_197& other) {
        for (u32 i = 0; i < 16; ++i)
            m[i] = other.m[i];
        return *this;
    }
};
struct UnkLookAtView;
struct UnkGfxOwner_l1e7ec4;
struct UnkCollector_l1e7ec4;
UnkMatrix44_197 fn_71000797b4(const UnkVec3_197* a, const UnkVec3_197* b, const UnkVec3_197* c);
UnkMat4f MakePerspectiveFovMatrix(f32 fov, f32 aspect, f32 near_z, f32 far_z);
void fn_710015bef0(Matrix44* view, f32 value);  // empty
void fn_71001b8098(UnkLookAtView* view, f32 fov, f32 near_dist, f32 far_dist);
bool fn_71001d70ac(UnkGfxOwner_l1e7ec4* self);
void fn_71001e7ec4(UnkCollector_l1e7ec4* self);

// A matrix that is copied one word at a time.
struct UnkMatrix_l1e7a18 : Matrix44 {
    UnkMatrix_l1e7a18(const Matrix44& other) { CopyMatrix(this, other); }
    UnkMatrix_l1e7a18(const UnkMatrix_l1e7a18& other) { CopyMatrix(this, other); }
};

inline const UnkVec3_197* AsVec3_l1e7a18(const Vector3& v) {
    return reinterpret_cast<const UnkVec3_197*>(&v);
}

struct UnkCamParams_l1e7a18 {
    u8 pad_0x0[0x24];
    base::math::Vector3 pos;  // 0x24
    base::math::Vector3 dir;  // 0x30
    u8 pad_0x3c[0x40];
    f32 field_0x7c;  // with 0x80, the far distance when 0x12c gives none
    f32 field_0x80;
    f32 field_0x84;  // with 0x88, the field of view in degrees
    f32 field_0x88;
    u8 pad_0x8c[0x9c];
    f32 near_0x128;
    f32 far_0x12c;

    f32 Fov() const { return Larger(field_0x84, field_0x88); }
    f32 Range() const { return Larger(field_0x7c, field_0x80); }

private:
    // `b` when it is above `a`, else just above `a`.
    static f32 Larger(f32 a, f32 b) { return a < b ? b : a + 0.001f; }
};

struct UnkCamHolder_l1e7a18 {
    u8 pad_0x0[0x78];
    UnkCamParams_l1e7a18* params;  // 0x78
};

struct UnkCamView_l1e7a18 {
    u8 pad_0x0[0x20];
    base::math::Matrix44 view;        // 0x20
    base::math::Matrix44 projection;  // 0x60
    base::math::Vector3 pos;            // 0xa0
    f32 field_0xac;
    bool field_0xb0;
};

struct UnkCamTarget_l1e7a18 {
    u8 pad_0x0[0x94];
    f32 field_0x94;
    u8 pad_0x98[0xd8];
    UnkCamView_l1e7a18* view;  // 0x170
    u8 pad_0x178[0x168];
    bool flag_0x2e0;
};

struct UnkCamGfx_l1e7a18 {
    u8 pad_0x0[0x3183660];
    bool field_0x3183660;
};

struct UnkCamera_l1e7a18 {
    u8 pad_0x0[0x10];
    UnkCamHolder_l1e7a18* holder;  // 0x10
    u8 pad_0x18[0x54];
    base::math::Matrix44 matrix;  // 0x6c
    u8 pad_0xac[0xc];
    f32 near_0xb8;
    f32 far_0xbc;
    u8 pad_0xc0[0x8];
    bool flag_0xc8;
    u8 pad_0xc9[7];
    UnkCamTarget_l1e7a18* target;  // 0xd0
    u8 pad_0xd8[0x50];
    UnkCamGfx_l1e7a18* gfx;  // 0x128
};

struct UnkLightOwner_l1e7764;
bool fn_71001e7a18(UnkLightOwner_l1e7764* owner) {
    UnkCamera_l1e7a18* self = reinterpret_cast<UnkCamera_l1e7a18*>(owner);
    Vector3 eye(0.0f, 0.0f, 0.0f);
    self->near_0xb8 = 0.0f;
    self->far_0xbc = 1.0f;
    UnkCamView_l1e7a18* out = self->target->view;
    out->field_0xb0 = false;
    const UnkCamParams_l1e7a18* params = self->holder->params;

    f32 fov = params->Fov() * 0.017453292f;
    f32 near_z = params->near_0x128;
    f32 far_z = params->far_0x12c;
    near_z = near_z > 0.0f ? near_z : 20.0f;
    self->near_0xb8 = near_z;
    if (!(far_z > 0.0f))
        far_z = params->Range();
    self->far_0xbc = far_z;
    if (self->far_0xbc < self->near_0xb8)
        self->far_0xbc = 50000.0f;

    eye = params->pos;
    Vector3 offset = params->dir;
    f32 distance = self->far_0xbc;
    offset.x *= distance;
    offset.y *= distance;
    offset.z *= distance;
    Vector3 at = offset + eye;

    UnkMatrix_l1e7a18 view = reinterpret_cast<const Matrix44&>(static_cast<const UnkMatrix44_197&>(
        fn_71000797b4(AsVec3_l1e7a18(eye), AsVec3_l1e7a18(at), AsVec3_l1e7a18(Vector3(0.0f, 1.0f, 0.0f)))));
    UnkMatrix_l1e7a18 projection = reinterpret_cast<const Matrix44&>(
        static_cast<const UnkMat4f&>(MakePerspectiveFovMatrix(fov, 1.0f, self->near_0xb8, self->far_0xbc)));
    UnkMatrix_l1e7a18 pass_view = view;
    UnkMatrix_l1e7a18 pass_projection = projection;
    fn_710015bef0(&pass_view, 1.0f);
    fn_710015bf00(false, reinterpret_cast<UnkFlipState_b0151*>(&pass_projection));
    CopyMatrix(&self->matrix, fn_71000127c8(pass_projection, pass_view));
    fn_7100077bbc(reinterpret_cast<UnkMat4f*>(&self->matrix));

    if (!fn_71001d70ac(reinterpret_cast<UnkGfxOwner_l1e7ec4*>(self->gfx)) || self->flag_0xc8 || self->gfx->field_0x3183660) {
        out->pos = eye;
        out->field_0xac = 1.0f;
        CopyMatrix(&out->view, view);
        CopyMatrix(&out->projection, projection);
        out->field_0xb0 = false;
    } else {
        self->target->flag_0x2e0 = false;
        fn_71001ba980(reinterpret_cast<UnkXformTarget*>(self->target), &eye);
        self->target->view->field_0xb0 = false;
        fn_71001b8098(reinterpret_cast<UnkLookAtView*>(self->target), params->Fov(), self->near_0xb8, self->far_0xbc);
        fn_71001ba864(reinterpret_cast<UnkXformTarget*>(self->target), &at);
        self->target->field_0x94 = 1.0f;
        fn_71001ba374(reinterpret_cast<UnkXformTarget*>(self->target), 0.0f);
    }
    fn_71001e7ec4(reinterpret_cast<UnkCollector_l1e7ec4*>(self));
    return true;
}
