// Unit 2506: drops every reference held by a two-part container (a flat pointer list and
// a list of fixed-size buckets) and empties it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRefCounted_ld4a418 {
    struct VTable {
        void* slots[2];
        void (*release)(UnkRefCounted_ld4a418*);
    };
    VTable* vtable;
    u32 refCount;
};

struct __attribute__((packed)) UnkRefBucket {
    u32 count;
    UnkRefCounted_ld4a418* items[128];
};

struct UnkRefContainer {
    UnkRefBucket* buckets;
    UnkRefCounted_ld4a418** flat;
    u32 count;
};

static inline void DropRef(UnkRefCounted_ld4a418* p) {
    if (p && --p->refCount == 0)
        p->vtable->release(p);
}

void fn_7100d4a418(UnkRefContainer* self) {
    if (self->flat && self->count != 0) {
        for (u64 i = 0; i < self->count; i++)
            DropRef(self->flat[i]);
    }
    if (self->buckets != nullptr && self->count != 0) {
        for (u64 i = 0; i < self->count; i++) {
            UnkRefBucket* b = self->buckets + i;
            for (u64 j = 0; j < b->count; j++)
                DropRef(b->items[j]);
            b->count = 0;
        }
    }
    self->count = 0;
}
