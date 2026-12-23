// Unit 34 of tools/tu_map.py (keyed float curves): samples a curve with a mode per segment (step,
// linear or Hermite), with u16 times and packed keys. Names and layouts are placeholders.
#include "base/UnkKeyedCurve.h"
#include "types.h"

f32 fn_71000280e0(const UnkSegmentCurve<u16, UnkPackedKeys>* segmented, f32 time) {
    return UnkSampleCurve(segmented, time);
}
