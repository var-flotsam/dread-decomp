// Unit 2565: builds the character table, a byte vector with the given growth step, allocator (the default one
// when null) and allocation flags, filled from `chars`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2565.h"

#include "base/global/CRntVector.h"
#include "types.h"

struct UnkCharMap : base::global::CRntVector<u8> {
    UnkCharMap() = delete;
};

// CLEANUP(steering): barrier: keeps the step of the character pointer apart from the next load (no pre-indexed load)
void fn_7100e768b0(UnkCharMap* self, const char* chars, u64 count, u32 step, base::IAllocator* allocator,
                   u32 flags) {
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = step;
    self->grow_on_access = step != 0;
    self->flags = flags;
    self->allocator = allocator ? allocator : GetDefaultAllocator();
    self->Reserve(count);
    const char* next = chars;
    for (u64 i = 0; i < count;) {
        self->PushBackCopy(*next);
        if (++i == count)
            break;
        ++next;
        // Keeps the step of `next` apart from the load through it.
        asm("" : "+r"(next));
    }
}
