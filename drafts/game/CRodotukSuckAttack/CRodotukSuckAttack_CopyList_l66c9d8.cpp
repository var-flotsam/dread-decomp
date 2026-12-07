// CRodotukSuckAttack unit: copy constructor of the list of counted references (nodes of a
// counted reference and the next node, from the source's allocator). Names and layouts are placeholders.
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "game/CRodotukSuckAttack.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

struct UnkRefNode_l66c9d8 {
    UnkRefObject* ref;
    UnkRefNode_l66c9d8* next;
};

using UnkRefList_l66c9d8 = base::UnkVtableList<UnkRefNode_l66c9d8>;

void fn_710066c9d8(UnkRefList_l66c9d8* self, const UnkRefList_l66c9d8* other) {
    self->count = 0;
    self->vtable = g_unk_7101a5db18 + 2;
    self->head = nullptr;
    self->tail = nullptr;
    self->allocator = other->allocator;
    self->flags = other->flags;
    for (const UnkRefNode_l66c9d8* n = other->head; n; n = n->next) {
        UnkRefNode_l66c9d8* node =
            static_cast<UnkRefNode_l66c9d8*>(self->allocator->Allocate(sizeof(UnkRefNode_l66c9d8), 8, self->flags));
        if (!node)
            continue;
        node->ref = nullptr;
        UnkRefObject* p = n->ref;
        if (p) {
            ++p->ref_count;
            if (UnkRefObject* old = node->ref) {
                if (--old->ref_count == 0)
                    old->vf_0x10();
            }
            node->ref = p;
        }
        node->next = nullptr;
        u32 new_count;
        if (self->count == 0) {
            self->head = node;
            self->tail = node;
            new_count = 1;
        } else {
            UnkRefNode_l66c9d8* last = self->tail;
            last->next = node;
            node->next = nullptr;
            new_count = self->count + 1;
            self->tail = node;
        }
        self->count = new_count;
    }
}
