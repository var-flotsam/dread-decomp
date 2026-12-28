// Unit 604 (no name hint): takes an actor out of the registry's group for its AI group. The group goes when it
// has no member left; otherwise, unless the actor was the group's first member, the members from its old place on
// are refreshed (fn_71003f9fe0). The lists are those of UnkTU604_Lists_ovb0256.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockPool.h"
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU604.h"
#include "types.h"

struct UnkListGroup_b256;
struct UnkListGroups_b256;
struct UnkWeakTarget;
void fn_71003f9b58(UnkListGroups_b256* self, void* key, void* target);
void fn_71003f9fe0(UnkNoArg, UnkListGroup_b256* list, u32 start, UnkWeakTarget* target);

// A singly linked list of T whose nodes come from `allocator`.
template <class T>
struct UnkList_l3f9388 {
    struct Node {
        T value;
        Node* next;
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

    // Removes the first element equal to `value`.
    void Remove(const T& value) {
        for (T* element = First(); element; element = Next(element)) {
            if (*element == value) {
                RemoveNode(reinterpret_cast<Node*>(element));
                return;
            }
        }
    }

    // The elements in order: a node starts with its element, so a pointer to one is a pointer to the other.
    T* First() const { return reinterpret_cast<T* const&>(head); }
    static T* Next(const T* element) { return reinterpret_cast<T* const&>(reinterpret_cast<const Node*>(element)->next); }
    void RemoveNode(Node* node) {
        Node* prev = nullptr;
        for (Node* n = head; n;) {
            Node* next = n->next;
            if (n == node) {
                if (prev) {
                    prev->next = next;
                    if (tail == node)
                        tail = prev;
                } else {
                    head = next;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                DeleteNode(node);
                return;
            }
            prev = n;
            n = next;
        }
    }

    void DeleteNode(Node* node) {
        if (node) {
            node->~Node();
            allocator->Free(node);
        }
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

struct UnkActorListBase_l3f9388 : UnkList_l3f9388<void*> {
    UnkActorListBase_l3f9388() = default;
    ~UnkActorListBase_l3f9388() {
        vtable = g_unk_7101a32680 + 2;
        Clear();
    }
};

// A group's members, with the pool their nodes come from.
struct UnkActorList_l3f9388 : UnkActorListBase_l3f9388 {
    base::BlockPool pool;  // 0x30

    UnkActorList_l3f9388(const UnkActorList_l3f9388& other);  // fn_71003f9d0c
    ~UnkActorList_l3f9388() {
        vtable = g_unk_7101a32660 + 2;
        pool.ignore_frees = true;
        Clear();
        allocator = nullptr;
    }
};
static_assert(sizeof(UnkActorList_l3f9388) == 0x70, "layout");

// The members the registry keeps for one AI group; groups are told apart by it alone.
struct UnkActorGroup_l3f9388 {
    UnkActorList_l3f9388 members;
    void* ai_group;  // 0x70

    bool operator==(const UnkActorGroup_l3f9388& other) const { return ai_group == other.ai_group; }
    bool operator==(void* key) const { return ai_group == key; }
};
static_assert(sizeof(UnkActorGroup_l3f9388) == 0x78, "layout");

struct UnkRegistry_l3f9388 {
    void** vtable;
    UnkList_l3f9388<UnkActorGroup_l3f9388> groups;  // 0x8
};

struct UnkHandle_l3f9388 {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

struct UnkGroupSource_l3f9388 {
    u8 pad_0x0[0x10];
    void* target;  // 0x10
};

struct UnkActor_l3f9388 {
    u8 pad_0x0[0x398];
    UnkGroupSource_l3f9388* group_source;  // 0x398
};

struct UnkMemberSlot_l3f9388 {
    UnkHandle_l3f9388* previous;  // 0x0: the member before this one
    u8 pad_0x8[0x4];
    bool first;  // 0xc: the group had no member before this one
};

struct UnkMemberData_l3f9388 {
    u8 pad_0x0[0x146d0];
    UnkMemberSlot_l3f9388 slot;  // 0x146d0
};

// Both take their own copy of the group's members.
static inline bool PlaceOf(UnkActorList_l3f9388 members, void* actor, u32* place) {
    return members.IndexOf(actor, place);
}
static inline void RefreshFrom(UnkActorList_l3f9388 members, u32 place, UnkWeakTarget* previous) {
    fn_71003f9fe0(UnkNoArg(), reinterpret_cast<UnkListGroup_b256*>(&members), place, previous);
}

void fn_71003f9388(void* registry, void* id, u32 flag) {
    auto* self = static_cast<UnkRegistry_l3f9388*>(registry);
    auto* actor = static_cast<UnkActor_l3f9388*>(id);
    if (!fn_71003f92ac(actor))
        return;
    UnkMemberSlot_l3f9388* slot = &reinterpret_cast<UnkMemberData_l3f9388*>(fn_71003f92ac(actor))->slot;
    if (!actor->group_source || !actor->group_source->target)
        return;
    void* ai_group = fn_71011277a4(actor->group_source->target);
    if (!ai_group)
        return;

    bool was_first = false;
    if (slot->first) {
        fn_71003f9b58(reinterpret_cast<UnkListGroups_b256*>(self), ai_group, actor);
        was_first = true;
    }

    u32 group;
    if (!self->groups.IndexOf(ai_group, &group))
        return;
    u32 place;
    bool missing = !PlaceOf(self->groups.Find(group)->members, id, &place);
    self->groups.Find(group)->members.Remove(id);

    const u32 total = self->groups.count;
    if (self->groups[group].members.count == 0) {
        for (u32 i = 0; i < total; ++i) {
            if (self->groups[i] == ai_group) {
                if (auto* empty = self->groups.NodeAt(i))
                    self->groups.Remove(empty->value);
                return;
            }
        }
    } else {
        if (was_first || missing)
            return;
        UnkWeakTarget* previous = slot->previous ? slot->previous->target : nullptr;
        RefreshFrom(self->groups.Find(group)->members, place, previous);
    }
}
