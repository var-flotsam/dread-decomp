#pragma once

// CHyperBeamGun: functions of this translation unit that other files call (tools/tu_map.py unit 1305,
// 0x71008424e4-0x71008495a4). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct CHyperBeamGunState_ovb0127;
struct UnkHyperBeamGun_b56;

bool fn_7100845fac(void* beam);
s32 CHyperBeamGun_GetChargeBlockFlags(void* self);
void fn_7100843a50(char* self, bool on);
void fn_71008449ec(UnkHyperBeamGun_b56* self, bool a, bool b);
void* fn_7100846678(void* self, const void* path, u32 a, u32 b);
void fn_71008458f8(CHyperBeamGunState_ovb0127* self, bool flag);
char* fn_7100846e7c(char* p0, u32 p1);
