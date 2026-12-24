#pragma once

// UnkTU89: functions and globals of this translation unit that other files use (tools/tu_map.py unit 89,
// 0x71000ecda0-0x71000ed224). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "types.h"
#include "base/reflection/TypeObject.h"
namespace base::serialization { enum class EPersistence : s32; }
template <> base::reflection::CType base::reflection::TypeObject<base::serialization::EPersistence>::object asm("g_type_base_serialization_EPersistence");
