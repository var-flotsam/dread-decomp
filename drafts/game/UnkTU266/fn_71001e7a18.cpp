// Unit 266: rebuilds a camera's view and projection from its parameter block, then pushes them to its
// render target (or, when the target is not driven directly, through the target's setters).
// Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU244.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

base::math::Matrix44 fn_71000797b4(const base::math::CVector3D* eye, const base::math::CVector3D* at, const base::math::CVector3D* up);
UnkMat4f MakePerspectiveFovMatrix(f32 fov, f32 aspect, f32 near_z, f32 far_z);
void fn_710015bef0(f32 scale, base::math::Matrix44* m);
void fn_710015bf00(bool keep, base::math::Matrix44* m);
void fn_71001b8098(UnkXformTarget* target, f32 fov, f32 near_z, f32 far_z);
void fn_71001ba374(UnkXformTarget* target, f32 value);
void fn_71001e7ec4(struct UnkCamera_l1e7a18* self);

struct UnkCamParams_l1e7a18 {
    u8 pad_0x0[0x24];
    base::math::CVector3D pos;  // 0x24
    base::math::CVector3D dir;  // 0x30
    u8 pad_0x3c[0x40];
    f32 field_0x7c;
    f32 field_0x80;
    f32 fov_0x84;
    f32 fov_0x88;
    u8 pad_0x8c[0x9c];
    f32 near_0x128;
    f32 far_0x12c;
};

struct UnkCamHolder_l1e7a18 {
    u8 pad_0x0[0x78];
    UnkCamParams_l1e7a18* params;  // 0x78
};

struct UnkCamView_l1e7a18 {
    u8 pad_0x0[0x20];
    base::math::Matrix44 view;        // 0x20
    base::math::Matrix44 projection;  // 0x60
    base::math::CVector3D pos;            // 0xa0
    f32 w;                   // 0xac
    bool dirty;              // 0xb0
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
    bool on;  // 0x3183660
};

bool fn_71001d70ac(UnkCamGfx_l1e7a18* gfx);

struct UnkCamera_l1e7a18 {
    u8 pad_0x0[0x10];
    UnkCamHolder_l1e7a18* holder;  // 0x10
    u8 pad_0x18[0x54];
    base::math::Matrix44 matrix;  // 0x6c
    f32 near_z;          // 0xac
    u8 pad_0xb0[0x8];
    f32 near_0xb8;
    f32 far_0xbc;
    u8 pad_0xc0[0x8];
    bool flag_0xc8;
    u8 pad_0xc9[7];
    UnkCamTarget_l1e7a18* target;  // 0xd0
    u8 pad_0xd8[0x50];
    UnkCamGfx_l1e7a18* gfx;  // 0x128
};

bool fn_71001e7a18(UnkCamera_l1e7a18* self) {
    base::math::CVector3D eye(0.0f, 0.0f, 0.0f);
    base::math::CVector3D at;
    self->near_0xb8 = 0.0f;
    self->far_0xbc = 1.0f;
    UnkCamView_l1e7a18* out = self->target->view;
    out->dirty = false;
    UnkCamParams_l1e7a18* p = self->holder->params;

    f32 fov = p->fov_0x88;
    if (p->fov_0x84 < p->fov_0x88)
        fov = p->fov_0x88;
    else
        fov = p->fov_0x84 + 0.001f;
    f32 radians = fov * 0.017453292f;

    f32 near_in = p->near_0x128;
    f32 far_z = p->far_0x12c;
    f32 near_z = near_in > 0.0f ? near_in : 20.0f;
    self->near_0xb8 = near_z;
    if (!(far_z > 0.0f)) {
        far_z = p->field_0x7c < p->field_0x80 ? p->field_0x80 : p->field_0x7c + 0.001f;
    }
    far_z = far_z < near_z ? 50000.0f : far_z;
    self->far_0xbc = far_z;

    eye = p->pos;
    base::math::CVector3D dir = p->dir;
    at = base::math::CVector3D(dir.x * far_z + eye.x, dir.y * far_z + eye.y, dir.z * far_z + eye.z);
    base::math::CVector3D up(0.0f, 1.0f, 0.0f);

    base::math::Matrix44 view;
    base::math::CopyMatrix(&view, fn_71000797b4(&eye, &at, &up));
    UnkMat4f persp = MakePerspectiveFovMatrix(radians, 1.0f, self->near_0xb8, self->far_0xbc);
    base::math::Matrix44 proj;
    base::math::CopyMatrix(&proj, *reinterpret_cast<base::math::Matrix44*>(&persp));
    base::math::Matrix44 flipped;
    base::math::CopyMatrix(&flipped, proj);
    fn_710015bef0(1.0f, &proj);
    fn_710015bf00(false, &flipped);
    base::math::CopyMatrix(&self->matrix, fn_71000127c8(flipped, proj));
    fn_7100077bbc(reinterpret_cast<UnkMat4f*>(&self->matrix));

    if (fn_71001d70ac(self->gfx) && !self->flag_0xc8 && !self->gfx->on) {
        self->target->flag_0x2e0 = false;
        fn_71001ba980(reinterpret_cast<UnkXformTarget*>(self->target), &eye);
        self->target->view->dirty = false;
        f32 fov2 = p->fov_0x88;
        if (p->fov_0x84 < p->fov_0x88)
            fov2 = p->fov_0x88;
        else
            fov2 = p->fov_0x84 + 0.001f;
        fn_71001b8098(reinterpret_cast<UnkXformTarget*>(self->target), fov2, self->near_0xb8, self->far_0xbc);
        fn_71001ba864(reinterpret_cast<UnkXformTarget*>(self->target), &at);
        self->target->field_0x94 = 1.0f;
        fn_71001ba374(reinterpret_cast<UnkXformTarget*>(self->target), 0.0f);
    } else {
        out->pos = eye;
        base::math::CopyMatrix(&out->view, view);
        out->w = 1.0f;
        base::math::CopyMatrix(&out->projection, proj);
        out->dirty = false;
    }
    fn_71001e7ec4(self);
    return true;
}
