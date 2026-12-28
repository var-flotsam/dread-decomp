#pragma once

// What an animation component is asked for (fn_710117b08c; the name is inferred: no RTTI, reflected type or string
// names it): the first of the tracks playing now that is of a class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base::reflection {
class CClass;
}
namespace base::global::timeline {
class CTrack;
}

struct TrackQuery {
    const base::reflection::CClass* track_class;  // 0x0
    base::global::timeline::CTrack* track;        // 0x8: the answer, or null
    f32 time;                                     // 0x10: how far along its action is (fn_710070d89c), -1 before the answer
};
static_assert(sizeof(TrackQuery) == 0x18, "TrackQuery layout");
