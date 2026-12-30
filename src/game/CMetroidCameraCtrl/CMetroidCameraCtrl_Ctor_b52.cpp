// Unit 1424 of tools/tu_map.py (CMetroidCameraCtrl): a camera controller's constructor,
// fn_7100934724. It runs the shared camera-controller base constructor (fn_7100763ed4), sets
// the vtable, sets its limits (-FLT_MAX/FLT_MAX pairs) and tunables, constructs a member at
// +0x310 (fn_710002f4e4) and sets three base fields.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "game/UnkMetroidCameraCtrl_7101a83ad0.h"
#include "types.h"

struct UnkMetroidCameraCtrl_b52;

void fn_7100934724(UnkMetroidCameraCtrl_b52* self) {
    auto* ctrl = new (self) UnkMetroidCameraCtrl_7101a83ad0;
    ctrl->field_0x28 = 1;  // the priority
    ctrl->field_0xa4 = 0;  // the update period
    ctrl->field_0x9c = 1;  // the update mode
}
