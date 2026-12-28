#pragma once

// base::TimedCurve (the name is inferred: no RTTI, reflected type or string names it): a value that runs from `start` to
// `target` over `duration`, shaped by a string of modifier letters, 0x50 bytes, as a component holds it by value
// (CFloatingPropActingComponent's at +0x48). fn_7100075f78 sets one up, fn_71000763c0 advances its time and returns the
// value there. base/UnkTimedCurve.h is the view the functions of its unit are matched through.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

namespace base {

struct TimedCurve {
    f32 start;                    // 0x0
    f32 target;                   // 0x4
    f32 duration;                 // 0x8
    f32 delta;                    // 0xc: target minus start
    f32 time;                     // 0x10
    global::CRntString modifiers;  // 0x18: the letters fn_7100076020 bends the time's share by
    f32 end;                      // 0x48: the value once the time has run out
};
static_assert(sizeof(TimedCurve) == 0x50, "base::TimedCurve layout");

}  // namespace base
