// Unit 604 of tools/tu_map.py (no name hint): destructors of pooled node lists (the node's destructor body
// inlined into its owners) and a lookup that clears a slot's reference.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNodeOwner.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "game/UnkListEntry_b256.h"
#include "game/UnkListGroup_b256.h"
#include "game/UnkListGroups_b256.h"
#include "game/UnkTU604.h"
#include "types.h"

extern char g_unk_7101a326a0[];

static inline void UnkKeepNode_b256(UnkListNode<8>*) {}

// The destructor of one pooled list (the deleting form's body without the free).
static inline void DestroyNodeList(void* self) {
    reinterpret_cast<UnkNodeOwner<UnkListNode<8>, UnkKeepNode_b256>*>(self)->Destroy(g_unk_7101a32660,
                                                                                     g_unk_7101a32680);
}

void fn_71003fadf4(char* owner, char* list) {
    if (!list)
        return;
    DestroyNodeList(list);
    reinterpret_cast<base::UnkVtableList<UnkListGroup_b256>*>(owner)->allocator->Free(list);
}

void fn_71003facac(char* self) {
    auto* list = reinterpret_cast<base::UnkVtableList<UnkListGroup_b256>*>(self);
    list->vtable = g_unk_7101a326a0 + 0x10;
    UnkListGroup_b256* n = list->head;
    while (n) {
        UnkListGroup_b256* next = n->next;
        DestroyNodeList(n);
        list->allocator->Free(n);
        n = next;
    }
    __builtin_operator_delete(self);
}

extern char g_unk_7101a32640[];

struct UnkListOwner_b256 {
    char* vtable;
    base::UnkVtableList<UnkListGroup_b256> field_0x8;
};

void fn_71003f8b80(char* self) {
    auto* owner = reinterpret_cast<UnkListOwner_b256*>(self);
    owner->vtable = g_unk_7101a32640 + 0x10;
    auto* list = &owner->field_0x8;
    list->vtable = g_unk_7101a326a0 + 0x10;
    UnkListGroup_b256* n = list->head;
    while (n) {
        UnkListGroup_b256* next = n->next;
        DestroyNodeList(n);
        list->allocator->Free(n);
        n = next;
    }
    list->count = 0;
    list->head = nullptr;
    list->tail = nullptr;
}

struct UnkListRef_b256 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
    u32 pad_0xc;
    void* owner;  // 0x10
};

struct UnkListSlot_b256 {
    UnkListRef_b256* ref;  // 0x0
    u8 pad_0x8[4];
    u8 flag;  // 0xc
};

static inline UnkListGroup_b256* NthGroup(UnkListGroup_b256* n, u32 i) {
    for (u32 k = 0; k < i; ++k)
        n = n->next;
    return n;
}

static inline UnkListEntry_b256* NthEntry(UnkListEntry_b256* e, u32 i) {
    for (u32 k = 0; k < i; ++k)
        e = e->next;
    return e;
}

void fn_71003f9b58(UnkListGroups_b256* self, void* key, void* target) {
    u32 total = self->count;
    if (!total)
        return;
    UnkListGroup_b256* head = self->head;
    u32 found = 0;
    for (;; ++found) {
        if (NthGroup(head, found)->key == key)
            break;
        if (found + 1 == total)
            return;
    }
    UnkListGroup_b256* group = head;
    for (u32 k = 0; k != found; ++k) {
        if (k == total - 1)
            return;
        group = group->next;
    }
    if (!group)
        return;
    u32 n = group->count;
    if (!n)
        return;
    for (u32 j = 0; j != n; ++j) {
        UnkListEntry_b256* e = NthEntry(group->head, j);
        UnkListSlot_b256* slot = reinterpret_cast<UnkListSlot_b256*>(fn_71003f92ac(e->value) + 0x146d0);
        UnkListRef_b256* ref = slot->ref;
        void* owner = ref ? ref->owner : nullptr;
        if (owner == target) {
            slot->flag = 1;
            if (ref) {
                if (--ref->ref_count == 0)
                    ref->vf_0x10();
                slot->ref = nullptr;
            }
            return;
        }
    }
}
