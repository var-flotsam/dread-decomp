// Unit 83 (base::reflection): equality of two arrays of 3D vectors: the same count, each component within 0.001.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "types.h"

namespace base::math {
static inline bool operator==(const CVector3D& a, const CVector3D& b) {
    return a.x - 0.001f <= b.x && a.x + 0.001f >= b.x &&
           a.y - 0.001f <= b.y && a.y + 0.001f >= b.y &&
           a.z - 0.001f <= b.z && a.z + 0.001f >= b.z;
}
}  // namespace base::math

bool fn_71000cb8d4(const base::global::CRntVector<base::math::CVector3D>* self,
                   const base::global::CRntVector<base::math::CVector3D>* other) {
    return *self == *other;
}
