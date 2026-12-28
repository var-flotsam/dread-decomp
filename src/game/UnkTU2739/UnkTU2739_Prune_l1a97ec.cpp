// Unit 2739: walks the item list at +0xc8 and drops every item that is no longer active, or whose
// value at vf_0x148 is out of [0, 6] while vf_0x78 is past 6, handing each dropped one to
// fn_71011a91c4; then finishes with fn_71011a9980.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU2739.h"
#include "types.h"

struct UnkPrunedItem_l1a97ec {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual bool vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual bool vf_0x70();
    virtual f32 vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual f32 vf_0x148();
};

struct UnkPruneNode_l1a97ec {
    UnkPrunedItem_l1a97ec* item;
    UnkPruneNode_l1a97ec* next;
};

struct UnkPruneOwner_l1a97ec {
    u8 pad_0x0[0xc8];
    u32 count;
    UnkPruneNode_l1a97ec* head;
    UnkPruneNode_l1a97ec* tail;
    base::IAllocator* allocator;
};

// Unlinks `node` and frees it; the node after it, or null when it is not in the list.
static inline UnkPruneNode_l1a97ec* Erase(UnkPruneOwner_l1a97ec* self, UnkPruneNode_l1a97ec* node) {
    UnkPruneNode_l1a97ec* prev = nullptr;
    UnkPruneNode_l1a97ec* cur = self->head;
    UnkPruneNode_l1a97ec* next;
    UnkPruneNode_l1a97ec* last = nullptr;
    for (;;) {
        if (!cur)
            return nullptr;
        prev = last;
        next = cur->next;
        if (cur == node)
            break;
        last = cur;
        cur = next;
    }
    if (prev) {
        prev->next = next;
        if (self->tail == node)
            self->tail = prev;
    } else {
        self->head = next;
    }
    if (--self->count == 0) {
        self->head = nullptr;
        self->tail = nullptr;
    }
    self->allocator->Free(node);
    return next;
}

// The frame time, which every caller passes, is not read.
void fn_71011a97ec(UnkPruneOwner_l1a97ec* self, f32) {
    UnkPruneNode_l1a97ec* node = self->head;
    while (node) {
        UnkPrunedItem_l1a97ec* item = node->item;
        if (!item->vf_0x70() || !item->vf_0x58()) {
            node = Erase(self, node);
            fn_71011a91c4(reinterpret_cast<UnkModelManager*>(self), item, 0);
            continue;
        }
        f32 t = item->vf_0x148();
        if ((t < 0.0f || t > 6.0f) && item->vf_0x78() > 6.0f) {
            node = Erase(self, node);
            fn_71011a91c4(reinterpret_cast<UnkModelManager*>(self), item, 0);
            continue;
        }
        node = node->next;
    }
    fn_71011a9980(reinterpret_cast<UnkQueueOwner*>(self));
}
