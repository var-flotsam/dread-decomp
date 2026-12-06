#pragma once

// Helpers of the sources that fill a property bag (game/PropertyBag.h). The keys are string ids from the
// large id table built by fn_7100031894. Names and layouts are placeholders.

#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/PropertyBag.h"

// The key at `offset` in the id table.
inline const base::global::CStrId& BagKey(u32 offset) {
    return *reinterpret_cast<const base::global::CStrId*>(
        reinterpret_cast<char*>(&base::reflection::refl_GetSingleton()) + offset);
}

// A shared name: taking its text counts a use (a union member, so the owner's pointer is
// reloaded after the increment).
struct UnkBagName {
    u8 unk_0x0[0x10];
    const char* str;
    u8 unk_0x18[0x2c];
    union {
        u32 use_count;
    };
};

inline const char* UseBagName(UnkBagName* const& name) {
    ++name->use_count;
    return name->str ? name->str : "";
}

// Two zeroed words passed by reference to fn_71010e560c.
struct UnkBagPair {
    u64 field_0x0 = 0;
    u64 field_0x8 = 0;
};
