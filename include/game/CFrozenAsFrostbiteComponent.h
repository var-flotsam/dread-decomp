#pragma once

// CFrozenAsFrostbiteComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1259,
// 0x71007f3530-0x71007f8310). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "game/UnkTUProperty.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkSwitchObject;

extern UnkTunable g_tunable_frozen_as_frostbite_component;
UnkSwitchObject*& fn_71007f4d8c(base::global::CRntVector<UnkSwitchObject*>* self, u32 index);
