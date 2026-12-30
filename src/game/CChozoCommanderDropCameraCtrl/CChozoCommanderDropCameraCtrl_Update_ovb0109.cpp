// CChozoCommanderDropCameraCtrl (unit 1203 of tools/tu_map.py, reflection hint): the update. Before the
// controller's progress (+0x2c) reaches 0.85 it is the camera-boundary controller's (fn_71007643c0);
// after, the same steps as CAnimatedCameraCtrl's (fn_71010ea3e4,
// src/game/CAnimatedCameraCtrl/CAnimatedCameraCtrl_Lifecycle_ovb0101.cpp) without the target check:
// the placement copied on a reset, the boundaries applied (fn_7100764a50) when enabled, and the
// position kept at +0x270.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraBoundaryCtrl.h"
#include "game/UnkCamVec3Pair_71010ea3e4.h"
#include "game/UnkCamVec3_b0101.h"
#include "types.h"

struct UnkDropCameraCtrl_ovb0109 {
    u8 pad_0x0[0x2c];
    f32 progress;  // 0x2c
    u8 pad_0x30[0x8];
    UnkCamVec3Pair_71010ea3e4 field_0x38;  // a camera placement: a position and a direction
    u8 pad_0x50[0x18];
    UnkCamVec3Pair_71010ea3e4 field_0x68;  // another
    u8 pad_0x80[0x1b8];
    UnkCamVec3_b0101 field_0x238;
    u8 pad_0x244[0x20];
    bool field_0x264;
    u8 pad_0x265[0xb];
    UnkCamVec3_b0101 field_0x270;
};
static_assert(__builtin_offsetof(UnkDropCameraCtrl_ovb0109, field_0x270) == 0x270, "layout");

struct UnkAnimatedCameraCtrl_b0101;
// The camera-boundary controller's update (CCameraBoundaryCtrl unit).
void fn_71007643c0(UnkDropCameraCtrl_ovb0109* self, bool reset);

void fn_71007986ac(UnkDropCameraCtrl_ovb0109* self, bool reset) {
    if (!(self->progress >= 0.85f)) {
        fn_71007643c0(self, reset);
        return;
    }
    UnkCamVec3_b0101 from = self->field_0x238;
    f32 y = self->field_0x68.field_0x0.y;
    f32 x = self->field_0x68.field_0x0.x;
    f32 z = self->field_0x68.field_0x0.z;
    if (reset)
        self->field_0x38 = self->field_0x68;
    if (self->field_0x264) {
        UnkCamVec3_b0101 to(x, y, z);
        fn_7100764a50(reinterpret_cast<UnkAnimatedCameraCtrl_b0101*>(self), &from, &to, reset);
    }
    if (reset)
        self->field_0x38 = self->field_0x68;
    self->field_0x270 = self->field_0x68.field_0x0;
}
