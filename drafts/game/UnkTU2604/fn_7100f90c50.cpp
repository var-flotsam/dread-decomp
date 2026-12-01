// A move-assignment of an id with a 16-byte block and a word: the old id is destroyed first, then the other's
// members are moved in. (Taken out of src/game/logic/collision/CCollider/fn_7100d3d424.cpp: the member copy
// order differs from the original's, which changes the result when source and destination overlap.)
#include <new>

#include "game/UnkReleasedStrIdRecords.h"
#include "types.h"

struct UnkIdBlockWord {
    UnkReleasedStrId id;
    struct {
        u64 a, b;
    } block;  // 0x8
    u32 field_0x18;

    UnkIdBlockWord(UnkIdBlockWord&& other)
        : id(static_cast<UnkReleasedStrId&&>(other.id)), block(other.block), field_0x18(other.field_0x18) {}
};

// The original loads the other's block before leaving its id empty; tools/equiv_test.py (rules 3) shows the
// two differ when the two objects overlap.
UnkIdBlockWord* fn_7100f90c50(UnkIdBlockWord* self, UnkIdBlockWord* other) {
    if (self != other) {
        self->~UnkIdBlockWord();
        new (self) UnkIdBlockWord(static_cast<UnkIdBlockWord&&>(*other));
    }
    return self;
}
