#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCentralUnitList.h"

// The list's entries, for a range-based for.
inline UnkCentralUnitEntry** begin(const UnkCentralUnitList& list) {
    return list.data;
}
inline UnkCentralUnitEntry** end(const UnkCentralUnitList& list) {
    return list.data + list.count;
}
