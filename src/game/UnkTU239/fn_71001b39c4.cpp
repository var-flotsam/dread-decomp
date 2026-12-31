// Unit 239: shifts the two tracked addresses of a block when its base moves from one address to another.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkShiftBlock_l1b39c4 {
    u8 pad_0x0[0x20];
    u8* field_0x20;
    u8* field_0x28;
};

struct UnkShiftOwner_l1b39c4 {
    u8 pad_0x0[0x10];
    UnkShiftBlock_l1b39c4* field_0x10;
};

inline void Shift(u8*& addr, const u8* from, const u8* to) {
    if (addr && from != to) {
        addr = reinterpret_cast<u8*>(reinterpret_cast<u64>(addr) + (reinterpret_cast<u64>(to) - reinterpret_cast<u64>(from)));
    }
}

bool fn_71001b39c4(UnkShiftOwner_l1b39c4* self, const u8* from, const u8* to) {
    if (self->field_0x10 == nullptr) {
        return false;
    }
    Shift(self->field_0x10->field_0x28, from, to);
    Shift(self->field_0x10->field_0x20, from, to);
    return true;
}
