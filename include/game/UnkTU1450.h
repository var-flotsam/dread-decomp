#pragma once

// UnkTU1450: functions of this translation unit that other files call (tools/tu_map.py unit 1450,
// 0x710097f134-0x710097ff8c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflValue.h"
#include "types.h"

struct UnkPositionSource_b0249;
struct UnkSmBase_b60;
struct UnkSmOther_b60;
struct UnkUnit1452Owner_b56;
struct UnkUnit1452_b56;
struct UnkMoveStep_l97f71c;
struct UnkMoveTarget_l97f71c;
void fn_710097f71c(UnkMoveStep_l97f71c* self, UnkMoveTarget_l97f71c* target, base::reflection::UnkReflValue* value);
UnkUnit1452Owner_b56* fn_710097f1b8(UnkUnit1452_b56* self);
UnkSmOther_b60* fn_710097f198(UnkSmBase_b60*);
UnkPositionSource_b0249* fn_710097f1e0(UnkUnit1452_b56* self);
