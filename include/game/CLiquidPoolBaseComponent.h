// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// CLiquidPoolBaseComponent's reflected enum. The class itself is not declared in the tree yet, so its name is a
// namespace here, as in the sources that name the enum. The underlying type is its descriptor's
// (src/reflection_types/enum_types_00.cpp), the names and values its value registration's
// (data/reflection_enum_values.csv).
#include "types.h"

namespace CLiquidPoolBaseComponent {
enum class ELiquidType : s32 {
    None = 0,
    Water = 1,
    Lava = 2,
    All = 3,
    Invalid = 0x7fffffff,
};
}  // namespace CLiquidPoolBaseComponent
