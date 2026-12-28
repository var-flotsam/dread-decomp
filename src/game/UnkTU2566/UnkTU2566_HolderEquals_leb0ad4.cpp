// Unit 2566 (minimap): equality of two value-or-reference holders of an id and an array of keyed positions
// (game/UnkHolder.h): the same id and positions equal within a tolerance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkHolder.h"
#include "types.h"

struct UnkKeyedPos_leb0ad4 {
    u64 key;
    f32 x;
    f32 y;

    bool operator==(const UnkKeyedPos_leb0ad4& o) const {
        return key == o.key && x - g_unk_7101647774 <= o.x && g_unk_7101647774 + x >= o.x &&
               y - g_unk_7101647774 <= o.y && g_unk_7101647774 + y >= o.y;
    }
};

static inline bool SamePositions(const UnkArray& a, const UnkArray& b) {
    if (a.count != b.count)
        return false;
    const UnkKeyedPos_leb0ad4* p =
        static_cast<const UnkKeyedPos_leb0ad4*>(static_cast<const void*>(a.data));
    const UnkKeyedPos_leb0ad4* q =
        static_cast<const UnkKeyedPos_leb0ad4*>(static_cast<const void*>(b.data));
    for (u64 i = 0; i < a.count; i++) {
        if (!(q[i] == p[i]))
            return false;
    }
    return true;
}

static inline bool SameId(const UnkMovedId& a, const UnkMovedId& b) { return a.data == b.data; }

bool fn_7100eb0ad4(UnkHolder* self, UnkHolder* other) {
    return SameId(self->Id(), other->Id()) && SamePositions(self->Array(), other->Array());
}
