// Unit 231: relocates the three child blocks of a node from one base address to another, fixing up
// each child's own references on the way.
// Names and layouts are placeholders.
#include "types.h"

struct Unk0_71001aa9dc;

struct UnkOwner_71001aa9dc {
    u8 pad_0x0[0x10];
    u64 field_0x10; // 0x10
};

struct UnkNode_71001aa8c8 {
    Unk0_71001aa9dc* field_0x0;  // 0x0
    Unk0_71001aa9dc* field_0x8;  // 0x8
    Unk0_71001aa9dc* field_0x10; // 0x10
};

void fn_71001aa9dc(UnkOwner_71001aa9dc* self, Unk0_71001aa9dc* refs, u64 from, u64 to);

static inline void rebaseChild(Unk0_71001aa9dc*& child, u64 from, u64 to) {
    Unk0_71001aa9dc* moved = child;
    if (from != to && moved)
        child = (Unk0_71001aa9dc*)((to - from) + (u64)moved);
}

static inline void relocateChild(UnkOwner_71001aa9dc* self, Unk0_71001aa9dc*& child, u64 current, u64 from,
                                 u64 to) {
    rebaseChild(child, from, current);
    if (child)
        fn_71001aa9dc(self, child, from, to);
    rebaseChild(child, current, to);
}

void fn_71001aa8c8(UnkOwner_71001aa9dc* self, UnkNode_71001aa8c8* node, u64 from, u64 to) {
    u64 current = self->field_0x10;
    relocateChild(self, node->field_0x0, current, from, to);
    relocateChild(self, node->field_0x8, current, from, to);
    relocateChild(self, node->field_0x10, current, from, to);
}
