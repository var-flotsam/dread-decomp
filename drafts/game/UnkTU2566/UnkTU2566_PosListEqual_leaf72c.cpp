// Unit 2566 (minimap manager): equality of two arrays of keyed positions: the same keys, positions within a
// tolerance. Names and layouts are placeholders.
#include "base/math/UnkScaleTolerance.h"
#include "types.h"

struct UnkApproxPos_leaf72c {
    f32 x, y;

    bool operator==(const UnkApproxPos_leaf72c& o) const {
        return x - g_unk_7101647774 <= o.x && g_unk_7101647774 + x >= o.x && y - g_unk_7101647774 <= o.y &&
               g_unk_7101647774 + y >= o.y;
    }
};

struct UnkKeyedPos_leaf72c {
    u64 key;
    UnkApproxPos_leaf72c pos;

    bool operator==(const UnkKeyedPos_leaf72c& o) const { return key == o.key && pos == o.pos; }
};

struct UnkPosList_leaf72c {
    UnkKeyedPos_leaf72c* data;
    u32 count;
};

bool fn_7100eaf72c(const UnkPosList_leaf72c* a, const UnkPosList_leaf72c* b) {
    if (a->count != b->count)
        return false;
    for (u64 i = 0; i < a->count; i++) {
        if (!(b->data[i] == a->data[i]))
            return false;
    }
    return true;
}
