#pragma once

// What CAlternativeActionPlayerComponent keeps for each alternative action (the names are inferred: no RTTI, reflected
// type or string names it): the time to wait before the action may play and the chance it then has, as they were given
// (fn_7100711e20), and both as they stand now. CAlternativeActionPlayerComponent_TryPlayActionByAccumulatedChance
// counts the wait down, then adds to the chance until a random draw falls under it.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

struct AlternativeActionChance {
    f32 wait;
    f32 chance;
    f32 wait_left;
    f32 chance_now;
};
static_assert(sizeof(AlternativeActionChance) == 0x10, "AlternativeActionChance layout");
