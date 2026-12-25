#pragma once

// UnkTU1159: functions of this translation unit that other files call (tools/tu_map.py unit 1159,
// 0x7100744c80-0x71007457cc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkOffsetObj_1159_l7452d0;
struct UnkStruct_71007455dc;
struct UnkVec3Result;

// One billboard (a swarm's member, a dropped item's icon); the views this unit's callers had of it are one type.
struct UnkUnit2560Element {
    u8 pad_0x0[0x24];
    bool placed;  // 0x24
    u8 pad_0x25[0x3f];
    f32 field_0x64;
    u8 pad_0x68[0x10];
    u8 transition[0x60];  // 0x78
    s32 field_0xd8;
    u8 pad_0xdc[0xb4];
};
static_assert(__builtin_offsetof(UnkUnit2560Element, field_0xd8) == 0xd8, "UnkUnit2560Element layout");
static_assert(sizeof(UnkUnit2560Element) == 0x190, "UnkUnit2560Element layout");
void fn_7100744d90(UnkUnit2560Element* element);  // Resets one element.
bool fn_7100744e1c(UnkUnit2560Element* element);  // Whether it is in use.
void fn_7100745440(UnkUnit2560Element* element, void* effect, u32 flag);
UnkVec3Result GetPositionFromParentAndOffset(UnkStruct_71007455dc* self);
base::math::Vector3 fn_71007452d0(const UnkOffsetObj_1159_l7452d0* self);
