// Unit 604 of tools/tu_map.py (no name hint): adds an actor to the list of its AI group. The first actor of a group
// makes the group's list; a later one keeps a weak handle to the member before it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU604.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkValueList_l3f9d0c;
void fn_71003f9d0c(UnkValueList_l3f9d0c* self, const UnkValueList_l3f9d0c* other);

template <class Node>
struct UnkNodeList_l3f8d6c {
    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u32 alloc_flags;

    void* AllocateNode() { return allocator->Allocate(sizeof(Node), 8, alloc_flags); }

    void Append(Node* node) {
        if (count) {
            tail->next = node;
            node->next = nullptr;
            const u32 before = count;
            tail = node;
            count = before + 1;
        } else {
            tail = node;
            head = node;
            count = 1;
        }
    }

    Node* Nth(u32 index) const {
        Node* node = head;
        for (u32 i = 0; i < index; ++i)
            node = node->next;
        return node;
    }

    // The index of the last node of a list that is not empty.
    u32 LastIndex() const {
        return count - 1;
    }

    // The node at an index, or null past the end.
    Node* Find(u32 index) {
        if (index >= count)
            return nullptr;
        Node* node = head;
        for (u32 i = 0; i < count; ++i) {
            if (i == index)
                return node;
            node = node->next;
        }
        return nullptr;
    }

    void FreeNodes() {
        for (Node* node = head; node;) {
            Node* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkMember_l3f8d6c {
    void* actor;
    UnkMember_l3f8d6c* next;
};

// The members of one AI group. The nodes come from the list's own pool.
struct UnkGroup_l3f8d6c {
    void** vtable;
    UnkNodeList_l3f8d6c<UnkMember_l3f8d6c> members;  // 0x8
    char* pool_vtable;                               // 0x30
    base::IAllocator* pool_parent;
    BlockFreeList pool_blocks;  // 0x40
    u32 field_0x68;
    bool field_0x6c;
    void* key;  // 0x70

    explicit UnkGroup_l3f8d6c(void* group_key) {
        fn_71003fa9fc(this, 0x10, 0, 0x13, nullptr);
        key = group_key;
    }
    UnkGroup_l3f8d6c(const UnkGroup_l3f8d6c& other) {
        fn_71003f9d0c(reinterpret_cast<UnkValueList_l3f9d0c*>(this),
                      reinterpret_cast<const UnkValueList_l3f9d0c*>(&other));
        key = other.key;
    }
    ~UnkGroup_l3f8d6c() {
        vtable = g_unk_7101a32660 + 2;
        field_0x6c = true;
        members.FreeNodes();
        members.allocator = nullptr;
        pool_vtable = g_block_pool_vtable + 0x10;
        if (void* buffer = pool_blocks.buffer) {
            BlockFreeList_Reset(&pool_blocks);
            pool_parent->Free(buffer);
            pool_parent = nullptr;
        }
        vtable = g_unk_7101a32680 + 2;
        members.FreeNodes();
    }

    void Add(void* actor) {
        if (auto* node = static_cast<UnkMember_l3f8d6c*>(members.AllocateNode())) {
            node->actor = actor;
            node->next = nullptr;
            members.Append(node);
        }
    }
};
static_assert(sizeof(UnkGroup_l3f8d6c) == 0x78, "layout");

struct UnkGroupNode_l3f8d6c {
    UnkGroup_l3f8d6c group;
    UnkGroupNode_l3f8d6c* next;  // 0x78

    explicit UnkGroupNode_l3f8d6c(const UnkGroup_l3f8d6c& value) : group(value), next(nullptr) {}
    static void* operator new(size_t, void* storage) noexcept { return storage; }
};

struct UnkGroups_l3f8d6c {
    u8 pad_0x0[0x10];
    UnkNodeList_l3f8d6c<UnkGroupNode_l3f8d6c> groups;  // 0x10

    bool FindIndex(const void* key, u32* index) const {
        for (u32 i = 0; i < groups.count; ++i) {
            if (groups.Nth(i)->group.key == key) {
                *index = i;
                return true;
            }
        }
        return false;
    }

    void Add(const UnkGroup_l3f8d6c& group) {
        if (auto* node = new (groups.AllocateNode()) UnkGroupNode_l3f8d6c(group))
            groups.Append(node);
    }
};

struct UnkAI_l3f8d6c {
    u8 pad_0x0[0x10];
    void* group_source;  // 0x10
};

struct UnkActor_l3f8d6c {
    u8 pad_0x0[0x398];
    UnkAI_l3f8d6c* ai;  // 0x398
};

struct UnkFollow_l3f8d6c {
    WeakHandle* previous;  // The member added before this one.
    u8 pad_0x8[4];
    bool is_first;  // 0xc
};

struct UnkActorData_l3f8d6c {
    u8 pad_0x0[0x146d0];
    UnkFollow_l3f8d6c follow;  // 0x146d0
};

void fn_71003f8d6c(UnkGroups_l3f8d6c* self, UnkActor_l3f8d6c* actor) {
    if (!fn_71003f92ac(actor))
        return;
    auto* data = reinterpret_cast<UnkActorData_l3f8d6c*>(fn_71003f92ac(actor));
    if (!actor->ai || !actor->ai->group_source)
        return;
    void* key = fn_71011277a4(actor->ai->group_source);
    if (!key)
        return;

    UnkFollow_l3f8d6c& follow = data->follow;
    u32 index;
    if (self->FindIndex(key, &index)) {
        follow.is_first = false;
        const u32 last_index = self->groups.Nth(index)->group.members.LastIndex();
        auto* last = static_cast<UnkWeakTarget*>(self->groups.Nth(index)->group.members.Nth(last_index)->actor);
        AssignRef(&follow.previous, last ? GetWeakHandle(last) : nullptr);
        self->groups.Find(index)->group.Add(actor);
    } else {
        follow.is_first = true;
        UnkGroup_l3f8d6c group(key);
        group.Add(actor);
        self->Add(group);
    }
}
