// Unit 239: shifts the two tracked addresses of a block when its base moves from one address to another.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkShiftBlock_l1b39c4 {
    u8 pad_0x0[0x20];
    u64 field_0x20;
    u64 field_0x28;
};

struct UnkShiftOwner_l1b39c4 {
    u8 pad_0x0[0x10];
    UnkShiftBlock_l1b39c4* field_0x10;
};

struct UnkShiftOwner_l1b39c4;

inline void Shift(u64& addr, u64 from, u64 to) {
    if (from != to && addr != 0) {
        addr += to - from;
    }
}

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_71001b39c4(UnkShiftOwner_l1b39c4* self, u64 from, u64 to) {
    if (self->field_0x10 == nullptr) {
        return false;
    }
    Shift(self->field_0x10->field_0x28, from, to);
    Shift(self->field_0x10->field_0x20, from, to);
    return true;
}
