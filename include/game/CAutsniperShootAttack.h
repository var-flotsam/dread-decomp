#pragma once

// CAutsniperShootAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 576,
// 0x71003d2cd0-0x71003d8d44). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSelf;
struct UnkSelf_71003d5a14;
struct UnkVec3;
struct UnkVec3_71003d5a14;
// The original's unit defines it, so the compiler knows it doesn't keep `v`; noescape says so here.
void fn_71003d5450(UnkSelf_71003d5a14* self, const UnkVec3_71003d5a14* __attribute__((noescape)) v, u32 a2);
extern void* g_unk_7101a2e5d0[];  // The attack's vtable.
struct UnkAutsniperSend_b58;
void fn_71003d3cf8(UnkAutsniperSend_b58* self);  // Enters state 1.
extern char g_unk_71726bf850[] __attribute__((visibility("hidden")));
extern u8 g_unk_71016492a8;  // reached through the GOT
