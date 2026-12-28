#pragma once

// CCameraCtrl: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2693,
// 0x71010ecae0-0x71010eee90). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCam_l450950;
struct UnkArg_fc;
struct UnkBase_7100763ed4;
struct UnkChozoCommanderDropCameraCtrl;
struct UnkFixedCamera_fc;
struct UnkGrabCameraCtrl;
void fn_71010ed044(UnkBase_7100763ed4*);
struct UnkCamCtrl_l0ee8bc;
struct UnkCamObject_l0ee8bc;
// Applies a blend time (a negative one: no blend) to the target's camera objects; returns the one it stopped at.
UnkCamObject_l0ee8bc* fn_71010ee8bc(UnkCamCtrl_l0ee8bc* self, f32 time);
void fn_71010ed98c(UnkFixedCamera_fc* self, UnkArg_fc* arg, u32 flag);
void fn_71010edd64(UnkGrabCameraCtrl* self);  // Derived classes call it as their base's deactivation.
void fn_71010ee17c(UnkChozoCommanderDropCameraCtrl* self);  // The camera-controller base's step.
void fn_71010ed948(UnkCam_l450950* camera, void* owner, bool flag);
extern char g_unk_7101cb1720[];
