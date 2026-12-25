// CSpawnPointComponent unit (unit 2704): moves a holder (0x40 bytes, polymorphic) into the holder array at an
// index, shifting the later entries up one place (growing the array first when it is full):
// CRntVector::Insert written out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CSpawnGroupComponent.h"
#include "game/UnkSpawnHolder.h"
#include "game/UnkTU2704.h"
#include "types.h"

using UnkHolders_l1320dc = base::global::CRntVector<UnkSpawnHolder>;

// Allocates new_capacity holders and moves the holders over, freeing the old array.
static inline UnkSpawnHolder* MoveTo(UnkHolders_l1320dc* v, u32 new_capacity) {
    UnkSpawnHolder* p =
        static_cast<UnkSpawnHolder*>(v->allocator->Allocate((u64)new_capacity * sizeof(UnkSpawnHolder), 8, v->flags));
    if (UnkSpawnHolder* src = v->data) {
        UnkSpawnHolder* dst = p;
        for (u32 i = 0; i < v->count; ++i) {
            fn_710111fd80(dst, src);
            (src++)->~UnkSpawnHolder();
            ++dst;
        }
        v->allocator->Free(v->data);
    }
    return p;
}

void fn_71011320dc(UnkHolders_l1320dc* self, UnkSpawnHolder* value, u32 index) {
    u32 cap = self->capacity;
    u32 n = self->count;
    UnkSpawnHolder* p;
    if (n == index) {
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
    } else {
        if (cap <= n && self->step != 0) {
            u32 grown = (n / self->step + 1) * self->step;
            if (cap < grown) {
                UnkSpawnHolder* q = MoveTo(self, grown);
                n = self->count;
                self->data = q;
                self->capacity = grown;
            }
        }
        for (u32 i = n - 1; i >= index; --i) {
            UnkSpawnHolder* q = &self->data[i];
            fn_710111fd80(q + 1, q);
            self->data[i].~UnkSpawnHolder();
            if (i == 0)
                break;
        }
        p = self->data;
    }
    fn_710111fd80(&p[index], value);
    ++self->count;
}
