// Unit 108: equality of two arrays of 2D points: the same count, each component within a global tolerance.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "types.h"

namespace base::math {
static inline bool operator==(const CVector2D& a, const CVector2D& b) {
    return a.x - g_unk_7101647774 <= b.x && a.x + g_unk_7101647774 >= b.x && a.y - g_unk_7101647774 <= b.y &&
           a.y + g_unk_7101647774 >= b.y;
}
}  // namespace base::math

bool fn_7100121bb8(const base::global::CRntVector<base::math::CVector2D>* a,
                   const base::global::CRntVector<base::math::CVector2D>* b) {
    return *a == *b;
}
