// SLogicPathNode unit: equality of two arrays of 2D points, each component within a global tolerance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "types.h"

struct UnkApproxVec2f_l0603f4 {
    f32 x, y;

    bool operator==(const UnkApproxVec2f_l0603f4& o) const {
        return x - g_unk_7101647774 <= o.x && g_unk_7101647774 + x >= o.x && y - g_unk_7101647774 <= o.y &&
               g_unk_7101647774 + y >= o.y;
    }
    bool operator!=(const UnkApproxVec2f_l0603f4& o) const { return !(*this == o); }
};

template <class T>
static inline bool Equal(const base::global::CRntVector<T>* a, const base::global::CRntVector<T>* b) {
    if (a->count != b->count)
        return false;
    for (u64 i = 0, n = a->count; i < n; ++i)
        if (b->data[i] != a->data[i])
            return false;
    return true;
}

bool fn_71010603f4(const base::global::CRntVector<UnkApproxVec2f_l0603f4>* a,
                   const base::global::CRntVector<UnkApproxVec2f_l0603f4>* b) {
    return Equal(a, b);
}
