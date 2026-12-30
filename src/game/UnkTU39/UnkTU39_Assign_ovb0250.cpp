// Unit 39 of tools/tu_map.py (no reliable name): the copy assignment of a keyed list whose callback set is told
// (with false) when the list becomes empty: releases every node (id and memory), then appends a copy of each of
// the source's nodes, using the list's own allocator and tag. Returns the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/NamedHolds.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU39.h"

using base::global::CStrId;

void* fn_710002f90c(void* dst, const void* src) {
    base::NamedHolds* self = static_cast<base::NamedHolds*>(dst);
    const base::NamedHolds* other = static_cast<const base::NamedHolds*>(src);
    base::NamedHolds::Hold* node = self->first;
    u32 old_count = self->count;
    if (node) {
        base::NamedHolds::Hold* next = node->next;
        for (;;) {
            node->name.Reset();
            self->allocator->Free(node);
            if (!next)
                break;
            node = next;
            next = next->next;
        }
    }
    self->count = 0;
    self->first = nullptr;
    self->last = nullptr;
    if (old_count != 0) {
        bool arg = false;
        fn_71000303c0(&self->callbacks, &arg);
    }
    for (const base::NamedHolds::Hold* n = other->first; n; n = n->next) {
        void* mem = self->allocator->Allocate(sizeof(base::NamedHolds::Hold), 8, self->flags);
        if (!mem)
            continue;
        base::NamedHolds::Hold* copy = new (mem) base::NamedHolds::Hold{n->name, n->time, nullptr};
        u32 new_count;
        if (self->count == 0) {
            self->first = copy;
            self->last = copy;
            new_count = 1;
        } else {
            base::NamedHolds::Hold* last = self->last;
            last->next = copy;
            copy->next = nullptr;
            self->last = copy;
            new_count = self->count + 1;
        }
        self->count = new_count;
    }
    return self;
}
