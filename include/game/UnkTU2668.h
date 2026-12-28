#pragma once

// UnkTU2668: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2668,
// 0x710109c64c-0x710109d670). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct lua_State;
struct UnkLuaScratchStack;

void fn_710109d0a0();
void fn_710109c9e0();  // Pops the scratch array the last run pushed (and frees it).
extern UnkLuaScratchStack g_unk_7172a025a0 __attribute__((visibility("hidden")));
extern lua_State* g_unk_7172a01d18;  // The game's Lua state.
s32 fn_710109cef0(lua_State* L, s32 nargs, s32 nresults, s32 errfunc);
bool fn_710109d390(void* name, void* arg, bool a, bool b);
s32 fn_710109d450(const char* format, ...);
s32 fn_710109d4f0(const char* format, ...);  // the same code as fn_710109d450, at another address
