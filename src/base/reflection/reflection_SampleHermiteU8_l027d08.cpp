// Unit 34 of tools/tu_map.py (keyed float curves): samples a Hermite curve of u8 times whose keys
// are a value and one tangent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedCurve.h"
#include "types.h"

f32 fn_7100027d08(const UnkKeyedCurve<u8, UnkTangentKeys>* keyed, f32 time) {
    return UnkSampleCurve(keyed, time);
}
