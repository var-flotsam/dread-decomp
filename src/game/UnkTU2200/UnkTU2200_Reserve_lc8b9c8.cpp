// Unit 2200 (CCutSceneDef neighbourhood): fn_7100c8b9c8 grows an array of 0xa0-byte entries to
// `capacity`, moving each entry over and destroying the old one (fn_7100c886c0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkElemA0Array_b42a3.h"
#include "game/UnkElement_7100c886c0.h"
#include "game/UnkTU2200.h"
#include "types.h"

// The array as the unit's other files declare it; its elements are UnkElement_7100c886c0.
struct UnkElemA0_b42a3;

void fn_7100c8b9c8(UnkElemA0Array_b42a3* self, u32 capacity) {
    if (self->capacity >= capacity)
        return;
    auto* entries = static_cast<UnkElement_7100c886c0*>(
        self->allocator->Allocate((u64)capacity * sizeof(UnkElement_7100c886c0), 8, self->flags));
    if (self->data) {
        auto* src = reinterpret_cast<UnkElement_7100c886c0*>(self->data);
        UnkElement_7100c886c0* dst = entries;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
            new (dst) UnkElement_7100c886c0(static_cast<UnkElement_7100c886c0&&>(*src));
            fn_7100c886c0(src);
        }
        self->allocator->Free(self->data);
    }
    self->data = reinterpret_cast<UnkElemA0_b42a3*>(entries);
    self->capacity = capacity;
}
