#pragma once

// base::reflection::CTypedValue, a value with its type descriptor (0x18 bytes). The name is the engine's: the
// reflection registers base::global::CRntSmallDictionary<base::global::CStrId, base::reflection::CTypedValue>,
// whose destroy (fn_71000d7ef8) destroys values of 0x18 bytes with fn_71000a1c60, the destructor the attribute
// insertion (src/base/reflection/UnkReflAttrs.cpp) calls on these values; an element's attributes are that
// dictionary (base::reflection::Attributes, base/reflection/ReflectedAttributes.h). Built by fn_71000a18d4 from a
// type descriptor and a pointer to the value (tools/gen_clones.py, kind "field_value"). The members' names are
// inferred (the engine's are not known); older sources name the class UnkReflValue (base/reflection/UnkReflValue.h).
//
// Names, layouts and comments in this file: (checked #1409)

#include "types.h"

namespace base::reflection {

class CType;

// A class, as the generated sources declare it. The names of `data` and `by_reference` are inferred from the
// constructor (fn_71000a18d4), the default construction (fn_71000a2014) and the destructor (fn_71000a1c60).
class CTypedValue {
public:
    // The value: a pointer to it when it is held by reference or is larger than 8 bytes (then in a block from
    // the default allocator), else the value itself, built in these 8 bytes by its type's constructors.
    void* data;
    // The value's type, null for an empty value: the descriptor whose size (CType::m_size) says where the value
    // is and whose copy, construct and destroy functions fn_71000a18d4, fn_71000a2014 and fn_71000a1c60 call.
    const CType* type;
    // The allocation flags of the block a value larger than 8 bytes is copied into (the default allocator's
    // third argument in fn_71000a18d4 and fn_71000a2014).
    u32 alloc_flags;
    // 1: `data` points to a value the caller owns (fn_71000a18d4's last argument), which is never copied or
    // destroyed, or the value is empty; 0: the value is this object's own.
    u32 by_reference;
};
static_assert(sizeof(CTypedValue) == 0x18, "CTypedValue layout");

}  // namespace base::reflection
