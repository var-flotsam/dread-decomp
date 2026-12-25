// CRumbleComponent's unit (tools/tu_map.py unit 1500): grows the array of rumble records (0x68 bytes each)
// to a new capacity, moving the records over and destroying the old ones.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkRumbleComponent_l9da364.h"
#include "types.h"

// The allocator, with its allocation declared to return memory nothing else points to.
struct UnkFreshAllocator_l9dbeec : base::IAllocator {
    __attribute__((malloc)) void* Allocate(u64 size, u64 align, u32 flags) override;
};

// CLEANUP(steering): malloc attribute on Allocate: keeps the file path pool in a register across the moves
void fn_71009dbeec(UnkRumbleEntries_ovb0083* self, u32 capacity) {
    if (self->capacity < capacity) {
        auto* p = static_cast<UnkRumbleEntry_ovb0083*>(
            static_cast<UnkFreshAllocator_l9dbeec*>(self->allocator)
                ->Allocate((u64)capacity * sizeof(UnkRumbleEntry_ovb0083), 8, self->flags));
        if (UnkRumbleEntry_ovb0083* src = self->data) {
            UnkRumbleEntry_ovb0083* dst = p;
            for (u32 i = 0; i < self->count; ++i, ++src, ++dst) {
                new (dst) UnkRumbleEntry_ovb0083(static_cast<UnkRumbleEntry_ovb0083&&>(*src));
                src->~UnkRumbleEntry_ovb0083();
            }
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = capacity;
    }
}
