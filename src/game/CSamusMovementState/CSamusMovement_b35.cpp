// Functions in the CSamusMovement unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSamusMovementState/UnkObject_71009ec054.h"
#include "types.h"

#pragma pack(push, 4)
struct UnkSamusMovement_b35 {
    u8 pad_0x0[0x2d18];
    u32 state_count;
    UnkObject_71009ec054* states[1];  // 0x2d1c, 4-byte aligned
};
#pragma pack(pop)

static inline UnkObject_71009ec054* FindState(UnkSamusMovement_b35* self, s32 kind) {
    UnkObject_71009ec054** it = self->states;
    u64 size = (u64)self->state_count * sizeof(*it);
    // the byte size, not the count, is tested for zero and counted down to zero
    asm("" : "+r"(size));
    for (; size != 0; ++it, size -= sizeof(*it)) {
        if ((*it)->field_0x10 == kind)
            return *it;
    }
    return nullptr;
}

// Forwards the argument to the first state of kind 13 (virtual slot 11), if any.
void fn_71009ec054(UnkSamusMovement_b35* self, void* arg) {
    if (UnkObject_71009ec054* state = FindState(self, 13))
        state->vf_0x58(arg);
}
