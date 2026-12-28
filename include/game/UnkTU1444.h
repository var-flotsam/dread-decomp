#pragma once

// UnkTU1444: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1444,
// 0x71009714bc-0x71009754a4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkUnit1444_o0309;
struct UnkUnit1444_Event;
void fn_7100974798(UnkUnit1444_Event* self, u32 mode);
bool fn_7100971ee8(UnkUnit1444_Event* self);
struct UnkUnit1444_l973f30;
// Switches off the broadphase entries whose time the animation has passed.
void fn_7100973f30(UnkUnit1444_l973f30* self);
struct UnkCtorObject_l9714bc;
void fn_71009714bc(UnkCtorObject_l9714bc* self, u32 kind);  // The class's constructor.
extern void* g_unk_7101a853b8[];  // The class's vtable.
struct UnkUnit1444_l972fd8;
// Plays the owner's animation action that `name` names; `flag` picks the action's variants for a link taken
// in place. Not defined by hand.
bool fn_7100972fd8(UnkUnit1444_l972fd8* self, const base::global::CStrId& name, bool flag);
base::math::Vector3 fn_7100973658(UnkUnit1444_o0309* self);
