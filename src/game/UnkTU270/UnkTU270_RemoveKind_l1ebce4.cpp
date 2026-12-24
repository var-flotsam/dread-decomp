// Unit 270: takes every entry of one kind out of the pool, first one first.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkEntryPool270.h"

void fn_71001ebce4(UnkEntryPool270* self, s32 kind) {
    if (self->disabled != 0)
        return;
    self->changed = true;
    for (;;) {
        UnkEntryPoolItem270** table = self->Table(kind);
        if (*self->Count(kind) == 0)
            return;
        self->Remove(table[0]);
    }
}
