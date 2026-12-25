#pragma once

// UnkTU1501: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1501,
// 0x71009dc3bc-0x71009f16a8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "game/ActionInsertRequest.h"
#include "types.h"

struct UnkAccessTarget_la70e48;
struct UnkSamusMovement_b45a2;
struct UnkSamusMovementB47;
struct UnkMovement_l9b3df0;
struct UnkGroundRequest_ovb0138;
struct UnkGroundPlayer_b52;
struct UnkMove_b152;
struct UnkSamusSettings;
struct UnkFlagged;
struct UnkHelper;
struct UnkSamusMovement;
struct UnkGroundMovement_ovb0138;
struct UnkSamusMovementUpdate;
struct UnkSamusMovement_l9e13b4;
bool fn_71009e6434(UnkHelper* helper);
bool fn_71009e75e8(UnkFlagged*);
bool fn_71009e6f9c(UnkHelper* helper);
s32 fn_71009e8590(UnkFlagged* object);
void fn_71009e0160(UnkSamusMovement* self, bool flag, f32 dt);
bool fn_71009e1390(void* obj);
void fn_71009e4598(UnkSamusMovementUpdate* self);
bool fn_71009e84e4(char* self);
void fn_71009e85f4(void* self, bool flag);
bool fn_71009eaa88(void* movement);
// A test on the movement while it moves (its callers leave s0 holding no argument).
bool fn_71009ea3e4(UnkSamusMovement* self);
extern UnkSamusSettings g_tunable_samus_movement;
extern u8 g_unk_7172740ff0 __attribute__((visibility("hidden")));
// Clears the movement's air state on landing, stops the gun and lets the spin jump reset the animation.
void fn_71009ea070(UnkGroundMovement_ovb0138* movement);
f32 fn_71009e754c(UnkMove_b152* self);
bool fn_71009e12d0(void*);
bool fn_71009e1fd4(UnkGroundPlayer_b52* player);
base::math::Vector3 fn_71009ebe68(UnkHelper* helper);
bool fn_71009e1310(void* self);
bool fn_71009e8524(void*);
bool fn_71009e9bb8(UnkSamusMovement_l9e13b4* movement);
// Applies gravity to the movement's velocity while airborne.
void fn_71009e29ec(UnkSamusMovement_l9e13b4* movement, const base::math::Vector3* normal);
bool fn_71009ed058(UnkGroundMovement_ovb0138* movement, UnkGroundRequest_ovb0138* req);
ActionInsertRequest fn_71009ed9bc(UnkMovement_l9b3df0* movement, bool flag);
bool fn_71009ebe04(UnkSamusMovementB47* self);
struct UnkMagnetMovement_l9a8ba4;
bool fn_71009e9fe0(UnkMagnetMovement_l9a8ba4* movement);
void fn_71009e8664(UnkAccessTarget_la70e48* movement);
void fn_71009e9acc(UnkSamusMovement_b45a2* self);
