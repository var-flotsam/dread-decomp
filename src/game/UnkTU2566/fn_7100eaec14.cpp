// Unit 2566 (minimap): equality of two (u32, keyed position) pairs, each held in place or by reference (state 2); the
// position matches within a tolerance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkApproxVec2.h"
#include "types.h"


struct UnkKeyedPos_leaec14 {
    u64 key;
    UnkApproxVec2 pos;

    bool operator==(const UnkKeyedPos_leaec14& o) const { return key == o.key && pos == o.pos; }
};

struct UnkIdKeyedPosPair {
    union {
        struct {
            u32 x;
            UnkKeyedPos_leaec14 y;
        } values;
        struct {
            u32* x;
            UnkKeyedPos_leaec14* y;
        } refs;
    };
    s32 state;

    u32& GetX() { return state == 2 ? *refs.x : values.x; }
    UnkKeyedPos_leaec14& GetY() { return state == 2 ? *refs.y : values.y; }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100eaec14(UnkIdKeyedPosPair* a, UnkIdKeyedPosPair* b) {
    if (a->GetX() == b->GetX()) {
        UnkKeyedPos_leaec14& ya = a->GetY();
        UnkKeyedPos_leaec14& yb = b->GetY();
        if (ya.key == yb.key)
            return ya.pos == yb.pos;
    }
    return false;
}
