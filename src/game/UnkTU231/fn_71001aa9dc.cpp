#include "types.h"

struct Unk1_71001aa9dc {
    u8 pad_0x0[0x18];
    u64 field_0x18; // 0x18
};

struct Unk0_71001aa9dc {
    Unk1_71001aa9dc* field_0x0;  // 0x0
    Unk1_71001aa9dc* field_0x8;  // 0x8
    Unk1_71001aa9dc* field_0x10; // 0x10
};

struct UnkOwner_71001aa9dc {
    u8 pad_0x0[0x10];
    u64 field_0x10; // 0x10
};

static inline void rebaseAddress(u64& address, u64 from, u64 to) {
    if (from != to && address != 0)
        address = (to - from) + address;
}

static inline void rebaseBlock(Unk1_71001aa9dc*& block, u64 from, u64 to) {
    if (from != to && block)
        block = (Unk1_71001aa9dc*)((to - from) + (u64)block);
}

static inline void relocateBlock(Unk1_71001aa9dc*& block, u64 current, u64 from, u64 to) {
    rebaseBlock(block, from, current);
    if (block)
        rebaseAddress(block->field_0x18, from, to);
    rebaseBlock(block, current, to);
}

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71001aa9dc(UnkOwner_71001aa9dc* self, Unk0_71001aa9dc* refs, u64 from, u64 to) {
    u64 current = self->field_0x10;
    relocateBlock(refs->field_0x0, current, from, to);
    relocateBlock(refs->field_0x8, current, from, to);
    relocateBlock(refs->field_0x10, current, from, to);
}
