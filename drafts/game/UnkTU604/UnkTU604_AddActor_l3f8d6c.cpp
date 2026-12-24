// Unit 604 of tools/tu_map.py: files an actor under the group keyed by its AI group (making the group on first
// use); a later actor of the group has the weak handle of the group's last member stored in its slot.
// Inferred names, layouts and comments are unchecked unless marked.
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

struct UnkValueList_l3f9d0c;
void fn_71003f9d0c(UnkValueList_l3f9d0c* self, const UnkValueList_l3f9d0c* other);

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

    Node* New() { return static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, alloc_flags)); }

    void Append(Node* node) {
        if (count) {
            tail->next = node;
            node->next = nullptr;
            const u32 before = count;
            tail = node;
            count = before + 1;
        } else {
            head = tail = node;
            count = 1;
        }
    }

    Node* Nth(u32 index) {
        Node* node = head;
        for (u32 i = 0; i < index; ++i)
            node = node->next;
        return node;
    }

    // The node at an index, or null past the end.
    Node* Find(u32 index) {
        const u32 n = count;
        if (index < n) {
            Node** link = &head;
            for (u32 i = 0; i != n; ++i) {
                Node* node = *link;
                if (i == index)
                    return node;
                link = &node->next;
            }
        }
        return nullptr;
    }
};

struct UnkMemberGroup_l3f8d6c {
    void* vtable;
    UnkPoolList_l3f8d6c<UnkMemberNode_l3f8d6c> members;  // 0x8
    u8 pad_0x30[0x40];
    void* key;  // 0x70

    void Add(void* value) {
        if (UnkMemberNode_l3f8d6c* node = members.New()) {
            node->value = value;
            node->next = nullptr;
            members.Append(node);
        }
    }
};
static_assert(sizeof(UnkMemberGroup_l3f8d6c) == 0x78, "layout");

struct UnkGroupNode_l3f8d6c {
    UnkMemberGroup_l3f8d6c value;
    UnkGroupNode_l3f8d6c* next;  // 0x78
};

struct UnkGroupSet_l3f8d6c {
    void* vtable;
    void* base_vtable;
    UnkPoolList_l3f8d6c<UnkGroupNode_l3f8d6c> groups;  // 0x10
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
    bool first;  // 0xc: the group had no member yet
};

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

void fn_71003f8d6c(UnkGroupSet_l3f8d6c* self, UnkActor_l3f8d6c* actor) {
    if (!fn_71003f92ac(actor))
        return;
    auto* slot = reinterpret_cast<UnkSlot_l3f8d6c*>(fn_71003f92ac(actor) + 0x146d0);
    if (!actor->source || !actor->source->group_src)
        return;
    void* key = fn_71011277a4(actor->source->group_src);
    if (!key)
        return;

    const u32 total = self->groups.count;
    for (u32 i = 0; i != total; ++i) {
        if (self->groups.Nth(i)->value.key == key) {
            slot->first = false;
            u32 count = self->groups.Nth(i)->value.members.count;
            UnkMemberNode_l3f8d6c* last = self->groups.Nth(i)->value.members.head;
            while (--count)
                last = last->next;
            auto* target = static_cast<UnkWeakTarget*>(last->value);
            AssignRef(&slot->handle, target ? GetWeakHandle(target) : nullptr);
            self->groups.Find(i)->value.Add(actor);
            return;
        }
    }

    slot->first = true;
    alignas(8) char storage[sizeof(UnkMemberGroup_l3f8d6c)];
    fn_71003fa9fc(storage, 0x10, 0, 0x13, nullptr);
    auto* group = reinterpret_cast<UnkMemberGroup_l3f8d6c*>(storage);
    group->key = key;
    group->Add(actor);
    if (UnkGroupNode_l3f8d6c* node = self->groups.New()) {
        fn_71003f9d0c(reinterpret_cast<UnkValueList_l3f9d0c*>(&node->value),
                      reinterpret_cast<UnkValueList_l3f9d0c*>(group));
        node->value.key = group->key;
        node->next = nullptr;
        self->groups.Append(node);
    }
    DestroyNodeList(storage);
}
