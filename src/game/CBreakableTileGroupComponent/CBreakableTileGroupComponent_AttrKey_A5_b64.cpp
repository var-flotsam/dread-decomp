// The "DefaultPasteValue" attribute key (CBreakableTileGroupComponent's unit), a copy of fn_7100075240
// (src/base/reflection/UnkReflAttrKeyDefaultValue_b61.cpp): no value type and 2 at +0x10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflStatics.h"

using base::reflection::CType;

struct UnkRefl_DefaultPasteValue_A5_b64;
template <>
struct base::reflection::UnkReflStatic<UnkRefl_DefaultPasteValue_A5_b64> {
    static constexpr const char* name = "DefaultPasteValue";
    static const CType* type() { return nullptr; }
    static constexpr u32 targets = 0x2;
};

__attribute__((flatten)) const base::reflection::AttributeKey& base::reflection::attr::DefaultPasteValue() {
    return base::reflection::refl_GetAttrKey<UnkRefl_DefaultPasteValue_A5_b64>();
}
