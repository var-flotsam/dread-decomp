#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTUProperty.h"
#include "types.h"

// An entry of a component blackboard's value array, found by its property's name; the name reads as an id and as
// the property's storage of one.
struct UnkPropertyValue {
    union {
        base::global::CStrId id;
        UnkPropertyName name;
    };
    u64 field_0x8;
};
static_assert(sizeof(UnkPropertyValue) == 0x10, "UnkPropertyValue layout");
