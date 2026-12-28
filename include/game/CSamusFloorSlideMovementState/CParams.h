#pragma once

// CParams: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1459,
// 0x71009918b0-0x71009975f8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkSlideState_ovb0004;
struct UnkMovementTransitions;
struct UnkFloorSlide_l992c0c;
bool fn_7100992c0c(UnkFloorSlide_l992c0c* self);
void fn_7100997128(UnkMovementTransitions* self, const u32* state);
void fn_7100992724(UnkSlideState_ovb0004* self);
// The slide collider's name.
extern const base::global::CStrId g_unk_717273b7c0 __attribute__((visibility("hidden")));
void fn_710099230c(UnkSlideState_ovb0004* self);
void fn_7100994db8(UnkSlideState_ovb0004* self, bool flag);
