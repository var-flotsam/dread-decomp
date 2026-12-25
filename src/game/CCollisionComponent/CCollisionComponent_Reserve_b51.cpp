// CCollisionComponent (unit 1319): growing a paired array of 0x44-byte entries (a count and up to
// eight 8-byte items) and their 4-byte keys.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "base/global/CRntVector.h"
#include "game/UnkCollisionPairArray.h"

void fn_7100866c74(UnkCollisionPairArray* self, u32 capacity) {
    if (self->capacity >= capacity)
        return;
    UnkCollisionEntry_b51* entries =
        static_cast<UnkCollisionEntry_b51*>(self->allocator->Allocate((u64)capacity * sizeof(UnkCollisionEntry_b51), 8, self->flags));
    u32* keys = static_cast<u32*>(self->allocator->Allocate((u64)capacity * sizeof(u32), 8, self->flags));
    if (UnkCollisionEntry_b51* old = self->values) {
        UnkCollisionEntry_b51* dst = entries;
        for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
            memcpy(dst->items.storage, old->items.storage, (u64)old->items.count * 8);
            dst->items.count = old->items.count;
            old->items.count = 0;
        }
        self->allocator->Free(self->values);
    }
    if (self->keys) {
        memcpy(keys, self->keys, (u64)self->count * 4);
        self->allocator->Free(self->keys);
    }
    self->values = entries;
    self->keys = keys;
    self->capacity = capacity;
}
