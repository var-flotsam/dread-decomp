// Unit 39 of tools/tu_map.py (no reliable name): the copy constructor of the keyed list (vtable, count, head, tail,
// allocator and tag, then a deferred callback set at +0x30; nodes of {string id, float, float, next} from the
// allocator). Each node of the source is copied (its id shared, its first float taken) and appended; the
// callback set at +0x30 is then moved over by fn_710003017c (src/game/UnkTU39/UnkTU39_SetMove_ovb0250.cpp).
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

struct UnkKeyList_b0250_ovb0250 {
    void** vtable;
    u32 count;
    UnkKeyNode_b0250* head;
    UnkKeyNode_b0250* tail;
    base::IAllocator* allocator;
    u32 tag;
    DeferredSet<DeferredCallback<f32>> on_change;  // 0x30
};

void MoveConstructFloatCallbackSet(DeferredSet<DeferredCallback<f32>>* self, DeferredSet<DeferredCallback<f32>>* other);

void fn_710002f588(void* dst, const void* src) {
    UnkKeyList_b0250_ovb0250* self = static_cast<UnkKeyList_b0250_ovb0250*>(dst);
    const UnkKeyList_b0250_ovb0250* other = static_cast<const UnkKeyList_b0250_ovb0250*>(src);
    self->count = 0;
    self->vtable = &g_unk_7101a1a090[2];
    self->head = nullptr;
    self->tail = nullptr;
    self->allocator = other->allocator;
    self->tag = other->tag;
    for (const UnkKeyNode_b0250* n = other->head; n; n = n->next) {
        void* mem = self->allocator->Allocate(sizeof(UnkKeyNode_b0250), 8, self->tag);
        if (!mem)
            continue;
        UnkKeyNode_b0250* node = new (mem) UnkKeyNode_b0250(n);
        u32 new_count;
        if (self->count == 0) {
            self->head = node;
            self->tail = node;
            new_count = 1;
        } else {
            UnkKeyNode_b0250* last = self->tail;
            last->next = node;
            node->next = nullptr;
            self->tail = node;
            new_count = self->count + 1;
        }
        self->count = new_count;
    }
    MoveConstructFloatCallbackSet(&self->on_change, const_cast<DeferredSet<DeferredCallback<f32>>*>(&other->on_change));
}
