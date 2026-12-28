#pragma once

// CGun: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1302,
// 0x710083463c-0x7100837218). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSecondaryGun_l83b83c;
struct UnkSPBGun;
struct UnkPrimaryGun_A4_b76;
bool fn_7100835a14(UnkPrimaryGun_A4_b76* self);
extern char g_unk_7101a77980[];
void fn_710083593c(UnkSPBGun* self);
void fn_7100835940(UnkSPBGun* self);
void fn_71008359f4(UnkSecondaryGun_l83b83c* gun, f32 value);
