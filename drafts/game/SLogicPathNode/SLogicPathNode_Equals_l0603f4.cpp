// SLogicPathNode unit: equality of two arrays of 2D vectors, each component within a global tolerance.
// Names and layouts are placeholders.
#include "base/math/UnkScaleTolerance.h"
#include "types.h"

struct UnkApproxVec2f {
    f32 x, y;

    bool operator==(const UnkApproxVec2f& o) const {
        return o.x - g_unk_7101647774 <= x && g_unk_7101647774 + o.x >= x && o.y - g_unk_7101647774 <= y &&
               g_unk_7101647774 + o.y >= y;
    }
};

struct UnkVec2fArray {
    UnkApproxVec2f* data;
    u32 count;  // 0x8
};

bool fn_71010603f4(const UnkVec2fArray* a, const UnkVec2fArray* b) {
    u64 n = a->count;
    if (n != b->count)
        return false;
    const UnkApproxVec2f* pa = a->data;
    const UnkApproxVec2f* pb = b->data;
    for (u64 i = 0; i < n; ++i) {
        if (!(pa[i] == pb[i]))
            return false;
    }
    return true;
}
