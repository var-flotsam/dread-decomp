// Unit 2661 (CCutscene::CTunableCutscene): moves a 0x30-byte polymorphic holder into an engine array at the
// given index, shifting the later ones up: CRntVector::Insert written out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkTunableHolderInsert_l06f88c.h"
#include "types.h"

using Holder = UnkTunableHolder_l06f88c;

void fn_710106fb74(UnkTunableHolders_l06f88c* self, Holder* value, u32 index) {
    u32 cap = self->capacity;
    u32 count = self->count;
    if (count == index) {
        Holder* p;
        u32 new_capacity = cap;
        if (cap <= count && self->step != 0)
            new_capacity = (index / self->step + 1) * self->step;
        if ((s32)new_capacity <= (s32)index)
            for (;;) {
            }
        if (cap < new_capacity) {
            p = MoveHoldersTo(self, new_capacity);
            index = self->count;
            self->data = p;
            self->capacity = new_capacity;
        } else {
            p = self->data;
        }
        new (&p[index]) Holder(static_cast<Holder&&>(*value));
    } else {
        if (cap <= count && self->step != 0) {
            u32 grown = (count / self->step + 1) * self->step;
            if (cap < grown) {
                Holder* q = MoveHoldersTo(self, grown);
                count = self->count;
                self->data = q;
                self->capacity = grown;
            }
        }
        for (u32 i = count - 1; i >= index; --i) {
            Holder* q = &self->data[i];
            new (q + 1) Holder(static_cast<Holder&&>(*q));
            self->data[i].~Holder();
            if (i == 0)
                break;
        }
        new (&self->data[index]) Holder(static_cast<Holder&&>(*value));
    }
    ++self->count;
}
