#pragma once

// SDeathImpactDisplacement: functions and globals of this translation unit that other files use (tools/tu_map.py unit 440,
// 0x710035c4b0-0x710035d4e0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"
#include "base/reflection/TypeObject.h"
enum class ECutPathMode : s32;
template <> base::reflection::CType base::reflection::TypeObject<ECutPathMode>::object asm("g_unk_71726b1db0");
enum class EXpawnAngPolicy : s32;
template <> base::reflection::CType base::reflection::TypeObject<EXpawnAngPolicy>::object asm("g_unk_71726b1f10");
