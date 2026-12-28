// Reserve of the string-id vector (base::UnkStrIdVec, base/UnkCloneRecords.h): a larger array
// is allocated through the vector's allocator, each id is moved over (the source is
// left holding the empty id, then released), and the old array is freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"

void fn_710000542c(base::UnkStrIdVec* self, u32 capacity) {
    if (self->capacity < capacity) {
        auto* ids = static_cast<base::global::CStrId*>(
            self->allocator->Allocate((u64)capacity * sizeof(base::global::CStrId), 8, self->flags));
        if (base::global::CStrId* old = self->data) {
            // A 64-bit index for the new array beside the 32-bit counter: the end test compares
            // 32 bits.
            u64 j = 0;
            for (u32 i = 0; i < self->count; ++i, ++j, ++old) {
                base::global::CStrId::MoveConstruct(&ids[j], *old);
                old->~CStrId();
            }
            self->allocator->Free(self->data);
        }
        self->data = ids;
        self->capacity = capacity;
    }
}
