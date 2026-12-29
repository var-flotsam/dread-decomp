// build-flags: debug-info
// SCameraRailNode's unit (tools/tu_map.py): moves an element (0x50 bytes: vtable, an array, a flag, six
// words) into an array of them at an index, shifting the later elements up one place (growing the array
// first when it is full): CRntVector::Insert written out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/SCameraRailNode.h"
#include "game/UnkMovedArray.h"
#include "game_s2/UnkItem50.h"
#include "types.h"

using base::IAllocator;

// The six words, cleared as three pairs.
struct UnkElemTail_lc0a480 {
    u64_a4 field_0x0;
    u64_a4 field_0x8;
    u64_a4 field_0x10;

    UnkElemTail_lc0a480() : field_0x0(0), field_0x8(0), field_0x10(0) {}
};

// As src/game/SCameraRailNode/fn_7100c073f0.cpp defines it.
struct UnkElem50_lc0a480 {  // vtable g_unk_7101aa28d8
    virtual void vf_0x0();
    virtual ~UnkElem50_lc0a480();

    UnkMovedArray field_0x8;
    bool field_0x30;
    UnkElemTail_lc0a480 field_0x34;

    UnkElem50_lc0a480(UnkElem50_lc0a480&& other)
        : field_0x8(static_cast<UnkMovedArray&&>(other.field_0x8)), field_0x30(other.field_0x30), field_0x34() {}
};
static_assert(sizeof(UnkElem50_lc0a480) == 0x50, "UnkElem50_lc0a480 layout");

using UnkElems_lc0a480 = base::global::CRntVector<UnkElem50_lc0a480>;

// Allocates new_capacity elements and moves the elements over, freeing the old array.
static inline UnkElem50_lc0a480* MoveTo(UnkElems_lc0a480* v, u32 new_capacity) {
    UnkElem50_lc0a480* p = static_cast<UnkElem50_lc0a480*>(v->allocator->Allocate((u64)new_capacity * sizeof(UnkElem50_lc0a480), 8, v->flags));
    if (UnkElem50_lc0a480* src = v->data) {
        UnkElem50_lc0a480* dst = p;
        for (u32 i = 0; i < v->count; ++i, ++dst, ++src) {
            new (dst) UnkElem50_lc0a480(static_cast<UnkElem50_lc0a480&&>(*src));
            src->~UnkElem50_lc0a480();
        }
        v->allocator->Free(v->data);
    }
    return p;
}

void fn_7100c0a480(UnkElems_lc0a480* self, UnkElem50_lc0a480* value, u32 index) {
    u32 cap = self->capacity;
    u32 n = self->count;
    if (n == index) {
        UnkElem50_lc0a480* p;
        u32 new_capacity = cap;
        if (cap <= n && self->step != 0)
            new_capacity = (index / self->step + 1) * self->step;
        if ((s32)new_capacity <= (s32)index)
            for (;;) {
            }
        if (cap < new_capacity) {
            p = MoveTo(self, new_capacity);
            index = self->count;
            self->data = p;
            self->capacity = new_capacity;
        } else {
            p = self->data;
        }
        new (&p[index]) UnkElem50_lc0a480(static_cast<UnkElem50_lc0a480&&>(*value));
    } else {
        if (cap <= n && self->step != 0) {
            u32 grown = (n / self->step + 1) * self->step;
            if (cap < grown) {
                UnkElem50_lc0a480* q = MoveTo(self, grown);
                n = self->count;
                self->data = q;
                self->capacity = grown;
            }
        }
        for (u32 i = n - 1; i >= index; --i) {
            UnkElem50_lc0a480* q = &self->data[i];
            new (q + 1) UnkElem50_lc0a480(static_cast<UnkElem50_lc0a480&&>(*q));
            self->data[i].~UnkElem50_lc0a480();
            if (i == 0)
                break;
        }
        new (&self->data[index]) UnkElem50_lc0a480(static_cast<UnkElem50_lc0a480&&>(*value));
    }
    ++self->count;
}
