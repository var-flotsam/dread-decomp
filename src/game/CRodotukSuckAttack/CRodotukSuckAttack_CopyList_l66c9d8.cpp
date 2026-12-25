// CRodotukSuckAttack unit: copy constructor of the list of counted references (nodes of a counted
// reference and the next node, from the source's allocator).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "game/CRodotukSuckAttack.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkRefNode_l66c9d8 {
    explicit UnkRefNode_l66c9d8(const UnkRefNode_l66c9d8* other) : ref(nullptr) {
        AssignRef(&ref, other->ref);
        next = nullptr;
    }

    UnkRefObject* ref;
    UnkRefNode_l66c9d8* next;
};

struct UnkRefList_l66c9d8 {
    void** vtable;
    u32 count;
    UnkRefNode_l66c9d8* head;
    UnkRefNode_l66c9d8* tail;
    base::IAllocator* allocator;
    u32 tag;
};

void fn_710066c9d8(char* dst, const char* src) {
    UnkRefList_l66c9d8* self = reinterpret_cast<UnkRefList_l66c9d8*>(dst);
    const UnkRefList_l66c9d8* other = reinterpret_cast<const UnkRefList_l66c9d8*>(src);
    self->count = 0;
    self->vtable = g_unk_7101a5db18 + 2;
    self->head = nullptr;
    self->tail = nullptr;
    self->allocator = other->allocator;
    self->tag = other->tag;
    for (const UnkRefNode_l66c9d8* n = other->head; n; n = n->next) {
        void* mem = self->allocator->Allocate(sizeof(UnkRefNode_l66c9d8), 8, self->tag);
        if (!mem)
            continue;
        UnkRefNode_l66c9d8* node = new (mem) UnkRefNode_l66c9d8(n);
        u32 new_count;
        if (self->count == 0) {
            self->head = node;
            self->tail = node;
            new_count = 1;
        } else {
            UnkRefNode_l66c9d8* last = self->tail;
            last->next = node;
            node->next = nullptr;
            self->tail = node;
            new_count = self->count + 1;
        }
        self->count = new_count;
    }
}
