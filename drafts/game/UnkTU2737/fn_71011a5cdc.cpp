#include "types.h"
#include "base/global/CRntString.h"

struct UnkScheduler_b0253;
struct UnkTimed_b0253;

void fn_71011a5958(UnkScheduler_b0253* self, UnkTimed_b0253* object);

// The name of a timed object.
const char* fn_7101073c20(UnkTimed_b0253* object);

struct Unk0_71011a5cdc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(void* node);
};

struct Unk2_71011a5cdc {
    UnkTimed_b0253* value;     // 0x0
    Unk2_71011a5cdc* next;  // 0x8
};

struct UnkList_71011a5cdc {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8
    u8 pad_0xc[0x4];
    Unk2_71011a5cdc* head;            // 0x10
    Unk2_71011a5cdc* tail;            // 0x18
    Unk0_71011a5cdc* allocator;  // 0x20
    u8 pad_0x28[0x8];
};

struct UnkScheduler_71011a5cdc {
    UnkList_71011a5cdc all;      // 0x0
    UnkList_71011a5cdc pending;  // 0x30
};

// Unlinks a node (found from the head) and frees it; returns the node after it, or null when
// the node is not in the list.
static inline Unk2_71011a5cdc* EraseNode(UnkList_71011a5cdc& list, Unk2_71011a5cdc* node) {
    Unk2_71011a5cdc* last = nullptr;
    Unk2_71011a5cdc* it = list.head;
    while (it) {
        Unk2_71011a5cdc* prev = last;
        last = it;
        it = it->next;
        if (last != node)
            continue;
        if (prev)
            prev->next = it;
        else
            list.head = it;
        if (prev && list.tail == node)
            list.tail = prev;
        if (--list.count == 0) {
            list.head = nullptr;
            list.tail = nullptr;
        }
        list.allocator->vf_0x48(node);
        return it;
    }
    return nullptr;
}

// Finishes every object with the given name and drops the waiting ones with that name.
void fn_71011a5cdc(UnkScheduler_71011a5cdc* self, const base::global::CRntString* name) {
    for (Unk2_71011a5cdc* n = self->all.head; n; n = n->next) {
        if (CRntString_EqualsCString(name, fn_7101073c20(n->value)))
            fn_71011a5958(reinterpret_cast<UnkScheduler_b0253*>(self), n->value);
    }
    for (Unk2_71011a5cdc* n = self->pending.head; n;) {
        if (CRntString_EqualsCString(name, fn_7101073c20(n->value)))
            n = EraseNode(self->pending, n);
        else
            n = n->next;
    }
}
