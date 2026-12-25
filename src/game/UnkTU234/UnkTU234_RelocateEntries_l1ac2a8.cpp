// Unit 234 (msapi::res::CLightResource): moves the pointers in the resource block's linked list of
// entries from one base address to another.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkData_71001ac448;

struct UnkEntry_71001ac2a8 {
    UnkData_71001ac448* data;   // 0x0
    UnkEntry_71001ac2a8* next;  // 0x8
};

struct UnkBlock_71001ac2a8 {
    u8 pad_0x0[0x8];
    UnkEntry_71001ac2a8* head;  // 0x8
};

struct UnkOwner_71001ac2a8 {
    UnkBlock_71001ac2a8* block;  // 0x0
};

void fn_71001ac448(UnkOwner_71001ac2a8* self, UnkData_71001ac448* data, u8* from, u8* to);

// Makes the pointer stored at a location usable while the block is still at `current`.
static inline void Resolve(u64 location, u8* from, u8* current) {
    u64& address = *reinterpret_cast<u64*>(location);
    const u64 value = address;
    if (from == current || value == 0)
        return;
    address = reinterpret_cast<u64>(reinterpret_cast<u8*>(value) + (current - from));
}

// Stores the pointer at a location as it will be once the block is at `to`.
static inline void Rebase(u64 location, u8* from, u8* to) {
    u64& address = *reinterpret_cast<u64*>(location);
    const u64 value = address;
    if (from == to || value == 0)
        return;
    address = value + (to - from);
}

bool fn_71001ac2a8(UnkOwner_71001ac2a8* self, u8* from, u8* to) {
    UnkBlock_71001ac2a8* block = self->block;
    if (!block)
        return false;

    u8* const current = reinterpret_cast<u8*>(block);
    UnkEntry_71001ac2a8* cursor = block->head;
    while (cursor) {
        Resolve(reinterpret_cast<u64>(&cursor), from, current);
        Resolve(reinterpret_cast<u64>(&cursor->data), from, current);
        UnkEntry_71001ac2a8* entry = cursor;
        UnkData_71001ac448* data = entry->data;
        Rebase(reinterpret_cast<u64>(&entry->data), current, to);
        cursor = entry->next;
        Rebase(reinterpret_cast<u64>(&entry->next), from, to);
        fn_71001ac448(self, data, from, to);
    }

    Rebase(reinterpret_cast<u64>(&self->block->head), from, to);
    return true;
}
