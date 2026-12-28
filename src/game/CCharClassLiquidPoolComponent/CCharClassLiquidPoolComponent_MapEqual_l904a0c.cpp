// CCharClassLiquidPoolComponent unit: equality of a small dictionary of string ids to 4-float vectors
// (same keys, vectors within 1e-5 per component).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkLiquidVec4_l904a0c {
    f32 x, y, z, w;
};

using UnkLiquidMap_l904a0c = base::global::CRntSmallDictionary<base::global::CStrId, UnkLiquidVec4_l904a0c>;

namespace {

inline bool NearlyEqual_l904a0c(f32 a, f32 b) {
    return a - 1e-5f <= b && a + 1e-5f >= b;
}

inline bool VecEqual_l904a0c(const UnkLiquidVec4_l904a0c& a, const UnkLiquidVec4_l904a0c& b) {
    return NearlyEqual_l904a0c(b.x, a.x) && NearlyEqual_l904a0c(b.y, a.y) && NearlyEqual_l904a0c(b.z, a.z) &&
           NearlyEqual_l904a0c(b.w, a.w);
}

inline const UnkLiquidVec4_l904a0c* FindWide_l904a0c(const UnkLiquidMap_l904a0c* m, const base::global::CStrId& key) {
    const UnkLiquidVec4_l904a0c* v = m->values;
    const base::global::CStrId* k = m->keys;
    for (u64 i = 0; i < m->count; ++i) {
        if (k[i] == key)
            return &v[(u32)i];
    }
    return &v[m->count];
}

}  // namespace

bool fn_7100904a0c(const UnkLiquidMap_l904a0c* self, const UnkLiquidMap_l904a0c* other) {
    if (self->count != other->count)
        return false;
    for (u32 i = 0; i < self->count; ++i) {
        const UnkLiquidVec4_l904a0c* v = FindWide_l904a0c(other, self->keys[i]);
        if (v == &other->values[other->count])
            return false;
        if (!VecEqual_l904a0c(self->values[i], *v))
            return false;
    }
    return true;
}
