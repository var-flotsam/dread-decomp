#pragma once

// CGoToPointAction: functions and globals of this translation unit that other files use (tools/tu_map.py unit 476,
// 0x710037f550-0x7100380ac0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkNavPathCandidate;
struct UnkGoToPoint_l380a04;

extern void* g_unk_7101a25e50[];  // The node's vtable.
bool fn_71003809ec(void* ctx, u16 cell, u8 side, void* a3, void* a4, u64 a5, u32 a6, u32 a7);
void fn_71003809f8();
// Forwards its six arguments to the object's virtual at slot 0x570.
void fn_7100380a04(UnkGoToPoint_l380a04* self, u64 a1, u64 a2, u64 a3, u64 a4, u64 a5, u64 a6);
bool fn_7100380a10(void* ctx, UnkNavPathCandidate* candidate, u16 cell);
