// Unit 34 of tools/tu_map.py (keyed float curves): samples a Hermite curve of u16 times with packed
// keys.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedCurve.h"
#include "types.h"

f32 fn_7100027b7c(const UnkKeyedCurve<u16, UnkPackedKeys>* keyed, f32 time) {
    return UnkSampleCurve(keyed, time);
}
