// CEmmyFloorSlideCameraCtrl: its constructor (fn_71007d3700). The camera controller base constructor
// fn_71010ed044, the vtable, a cleared flag at +0x1d8 and 24 bytes at +0x1dc, 3 at +0x28, a set flag at
// +0x35, the floats 0 and 0.3 at +0x1f4, then the class-entry pass of base::core::CBaseObject
// (fn_7100023854).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "base/math/Vector3.h"
#include "game/CCameraCtrl.h"
#include "game/CEmmyFloorSlideCameraCtrl.h"
#include "types.h"

struct UnkNode;
struct UnkBase_7100763ed4;

struct UnkEmmyFloorSlideCameraCtrl {
    void** vtable;
    u8 pad_0x8[0x20];
    u32 priority;
    u8 pad_0x2c[9];
    bool remove_when_replaced;
    u8 pad_0x36[0x1a2];
    bool field_0x1d8;
    u8 pad_0x1d9[3];
    base::math::Vector3 field_0x1dc;
    base::math::Vector3 field_0x1e8;
    f32 field_0x1f4;
    f32 field_0x1f8;
};

void fn_71007d3700(UnkEmmyFloorSlideCameraCtrl* self) {
    fn_71010ed044(reinterpret_cast<UnkBase_7100763ed4*>(self));
    self->vtable = g_unk_7101a72188 + 2;
    self->field_0x1d8 = false;
    self->field_0x1dc.x = 0.0f;
    self->field_0x1dc.y = 0.0f;
    self->field_0x1dc.z = 0.0f;
    self->field_0x1e8.x = 0.0f;
    self->field_0x1e8.y = 0.0f;
    self->field_0x1e8.z = 0.0f;
    self->priority = 3;
    self->remove_when_replaced = true;
    self->field_0x1f4 = 0.0f;
    self->field_0x1f8 = 0.3f;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
