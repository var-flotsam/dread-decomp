#pragma once

// UnkTU1442: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1442,
// 0x7100969ff4-0x710097061c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkVec2f_A5;
struct UnkUnit1442Turn;
void fn_710096b720(UnkUnit1442Turn* self);
void fn_710096b8fc(char* self);
UnkVec2f_A5 fn_710096ee98(void* source);
void fn_710096cdec(char* self, bool flag);
void fn_710096d788(char* self, __attribute__((noescape)) u64* a, char* list, __attribute__((noescape)) u32* out, bool flag);
extern void* g_unk_7101a85218[];
