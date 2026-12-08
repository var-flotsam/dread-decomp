#pragma once

// UnkTU1159: functions of this translation unit that other files call (tools/tu_map.py unit 1159,
// 0x7100744c80-0x71007457cc). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkOffsetObj_1159_l7452d0;
struct UnkStruct_71007455dc;
struct UnkVec3Result;
struct UnkSwarmMember_ovb6;
struct UnkTarget;
void fn_7100745440(UnkTarget* target, void* effect, u32 flag);
bool fn_7100744e1c(UnkSwarmMember_ovb6* member);

struct UnkUnit2560Element {
    u8 data[0x190];
};
void fn_7100744d90(UnkUnit2560Element* element);  // Resets one element.
UnkVec3Result GetPositionFromParentAndOffset(UnkStruct_71007455dc* self);
base::math::Vector3 fn_71007452d0(const UnkOffsetObj_1159_l7452d0* self);
