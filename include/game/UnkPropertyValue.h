#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTUProperty.h"
#include "types.h"

// A value of a component's PropertyBlackboardIds (base/reflection/PropertyBlackboardIds.h), found by the
// property's name. It reads as an id and as the property's storage of one.
struct UnkPropertyValue {
    union {
        base::global::CStrId id;
        UnkPropertyName name;
    };
    u64 field_0x8;
};
static_assert(sizeof(UnkPropertyValue) == 0x10, "UnkPropertyValue layout");
