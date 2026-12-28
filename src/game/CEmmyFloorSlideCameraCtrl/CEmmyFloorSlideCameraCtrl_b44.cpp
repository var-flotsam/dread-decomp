// CEmmyFloorSlideCameraCtrl (tools/tu_map.py; the name from reflection): the constructor (the base
// constructor fn_71010ed044, the vtable, the slide slots cleared, 0.3 at +0x1f8) and the start. Two
// state members are cleared, the position of the argument's node (+0x20, fn_7100206154) and the
// vector at +0xb4 of its definition (+0x130) go to the current (+0x68, +0x74), start (+0x38, +0x44)
// and slide (+0x1dc, +0x1e8) slots, then the base step runs (fn_71010ed98c, as in
// src/game/CFixedCameraCtrl/CFixedCameraCtrl_b40.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraCtrl.h"
#include "game/CEmmyFloorSlideCameraCtrl.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkBase_7100763ed4;

struct UnkFixedCamera_fc;
struct UnkArg_fc;

struct UnkSlideDef_b44a2 {
    u8 pad_0x0[0xb4];
    base::math::Vector3 dir;
};

struct UnkSlideArg_b44a2 {
    u8 pad_0x0[0x20];
    UnkXformNode node;  // 0x20
    UnkSlideDef_b44a2* def;  // 0x130
};

struct UnkSlideCamera_b44a2 {
    void** vtable;
    u8 pad_0x8[0x20];
    u32 priority;
    u8 pad_0x2c[0x9];
    bool remove_when_replaced;
    u8 pad_0x36[0x2];
    base::math::Vector3 start_pos;  // 0x38
    base::math::Vector3 start_dir;  // 0x44
    u8 pad_0x50[0x18];
    base::math::Vector3 pos;  // 0x68
    base::math::Vector3 dir;  // 0x74
    u8 pad_0x80[0x158];
    bool field_0x1d8;
    u8 pad_0x1d9[3];
    base::math::Vector3 slide_pos;  // 0x1dc
    base::math::Vector3 slide_dir;  // 0x1e8
    u32 field_0x1f4;
    f32 field_0x1f8;
};

void CEmmyFloorSlideCameraCtrl_Construct(UnkSlideCamera_b44a2* self) {
    fn_71010ed044(reinterpret_cast<UnkBase_7100763ed4*>(self));
    self->field_0x1d8 = false;
    self->vtable = g_unk_7101a72188 + 2;
    self->slide_pos.x = 0.0f;
    self->slide_pos.y = 0.0f;
    self->slide_pos.z = 0.0f;
    self->slide_dir.x = 0.0f;
    self->slide_dir.y = 0.0f;
    self->slide_dir.z = 0.0f;
    self->priority = 3;
    self->remove_when_replaced = true;
    self->field_0x1f4 = 0;
    self->field_0x1f8 = 0.3f;
}

void fn_71007d32d4(UnkSlideCamera_b44a2* self, UnkSlideArg_b44a2* arg) {
    self->field_0x1d8 = false;
    self->field_0x1f4 = 0;
    base::math::Vector3 pos = fn_7100206154(&arg->node);
    self->pos = pos;
    self->start_pos = pos;
    self->slide_pos = pos;
    self->dir = arg->def->dir;
    self->start_dir = self->dir;
    self->slide_dir = self->dir;
    fn_71010ed98c(reinterpret_cast<UnkFixedCamera_fc*>(self), reinterpret_cast<UnkArg_fc*>(arg), 1);
}
