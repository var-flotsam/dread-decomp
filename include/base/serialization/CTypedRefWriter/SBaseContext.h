#pragma once

// SBaseContext: functions of this translation unit that other files call (tools/tu_map.py unit 94,
// 0x71000efdb0-0x71000f3410). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "types.h"

struct UnkReadFrame_0108f0;
struct UnkReadTarget;
struct UnkTypedRefWriter_l0f21bc;
s32 fn_71000f17c8(UnkReadTarget* target, UnkReadFrame_0108f0* frame, u32 count);
u32 fn_71000f1c7c(char* target);
s32 fn_71000f1c94(UnkReadTarget* target, UnkReadFrame_0108f0* frame, const base::reflection::TypedValueRef* key, const base::reflection::CType* type, u32 version);
bool fn_71000f21bc(UnkTypedRefWriter_l0f21bc* self);
