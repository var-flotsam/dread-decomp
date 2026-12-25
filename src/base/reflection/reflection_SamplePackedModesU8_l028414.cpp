// Unit 34 of tools/tu_map.py (keyed float curves): samples a curve with a mode per segment (step,
// linear or Hermite), with u8 times and packed keys.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedCurve.h"
#include "types.h"

f32 fn_7100028414(const UnkSegmentCurve<u8, UnkPackedKeys>* segmented, f32 time) {
    return UnkSampleCurve(segmented, time);
}
