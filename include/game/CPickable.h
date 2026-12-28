#pragma once

// CPickable: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2591,
// 0x7100f0560c-0x7100f06628). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkDropSlot_ovb0208;
struct UnkStruct_71007455dc;

extern void* g_unk_7101caa410[];
void fn_7100f05cc8(UnkDropSlot_ovb0208* slot);
void fn_7100f05fb4(UnkDropSlot_ovb0208* slot, bool);

// A pickable (and a dropped-item manager's slot): what fn_7100f06034 and the manager's move touch.
struct UnkPickable {
    u8 pad_0x0[0x20];
    UnkStruct_71007455dc* parts[2];  // 0x20
    u32 partCount;                   // 0x30
    u8 pad_0x34[0x75 - 0x34];
    u8 active;  // 0x75
    u8 pad_0x76[0x7c - 0x76];
    base::math::CVector3D pos;  // 0x7c
    u8 pad_0x88[0xa9 - 0x88];
    u8 flags;  // 0xa9
    u8 pad_0xaa[0xf0 - 0xaa];
};
static_assert(sizeof(UnkPickable) == 0xf0, "size");
static_assert(__builtin_offsetof(UnkPickable, partCount) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkPickable, pos) == 0x7c, "layout");
// Stores the position and moves each attached sub-object to a spread-out offset of it.
void fn_7100f06034(UnkPickable* self, const f32* pos);
