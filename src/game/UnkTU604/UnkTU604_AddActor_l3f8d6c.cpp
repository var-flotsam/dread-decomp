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

template <class T>
struct UnkList_l3f8d6c {
    struct Node {
        T value;
        Node* next;

        explicit Node(const T& v) : value(v), next(nullptr) {}
        static void* operator new(size_t, void* storage) noexcept { return storage; }
    };

    void** vtable;
    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u32 flags;

    T& operator[](u32 index) const {
        Node* node = head;
        for (u32 i = 0; i < index; ++i)
            node = node->next;
        return node->value;
    }

    // The node reached in `index` steps, or null when the list is shorter.
    Node* NodeAt(u32 index) {
        const u32 n = count;
        Node** link = &head;
        for (u32 i = 0; i != n; ++i) {
            Node* node = *link;
            if (i == index)
                return node;
            link = &node->next;
        }
        return nullptr;
    }

    // The element at an index, or null past the end.
    T* Find(u32 index) { return index < count ? reinterpret_cast<T*>(NodeAt(index)) : nullptr; }

    // Gives the index of the first element equal to `key`, if there is one.
    template <class K>
    bool IndexOf(const K& key, u32* index) const {
        for (u32 i = 0; i < count; ++i) {
            if ((*this)[i] == key) {
                *index = i;
                return true;
            }
        }
        return false;
    }

    void Append(Node* node) {
        if (count == 0) {
            head = tail = node;
            count = 1;
        } else {
            tail->next = node;
            node->next = nullptr;
            tail = node;
            ++count;
        }
    }

    void Add(const T& value) {
        if (Node* node = new (allocator->Allocate(sizeof(Node), 8, flags)) Node(value))
            Append(node);
    }

    void Clear() {
        for (Node* n = head; n;) {
            Node* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkActorListBase_l3f8d6c : UnkList_l3f8d6c<void*> {
    ~UnkActorListBase_l3f8d6c() {
        vtable = g_unk_7101a32680 + 2;
        Clear();
    }
};

struct UnkActorList_l3f8d6c : UnkActorListBase_l3f8d6c {
    char* pool_vtable;  // 0x30
    base::IAllocator* pool_parent;
    BlockFreeList pool_blocks;  // 0x40
    u32 used_blocks;
    bool ignore_frees;

    UnkActorList_l3f8d6c() { fn_71003fa9fc(this, 0x10, 0, 0x13, nullptr); }
    UnkActorList_l3f8d6c(const UnkActorList_l3f8d6c& other) {
        fn_71003f9d0c(reinterpret_cast<UnkValueList_l3f9d0c*>(this), reinterpret_cast<const UnkValueList_l3f9d0c*>(&other));
    }
    ~UnkActorList_l3f8d6c() {
        vtable = g_unk_7101a32660 + 2;
        ignore_frees = true;
        Clear();
        allocator = nullptr;
        pool_vtable = g_block_pool_vtable + 0x10;
        if (void* buffer = pool_blocks.buffer) {
            BlockFreeList_Reset(&pool_blocks);
            pool_parent->Free(buffer);
            pool_parent = nullptr;
        }
    }
};
static_assert(sizeof(UnkActorList_l3f8d6c) == 0x70, "layout");

struct UnkActorGroup_l3f8d6c {
    UnkActorList_l3f8d6c members;
    void* ai_group;  // 0x70

    explicit UnkActorGroup_l3f8d6c(void* key) : ai_group(key) {}
    UnkActorGroup_l3f8d6c(const UnkActorGroup_l3f8d6c& other) : members(other.members), ai_group(other.ai_group) {}
    bool operator==(void* key) const { return ai_group == key; }
};
static_assert(sizeof(UnkActorGroup_l3f8d6c) == 0x78, "layout");

struct UnkGroups_l3f8d6c {
    void** vtable;
    UnkList_l3f8d6c<UnkActorGroup_l3f8d6c> groups;  // 0x8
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

// CLEANUP(steering): barrier: keeps the two walks to the actor's group apart, and the head's load off the kept address
void fn_71003f8d6c(void* registry, void* owner) {
    auto* self = static_cast<UnkGroups_l3f8d6c*>(registry);
    auto* actor = static_cast<UnkActor_l3f8d6c*>(owner);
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
    if (self->groups.IndexOf(key, &index)) {
        follow.is_first = false;
        // Barrier: the list's head is read through the registry.
        asm("" : : "r"(self));
        auto* group = &self->groups[index];
        // Barrier: the second walk to the group tests the index again.
        asm("" : "+r"(group));
        const u32 count = group->members.count;
        auto* last = static_cast<UnkWeakTarget*>(self->groups[index].members[count - 1]);
        AssignRef(&follow.previous, last ? GetWeakHandle(last) : nullptr);
        self->groups.Find(index)->members.Add(actor);
    } else {
        follow.is_first = true;
        UnkActorGroup_l3f8d6c group(key);
        group.members.Add(actor);
        self->groups.Add(group);
    }
}
