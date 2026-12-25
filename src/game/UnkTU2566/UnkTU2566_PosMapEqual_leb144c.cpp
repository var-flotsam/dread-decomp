// Unit 2566 (minimap): equality of two small dictionaries of string ids to lists of keyed positions: the same keys,
// and under each the same lists (positions within a tolerance).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/UnkScaleTolerance.h"
#include "types.h"

struct UnkKeyedPos_leb144c {
    u64 key;
    f32 x;
    f32 y;

    bool operator==(const UnkKeyedPos_leb144c& o) const {
        return key == o.key && x - g_unk_7101647774 <= o.x && g_unk_7101647774 + x >= o.x &&
               y - g_unk_7101647774 <= o.y && g_unk_7101647774 + y >= o.y;
    }
};

using UnkPosList_leb144c = base::global::CRntVector<UnkKeyedPos_leb144c>;
using UnkPosMap_leb144c = base::global::CRntSmallDictionary<base::global::CStrId, UnkPosList_leb144c>;

static inline const UnkPosList_leb144c* FindWide(const UnkPosMap_leb144c* self, const base::global::CStrId& key) {
    const UnkPosList_leb144c* v = self->values;
    const base::global::CStrId* k = self->keys;
    for (u64 i = 0; i < self->count; ++i) {
        if (k[i] == key)
            return &v[(u32)i];
    }
    return &v[self->count];
}

static inline bool ListsEqual(const UnkPosList_leb144c& a, const UnkPosList_leb144c& b) {
    if (b.count != a.count)
        return false;
    for (u64 i = 0, n = b.count; i < n; ++i) {
        if (!(a.data[i] == b.data[i]))
            return false;
    }
    return true;
}

bool fn_7100eb144c(const UnkPosMap_leb144c* self, const UnkPosMap_leb144c* other) {
    if (self->count != other->count)
        return false;
    for (u32 i = 0; i < self->count; ++i) {
        const UnkPosList_leb144c* v = FindWide(other, self->keys[i]);
        if (v == &other->values[other->count])
            return false;
        if (!ListsEqual(self->values[i], *v))
            return false;
    }
    return true;
}
