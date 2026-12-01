#pragma once

// base::reflection::CTypedValue, a value with its type descriptor (0x18 bytes). The name is the engine's: the
// reflection registers base::global::CRntSmallDictionary<base::global::CStrId, base::reflection::CTypedValue>,
// whose destroy (fn_71000d7ef8) destroys values of 0x18 bytes with fn_71000a1c60, the destructor the attribute
// insertion (src/base/reflection/UnkReflAttrs.cpp) calls on these values; an element's attributes are that
// dictionary (base::reflection::Attributes, base/reflection/ReflectedAttributes.h). Built by fn_71000a18d4 from a
// type descriptor and a pointer to the value (tools/gen_clones.py, kind "field_value"). The members' names are
// still placeholders; older sources name the class UnkReflValue (base/reflection/UnkReflValue.h).

#include "types.h"

namespace base::reflection {

// The value is stored inline when it fits in 8 bytes, else through field_0x0. A class, as the generated
// sources declare it.
class CTypedValue {
public:
    void* field_0x0;
    const char* type;  // the value's CType (its size is at +0x18)
    u32 kind;
    u32 field_0x14;  // 1: stored through field_0x0
};
static_assert(sizeof(CTypedValue) == 0x18, "CTypedValue layout");

}  // namespace base::reflection
