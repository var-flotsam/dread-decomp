#pragma once

// CFrozenAsFrostbiteComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1259,
// 0x71007f3530-0x71007f8310). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkSwitchObject;

extern UnkTunable g_tunable_frozen_as_frostbite_component;
// The names of the two marks on the actor that get an effect.
extern base::global::CStrId g_unk_7172720e40 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_7172720e48 __attribute__((visibility("hidden")));
UnkSwitchObject*& fn_71007f4d8c(base::global::CRntVector<UnkSwitchObject*>* self, u32 index);
