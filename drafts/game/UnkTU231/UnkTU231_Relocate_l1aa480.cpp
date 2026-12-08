// Unit 231: moves a block's linked list of entries from one base address to another, rebasing each
// entry, its data pointer and its link, and fixing up each entry's data on the way.
// Names and layouts are placeholders.
#include "types.h"

struct UnkData_71001aa620;

struct UnkEntry_71001aa480 {
    UnkData_71001aa620* field_0x0;   // 0x0
    UnkEntry_71001aa480* field_0x8;  // 0x8
};

struct UnkBlock_71001aa480 {
    u8 pad_0x0[0x8];
    UnkEntry_71001aa480* field_0x8; // 0x8
};

struct UnkOwner_71001aa480 {
    u8 pad_0x0[0x10];
    UnkBlock_71001aa480* field_0x10; // 0x10
};

void fn_71001aa620(UnkOwner_71001aa480* self, UnkData_71001aa620* data, u64 from, u64 to);

template <typename T>
inline void rebase(T*& ptr, u64 from, u64 to) {
    if (from != to && ptr)
        ptr = (T*)((to - from) + (u64)ptr);
}

bool fn_71001aa480(UnkOwner_71001aa480* self, u64 from, u64 to) {
    UnkBlock_71001aa480* block = self->field_0x10;
    if (!block)
        return false;

    u64 current = (u64)block;
    UnkEntry_71001aa480* cur = block->field_0x8;
    if (cur) {
        do {
            rebase(cur, from, current);
            UnkEntry_71001aa480* entry = cur;
            rebase(entry->field_0x0, from, current);
            rebase(entry->field_0x0, current, to);
            cur = entry->field_0x8;
            rebase(entry->field_0x8, from, to);
            fn_71001aa620(self, entry->field_0x0, from, to);
        } while (cur);
    }

    rebase(self->field_0x10->field_0x8, from, to);
    return true;
}
