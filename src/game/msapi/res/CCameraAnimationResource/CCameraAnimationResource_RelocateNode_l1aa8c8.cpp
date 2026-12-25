// Unit 231 (msapi::res::CCameraAnimationResource): moves the three child blocks of a node from one base
// address to another, with the pointers each child holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBlockRelocation.h"
#include "game/UnkTU231.h"
#include "types.h"

struct UnkNode_71001aa8c8 {
    Unk0_71001aa9dc* field_0x0;   // 0x0
    Unk0_71001aa9dc* field_0x8;   // 0x8
    Unk0_71001aa9dc* field_0x10;  // 0x10
};

// Makes a child usable where the block is now, moves the pointers it holds, then stores the child's address
// as it will be once the block is at `to`.
static inline void RelocateChild(UnkOwner_71001aa9dc* self, Unk0_71001aa9dc*& child, u8* current, u8* from,
                                 u8* to) {
    RebasePointer(child, from, current);
    if (child)
        fn_71001aa9dc(self, child, reinterpret_cast<u64>(from), reinterpret_cast<u64>(to));
    MovePointer(child, current, to);
}

void fn_71001aa8c8(UnkOwner_71001aa9dc* self, UnkNode_71001aa8c8* node, u64 from, u64 to) {
    u8* const current = reinterpret_cast<u8*>(self->block);
    u8* const old_base = reinterpret_cast<u8*>(from);
    u8* const new_base = reinterpret_cast<u8*>(to);
    RelocateChild(self, node->field_0x0, current, old_base, new_base);
    RelocateChild(self, node->field_0x8, current, old_base, new_base);
    RelocateChild(self, node->field_0x10, current, old_base, new_base);
}
