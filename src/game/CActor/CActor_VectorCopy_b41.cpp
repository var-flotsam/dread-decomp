// CActor unit (tools/tu_map.py, hint from reflection): the copy constructor of a base::global::CRntVector of
// 0x40-byte entries, the shape of fn_710077a51c (CCentralUnitComponent): reset, copy the step, flags and
// allocator, reserve the other's capacity (entries moved with fn_71002458a4, the old ones destroyed
// through their virtual destructor), then append a copy of each entry (fn_7100246ba8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkEntry_b41a1.h"
#include "game/UnkTU341.h"
#include "types.h"

// The move constructor, typed as CCentralUnitComponent's 0x40-byte half (one declaration per symbol).

void fn_7100246a94(base::global::CRntVector<UnkEntry_b41a1>* self, const base::global::CRntVector<UnkEntry_b41a1>* other) {
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = other->step;
    self->grow_on_access = other->grow_on_access;
    self->flags = other->flags;
    self->allocator = other->allocator;
    u32 n = other->capacity;
    if (self->capacity < n) {
        UnkEntry_b41a1* p = static_cast<UnkEntry_b41a1*>(self->allocator->Allocate((u64)n * sizeof(UnkEntry_b41a1), 8, self->flags));
        if (UnkEntry_b41a1* src = self->data) {
            UnkEntry_b41a1* dst = p;
            for (u32 i = 0; i < self->count; ++i) {
                new (dst) UnkHalf_cu(static_cast<UnkHalf_cu&&>(*reinterpret_cast<UnkHalf_cu*>(src)));
                (src++)->~UnkEntry_b41a1();
                ++dst;
            }
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = n;
    }
    for (const UnkEntry_b41a1 *it = other->data, *end = other->data + other->count; it != end; ++it)
        fn_7100246ba8(self, it);
}
