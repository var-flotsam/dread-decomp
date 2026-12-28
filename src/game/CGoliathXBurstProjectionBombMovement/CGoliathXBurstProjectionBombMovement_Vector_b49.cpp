// CGoliathXBurstProjectionBombMovement unit (tools/tu_map.py): the constructor of an array of 12-byte
// values (base::global::CRntVector's layout) from `count` values at `values`: its step, flags and allocator (the
// default one, fn_7100083990, when none is given), room for all of them, then each appended through
// the out-of-line PushBack (fn_710058c768, as src/game_s7/fn_7100121f78.cpp declares it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CGoliathXBurstProjectionBombMovement.h"
#include "game/UnkBombValue_b49.h"
#include "game/UnkBombVector_b49.h"
#include "types.h"

struct UnkPushedVector;
struct UnkValues3;

void fn_710058beec(UnkBombVector_b49* self, const UnkBombValue_b49* values, u64 count, u32 step,
                   base::IAllocator* allocator, u32 flags) {
    self->step = step;
    self->flags = flags;
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->grows = step != 0;
    if (!allocator)
        allocator = GetDefaultAllocator();
    self->allocator = allocator;
    u32 n = (u32)count;
    if (self->capacity < n) {
        auto* p = static_cast<UnkBombValue_b49*>(allocator->Allocate((u64)n * sizeof(UnkBombValue_b49), 8, self->flags));
        if (self->data) {
            UnkBombValue_b49* src = self->data;
            UnkBombValue_b49* dst = p;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src)
                new (dst) UnkBombValue_b49(*src);
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = n;
    }
    for (const UnkBombValue_b49 *it = values, *end = values + count; it != end; ++it) {
        UnkBombValue_b49 value = *it;
        fn_710058c768(reinterpret_cast<UnkPushedVector*>(self), reinterpret_cast<const UnkValues3*>(&value));
    }
}
