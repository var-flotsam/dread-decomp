// From unit 1141 of tools/tu_map.py (0x71007142e8-0x71007153d4, no reflected class): weighted
// transforms (src/game_lo/fn_7100714808.cpp blends two of them); their matrix is a Transform's
// (game/UnkXformNode.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

// A vector through a matrix (src/game_s1/fn_7100078c9c.cpp).

// The transform's translation rotated by `m`, which holds three angles where its callers say a matrix.
base::math::Vector3 fn_7100714d78(const Transform* self, const base::math::Matrix44* m) {
    return RotateVec3ByAngles(self->GetTranslation(), *reinterpret_cast<const base::math::Vector3*>(m));
}
