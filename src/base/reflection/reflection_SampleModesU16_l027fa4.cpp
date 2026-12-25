// Unit 34 of tools/tu_map.py (keyed float curves): samples a curve with a mode per segment (step,
// linear or Hermite), with u16 times and keys of a value and one tangent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedCurve.h"
#include "types.h"

f32 fn_7100027fa4(const UnkSegmentCurve<u16, UnkTangentKeys>* segmented, f32 time) {
    return UnkSampleCurve(segmented, time);
}
