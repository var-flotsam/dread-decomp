#pragma once

// CGameObject: functions of this translation unit that other files call (tools/tu_map.py unit 2650,
// 0x7101043684-0x7101044990). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct PropertyBag;
struct UnkCameraCtrl;
struct lua_State;
struct UnkCameraCtrl_ovb0049;
void fn_7101043934(UnkCameraCtrl_ovb0049*);  // Derived classes call it as their base's destructor.
void fn_7101043904(void*);  // Derived classes call it as their base's constructor.
bool fn_7101043a04(UnkCameraCtrl* controller, const char* name, lua_State* L, s32 mode);
void fn_710104418c(UnkCameraCtrl* self, PropertyBag* bag);
