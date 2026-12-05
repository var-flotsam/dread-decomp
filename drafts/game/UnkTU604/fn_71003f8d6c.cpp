// Unit 604 of tools/tu_map.py: files an actor under the group keyed by its AI group (making the group on first
// use); a later actor of the group has the weak handle of the group's last member stored in its slot.
// Names and layouts are placeholders.
#include "base/BlockFreeList.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU604.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::IAllocator;

struct UnkPoolNodeList_b256;

template <>
struct base::UnkListOwnerTraits<UnkPoolNodeList_b256> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a32660); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a32680); }
    static char* member_vtable() { return g_block_pool_vtable; }
};

char* fn_71003f9d0c(char* dst, char* src);

struct UnkMemberNode_l3f8d6c {
    void* value;
    UnkMemberNode_l3f8d6c* next;
};

template <class Node>
struct UnkPoolList_l3f8d6c {
    u32 count;
    Node* head;
    Node* tail;
    IAllocator* allocator;
    u32 alloc_flags;
};

struct UnkMemberGroup_l3f8d6c {
    void* vtable;
    UnkPoolList_l3f8d6c<UnkMemberNode_l3f8d6c> members;  // 0x8
    u8 pad_0x30[0x40];
    void* key;  // 0x70
    UnkMemberGroup_l3f8d6c* next;  // 0x78
};
static_assert(sizeof(UnkMemberGroup_l3f8d6c) == 0x80, "");

struct UnkGroupSet_l3f8d6c {
    void* vtable;
    void* base_vtable;
    UnkPoolList_l3f8d6c<UnkMemberGroup_l3f8d6c> groups;  // 0x10
};

struct UnkSource_l3f8d6c {
    u8 pad_0x0[0x10];
    void* group_src;  // 0x10
};

struct UnkActor_l3f8d6c {
    u8 pad_0x0[0x398];
    UnkSource_l3f8d6c* source;  // 0x398
};

struct UnkSlot_l3f8d6c {
    WeakHandle* handle;  // 0x0
    u8 pad_0x8[4];
    bool flag;  // 0xc
};

static inline void PushBack(UnkPoolList_l3f8d6c<UnkMemberNode_l3f8d6c>* list, void* value) {
    auto* node = static_cast<UnkMemberNode_l3f8d6c*>(list->allocator->Allocate(0x10, 8, list->alloc_flags));
    if (!node)
        return;
    node->value = value;
    node->next = nullptr;
    u32 n;
    if (list->count) {
        list->tail->next = node;
        node->next = nullptr;
        n = list->count + 1;
        list->tail = node;
    } else {
        n = 1;
        list->head = node;
        list->tail = node;
    }
    list->count = n;
}

// The destructor of the group made on the stack.
static inline void DestroyNodeList(char* self) {
    using Traits = base::UnkListOwnerTraits<UnkPoolNodeList_b256>;
    *reinterpret_cast<char**>(self) = Traits::vtable() + 0x10;
    *reinterpret_cast<bool*>(self + 0x6c) = true;
    base::refl_FreeListNodes<UnkPoolNodeList_b256, 8>(self);
    *reinterpret_cast<u32*>(self + 8) = 0;
    *reinterpret_cast<char**>(self + 0x10) = nullptr;
    *reinterpret_cast<char**>(self + 0x18) = nullptr;
    *reinterpret_cast<char**>(self + 0x20) = nullptr;
    *reinterpret_cast<char**>(self + 0x30) = Traits::member_vtable() + 0x10;
    if (char* p = *reinterpret_cast<char**>(self + 0x60)) {
        BlockFreeList_Reset(reinterpret_cast<BlockFreeList*>(self + 0x40));
        (*reinterpret_cast<IAllocator**>(self + 0x38))->Free(p);
        *reinterpret_cast<char**>(self + 0x38) = nullptr;
    }
    *reinterpret_cast<char**>(self) = Traits::base_vtable() + 0x10;
    base::refl_FreeListNodes<UnkPoolNodeList_b256, 8>(self);
    *reinterpret_cast<u32*>(self + 8) = 0;
    *reinterpret_cast<char**>(self + 0x10) = nullptr;
    *reinterpret_cast<char**>(self + 0x18) = nullptr;
}

static inline UnkMemberGroup_l3f8d6c* NthGroup(UnkGroupSet_l3f8d6c* set, u32 i) {
    UnkMemberGroup_l3f8d6c* g = set->groups.head;
    for (u32 k = 0; k < i; ++k)
        g = g->next;
    return g;
}

static inline UnkMemberNode_l3f8d6c* NthMember(UnkMemberGroup_l3f8d6c* g, u32 i) {
    UnkMemberNode_l3f8d6c* e = g->members.head;
    for (u32 k = 0; k < i; ++k)
        e = e->next;
    return e;
}

void fn_71003f8d6c(UnkGroupSet_l3f8d6c* self, UnkActor_l3f8d6c* actor) {
    if (!fn_71003f92ac(actor))
        return;
    char* data = fn_71003f92ac(actor);
    if (!actor->source || !actor->source->group_src)
        return;
    void* key = fn_71011277a4(actor->source->group_src);
    if (!key)
        return;
    auto* slot = reinterpret_cast<UnkSlot_l3f8d6c*>(data + 0x146d0);

    for (u32 i = 0; i != self->groups.count; ++i) {
        if (NthGroup(self, i)->key != key)
            continue;
        slot->flag = false;
        u32 members = NthGroup(self, i)->members.count;
        UnkMemberNode_l3f8d6c* last = NthMember(NthGroup(self, i), members - 1);
        auto* target = static_cast<UnkWeakTarget*>(last->value);
        AssignRef(&slot->handle, target ? GetWeakHandle(target) : nullptr);
        UnkMemberGroup_l3f8d6c* g = nullptr;
        if (i < self->groups.count) {
            UnkMemberGroup_l3f8d6c** pp = &self->groups.head;
            for (u32 k = 0; k != self->groups.count; ++k) {
                UnkMemberGroup_l3f8d6c* c = *pp;
                if (k == i) {
                    g = c;
                    break;
                }
                pp = &c->next;
            }
        }
        PushBack(&g->members, static_cast<void*>(actor));
        return;
    }

    slot->flag = true;
    alignas(8) char tmp[0x80];
    fn_71003fa9fc(tmp, 0x10, 0, 0x13, nullptr);
    auto* group = reinterpret_cast<UnkMemberGroup_l3f8d6c*>(tmp);
    group->key = key;
    PushBack(&group->members, static_cast<void*>(actor));
    auto* node = static_cast<UnkMemberGroup_l3f8d6c*>(
        self->groups.allocator->Allocate(0x80, 8, self->groups.alloc_flags));
    if (node) {
        fn_71003f9d0c(reinterpret_cast<char*>(node), tmp);
        node->key = group->key;
        node->next = nullptr;
        if (self->groups.count) {
            self->groups.tail->next = node;
            node->next = nullptr;
            self->groups.tail = node;
            self->groups.count = self->groups.count + 1;
        } else {
            self->groups.head = node;
            self->groups.tail = node;
            self->groups.count = 1;
        }
    }
    DestroyNodeList(tmp);
}
