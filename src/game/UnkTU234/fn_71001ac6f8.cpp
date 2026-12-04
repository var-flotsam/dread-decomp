#include "types.h"

struct Unk1_71001ac6f8 {
    u8 pad_0x0[0x18];
    u8* field_0x18; // 0x18
};

struct UnkLinks_71001ac6f8 {
    Unk1_71001ac6f8* field_0x0; // 0x0
    Unk1_71001ac6f8* field_0x8; // 0x8
    Unk1_71001ac6f8* field_0x10; // 0x10
};

struct UnkOwner_71001ac6f8 {
    u8* field_0x0; // 0x0
};

template <typename T>
static inline void RelocatePointer(T*& ptr, u8* from, u8* to) {
    if (from != to && ptr != nullptr)
        ptr = (T*)((u8*)ptr + (to - from));
}

static inline void RelocateNodeLink(Unk1_71001ac6f8*& node, u8* base, u8* from, u8* to) {
    RelocatePointer(node, from, base);
    if (node != nullptr)
        RelocatePointer(node->field_0x18, from, to);
    RelocatePointer(node, base, to);
}

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71001ac6f8(UnkOwner_71001ac6f8* owner, UnkLinks_71001ac6f8* links, u8* from, u8* to) {
    u8* base = owner->field_0x0;
    RelocateNodeLink(links->field_0x0, base, from, to);
    RelocateNodeLink(links->field_0x8, base, from, to);
    RelocateNodeLink(links->field_0x10, base, from, to);
}
