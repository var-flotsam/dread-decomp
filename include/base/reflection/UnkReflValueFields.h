#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

// A reflected value's fields, released by its destructor. The fields are its own, not a base or a member of type
// UnkReflValue (base/reflection/UnkReflValue.h): the element of an iterator over them then has one address expression.
struct UnkReflValueFields {
    void* data;
    const base::reflection::CType* type;
    u32 alloc_flags;
    u32 by_reference;

    ~UnkReflValueFields() { fn_71000a1c60(reinterpret_cast<base::reflection::UnkReflValue*>(this)); }
};
static_assert(sizeof(UnkReflValueFields) == sizeof(base::reflection::UnkReflValue), "UnkReflValueFields layout");
