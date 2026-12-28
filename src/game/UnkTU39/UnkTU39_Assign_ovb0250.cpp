// Unit 39 of tools/tu_map.py (no reliable name): the copy assignment of a keyed list whose callback set is told
// (with false) when the list becomes empty: releases every node (id and memory), then appends a copy of each of
// the source's nodes, using the list's own allocator and tag. Returns the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkKeyNode_b0250.h"
#include "game/UnkTU39.h"

using base::DeferredCallback;
using base::DeferredSet;
using base::global::CStrId;

struct UnkKeyList_b0250_02f90c {
    void** vtable;
    u32 count;
    UnkKeyNode_b0250* head;
    UnkKeyNode_b0250* tail;
    base::IAllocator* allocator;
    u32 tag;
    DeferredSet<DeferredCallback<bool>> on_change;  // 0x30
};

void* fn_710002f90c(void* dst, const void* src) {
    UnkKeyList_b0250_02f90c* self = static_cast<UnkKeyList_b0250_02f90c*>(dst);
    const UnkKeyList_b0250_02f90c* other = static_cast<const UnkKeyList_b0250_02f90c*>(src);
    UnkKeyNode_b0250* node = self->head;
    u32 old_count = self->count;
    if (node) {
        UnkKeyNode_b0250* next = node->next;
        for (;;) {
            node->id.Reset();
            self->allocator->Free(node);
            if (!next)
                break;
            node = next;
            next = next->next;
        }
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
    if (old_count != 0) {
        bool arg = false;
        fn_71000303c0(&self->on_change, &arg);
    }
    for (const UnkKeyNode_b0250* n = other->head; n; n = n->next) {
        void* mem = self->allocator->Allocate(sizeof(UnkKeyNode_b0250), 8, self->tag);
        if (!mem)
            continue;
        UnkKeyNode_b0250* copy = new (mem) UnkKeyNode_b0250(n);
        u32 new_count;
        if (self->count == 0) {
            self->head = copy;
            self->tail = copy;
            new_count = 1;
        } else {
            UnkKeyNode_b0250* last = self->tail;
            last->next = copy;
            copy->next = nullptr;
            self->tail = copy;
            new_count = self->count + 1;
        }
        self->count = new_count;
    }
    return self;
}
