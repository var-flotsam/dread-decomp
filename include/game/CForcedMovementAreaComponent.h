#pragma once

// CForcedMovementAreaComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1256,
// 0x71007e8c80-0x71007ed884). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkForcedMovementArea_A5_b68e;
struct UnkThermalComponent_ovb0097;
struct UnkWeakTarget;
UnkThermalComponent_ovb0097* fn_71007ea250(UnkWeakTarget*);
void* fn_71007ea32c(void* actor);
void fn_71007ea408(UnkForcedMovementArea_A5_b68e* self);
extern u64 g_unk_717271fdd8 __attribute__((visibility("hidden")));

struct UnkDoorLifeShield_b56;
void fn_71007e9ea0(UnkDoorLifeShield_b56* shield, bool flag);
extern u8 g_unk_717271fdc8[] __attribute__((visibility("hidden")));
extern u8 g_unk_717271fdd0[] __attribute__((visibility("hidden")));
// The area's collider names: the door's and the emmy doors'.
extern base::global::CStrId g_unk_717271fde8[2] __attribute__((visibility("hidden")));
