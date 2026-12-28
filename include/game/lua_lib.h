#pragma once

// lua_lib: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2618,
// 0x7100fbd320-0x7100fc17d0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

struct UnkTypedPair_ovb0016;
struct UnkGameObjectTyped_ovb0115;
struct UnkRcBinding_b0163;
struct lua_State;
s32 fn_7100fbd320(lua_State* L, UnkRcBinding_b0163* binding, u32 a, u32 b);
extern void* g_unk_7101cab638[] __attribute__((visibility("hidden")));
int fn_7100fbc4e0(lua_State* L, void* arg);
int fn_7100fbe7b0(lua_State* L, UnkGameObjectTyped_ovb0115* value, base::global::CStrId* name);
const base::reflection::CType* fn_7100fc036c();
char* fn_71010c1050(char* p0, u32 p1);
char* fn_7100fbc470(char* p0, u32 p1);
int fn_7101075ad0(lua_State* L, UnkGuiDisplayObject* object);
// The Lua value at `index` as a reflected value.
base::reflection::UnkReflValue fn_7100fbdfd0(lua_State* L, s32 index);
int fn_7100fbd670(lua_State* L, UnkTypedPair_ovb0016* value, base::global::CStrId* name);
