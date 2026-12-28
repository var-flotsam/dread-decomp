// From unit 54 of tools/tu_map.py: whether a 4x4 matrix is bitwise equal to the identity
// g_unk_7101a1a680 (as src/base/spatial/UnkBillboard.cpp declares it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

bool fn_7100076a5c(const base::math::Matrix44* m) {
    return __builtin_memcmp(m, &g_unk_7101a1a680, sizeof(base::math::Matrix44)) == 0;
}
