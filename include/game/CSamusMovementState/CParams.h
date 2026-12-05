#pragma once

// CParams: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1468,
// 0x71009b0300-0x71009b31a8). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "types.h"

struct UnkStandState_ovb0103;
struct UnkSamusParams_l9b06dc;
struct CSamusAirMovementState;
struct UnkSamusGroundState;
void fn_71009b2170(UnkSamusGroundState* self, const u32* state);
void fn_71009b0ce4(CSamusAirMovementState* self, void* arg);
extern void* g_unk_7101a87850[];
void fn_71009b06dc(UnkSamusParams_l9b06dc* self);
// Defined in this unit and called from other units' files (placeholder name).
void fn_71009b0800(void*);
void fn_71009b0d24(void* object, void* arg);
void fn_71009b170c(UnkStandState_ovb0103* self);
