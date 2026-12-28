// Unit 34 of tools/tu_map.py (keyed float curves): samples a Hermite curve of u16 times whose keys
// are a value and one tangent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedCurve.h"
#include "types.h"

f32 fn_7100027a7c(const UnkKeyedCurve<u16, UnkTangentKeys>* keyed_curve, f32 time) {
    return UnkSampleCurve(keyed_curve, time);
}
