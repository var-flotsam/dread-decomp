#pragma once

// Helpers of the sources that fill a property bag (game/PropertyBag.h). The keys are string ids of the
// game manager's id table (game/UnkGameManagerIdTable.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManagerIdTable.h"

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
