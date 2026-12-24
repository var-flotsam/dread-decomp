#pragma once

#include "types.h"

// A 64-bit id passed as an object: an animation's, or a bone mask's (CSamusAimAction, CSamusAction), not only
// a timeline's.
struct UnkTimelineId {
    u64 value;
};
