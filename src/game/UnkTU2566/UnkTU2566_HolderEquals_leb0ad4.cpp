// Unit 2566 (minimap): equality of two value-or-reference holders of an id and an array of keyed positions
// (game/UnkHolder.h): the same id and positions equal within a tolerance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHolder.h"
#include "game/UnkKeyedPos.h"
#include "types.h"

static inline bool SamePositions(const UnkArray& a, const UnkArray& b) {
    if (a.count != b.count)
        return false;
    const UnkKeyedPos* p =
        static_cast<const UnkKeyedPos*>(static_cast<const void*>(a.data));
    const UnkKeyedPos* q =
        static_cast<const UnkKeyedPos*>(static_cast<const void*>(b.data));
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
