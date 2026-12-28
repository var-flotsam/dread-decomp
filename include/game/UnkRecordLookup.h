#pragma once

// The lookup of a property bag's record by its key, which the functions that write a value once inline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../src/game_s7/UnkIter.h"
#include "game/PropertyBag.h"
#include "types.h"

using RecordIter = UnkIter<PropertyRecord>;

// The record of the value written under `key`, or `end`.
static inline RecordIter FindKeyRecord(RecordIter begin, RecordIter end, const u64& key) {
    return std::find_if(begin, end, [&key](const PropertyRecord& r) { return r.key == key; });
}
