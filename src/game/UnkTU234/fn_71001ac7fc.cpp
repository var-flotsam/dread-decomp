#include "types.h"

struct Unk1_71001ac7fc {
    u8 pad_0x00[0x18];
    Unk1_71001ac7fc* field_0x18; // 0x18
};

struct UnkOwner_71001ac7fc {
    u64 field_0x00; // 0x00
};

struct Unk0_71001ac7fc {
    Unk1_71001ac7fc* field_0x00; // 0x00
    Unk1_71001ac7fc* field_0x08; // 0x08
    Unk1_71001ac7fc* field_0x10; // 0x10
    Unk1_71001ac7fc* field_0x18; // 0x18
};

static inline void RelocatePtr_71001ac7fc(Unk1_71001ac7fc** ptr, u64 from, u64 to) {
    if (from != to && *ptr != nullptr)
        *ptr = (Unk1_71001ac7fc*)((u64)*ptr + (to - from));
}

static inline void RelocateNode_71001ac7fc(Unk1_71001ac7fc** node, u64 base, u64 oldBase, u64 newBase) {
    RelocatePtr_71001ac7fc(node, oldBase, base);
    if (*node != nullptr)
        RelocatePtr_71001ac7fc(&(*node)->field_0x18, oldBase, newBase);
    RelocatePtr_71001ac7fc(node, base, newBase);
}

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71001ac7fc(UnkOwner_71001ac7fc* owner, Unk0_71001ac7fc* set, u64 oldBase, u64 newBase) {
    u64 base = owner->field_0x00;
    RelocateNode_71001ac7fc(&set->field_0x00, base, oldBase, newBase);
    RelocateNode_71001ac7fc(&set->field_0x08, base, oldBase, newBase);
    RelocateNode_71001ac7fc(&set->field_0x10, base, oldBase, newBase);
    RelocateNode_71001ac7fc(&set->field_0x18, base, oldBase, newBase);
}
