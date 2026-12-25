// Unit 604 of tools/tu_map.py (no name hint): sets the flag at +0x1471c in the data (fn_71003f92ac) of every other
// member of the actor's AI group. The lists are those of UnkTU604_Lists_ovb0256.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2704.h"
#include "game/UnkTU604.h"
#include "types.h"

// CLEANUP(steering): noduplicate: keeps the loop that calls it from being unswitched on the group's index
char* fn_71003f92ac(void* value) __attribute__((noduplicate));

// A singly linked list of T.
template <class T>
struct UnkList_l3fa71c {
    struct Node {
        T value;
        Node* next;
    };

    void** vtable;
    u32 count;
    Node* head;
    Node* tail;
    void* allocator;
    u32 flags;

    T& operator[](u32 index) const {
        Node* node = head;
        for (u32 i = 0; i < index; ++i)
            node = node->next;
        return node->value;
    }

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
};

// The members the registry keeps for one AI group.
struct UnkActorGroup_l3fa71c {
    UnkList_l3fa71c<void*> members;
    u8 pool[0x40];   // 0x30
    void* ai_group;  // 0x70

    bool operator==(void* key) const { return ai_group == key; }
};
static_assert(sizeof(UnkActorGroup_l3fa71c) == 0x78, "layout");

struct UnkRegistry_l3fa71c {
    void** vtable;
    UnkList_l3fa71c<UnkActorGroup_l3fa71c> groups;  // 0x8
};

struct UnkMemberData_l3fa71c {
    u8 pad_0x0[0x1471c];
    bool flag;  // 0x1471c
};

struct UnkGroupSource_l3fa71c {
    u8 pad_0x0[0x10];
    void* target;  // 0x10
};

struct UnkActor_l3fa71c {
    u8 pad_0x0[0x398];
    UnkGroupSource_l3fa71c* group_source;  // 0x398
};

// The group's member `index`.
static inline void* MemberAt(const UnkRegistry_l3fa71c* self, u32 group, u32 index) {
    // CLEANUP(steering): barrier: every access reads the group list again
    __asm__ volatile("" : : : "memory");
    return self->groups[group].members[index];
}

// The registry and the actor arrive untyped: the caller (fn_71003f8210) holds the registry as raw storage.
void fn_71003fa71c(void* registry, void* id) {
    auto* self = static_cast<UnkRegistry_l3fa71c*>(registry);
    auto* actor = static_cast<UnkActor_l3fa71c*>(id);
    if (!actor->group_source || !actor->group_source->target)
        return;
    void* ai_group = fn_71011277a4(actor->group_source->target);
    if (!ai_group)
        return;
    u32 group;
    if (!self->groups.IndexOf(ai_group, &group))
        return;
    const u32 count = self->groups[group].members.count;
    for (u32 i = 0; i < count; ++i) {
        void* member = MemberAt(self, group, i);
        if (member && member != id)
            reinterpret_cast<UnkMemberData_l3fa71c*>(fn_71003f92ac(MemberAt(self, group, i)))->flag = true;
    }
}
