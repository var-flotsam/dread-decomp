#pragma once

// UnkTU2677: functions of this translation unit that other files call (tools/tu_map.py unit 2677,
// 0x71010bee20-0x71010c0fec). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdarg.h>

#include "types.h"

struct lua_State;
s32 fn_71010c0270(lua_State* L, const char* fmt, ...);

// Pushes the values `fmt` names (one letter each) and returns how many it pushed; the variadic front of
// fn_71010bf400, which takes them as a va_list.
int fn_71010c0b40(lua_State* L, const char* fmt, ...);

// Pushes the values `fmt` names from a va_list (one letter each) and returns how many it pushed.
s32 fn_71010bf400(lua_State* L, const char* fmt, va_list args);

// Calls the Lua function below its `nargs` arguments on the stack; an error message goes to `err`, the results to `out`
// (src/base/UnkLuaCall_b52.cpp).
s32 fn_71010c0cd0(lua_State* L, s32 nargs, char* err, u32 errSize, void* out);
s32 fn_71010c0d80(lua_State* L, s32 a, char* buf, u32 size, void* x, void* y);
s32 fn_71010c0ad0(lua_State* L, int first, bool, const char* format, ...);
s32 fn_71010c0bb0(lua_State* L, const char* str);
bool fn_71010c0e70(const char* name, const char* fmt, ...);
