// CFlockingSwarmControllerComponent unit: adds an entry to the swarm's group at an index; when the
// group was empty (and the swarm is not in state 3), it flags every entry of the index's list and
// drops the index from the swarm's list of empty groups.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "types.h"

struct UnkEntryList_fs {
    UnkEntry** data;
    u32 count;
};

struct UnkArray_fs {
    void* data;
    u32 count;
};

// A group: the entries in it (a base::global::CRntVector of pointers), then more.
struct UnkSwarmGroup_l73912c {
    base::global::CRntVector<UnkEntry*> entries;
};

// An index of an empty group, with a word.
struct UnkEmptyGroup_l73912c {
    u32 index;
    u32 field_0x4;
};

using UnkEmptyGroups_l73912c = base::global::CRntVector<UnkEmptyGroup_l73912c>;

// A forward iterator over the empty groups.
struct UnkEmptyGroupIter_l73912c {
    UnkEmptyGroup_l73912c* group;

    UnkEmptyGroup_l73912c& operator*() const { return *group; }
    UnkEmptyGroupIter_l73912c& operator++() {
        ++group;
        return *this;
    }
    bool operator!=(const UnkEmptyGroupIter_l73912c& other) const { return group != other.group; }
};

static inline UnkEmptyGroupIter_l73912c Begin(UnkEmptyGroups_l73912c& list) { return {list.data}; }
static inline UnkEmptyGroupIter_l73912c End(UnkEmptyGroups_l73912c& list) { return {list.data + list.count}; }

// The empty group with the given index, or the end.
static inline UnkEmptyGroupIter_l73912c Find(UnkEmptyGroups_l73912c& list, u32 index) {
    for (UnkEmptyGroupIter_l73912c it = Begin(list); it != End(list); ++it)
        if ((*it).index == index)
            return it;
    return End(list);
}

// Removes the element at `index`, moving the later ones down one by one. `groups` is the array's data as the
// caller read it; it is read again after each move, as the count is.
static inline void EraseAt(UnkEmptyGroups_l73912c& list, UnkEmptyGroup_l73912c* groups, u32 index) {
    if (index >= list.count)
        return;
    u64 i = index;
    bool more = i < list.count - 1;
    while (more) {
        UnkEmptyGroup_l73912c* group = &groups[i];
        *group = group[1];
        ++i;
        more = i < list.count - 1;
        groups = list.data;
    }
    list.count = list.count - 1;
}

struct UnkFlockingSwarm_l73912c {
    u8 pad_0x0[0x140];
    UnkArray_fs field_0x140;  // the entry lists, by group index
    u8 pad_0x150[0x18];
    base::global::CRntVector<UnkEmptyGroup_l73912c> empty_groups;  // +0x168
    u8 pad_0x190[0x18];
    UnkArray_fs groups;  // +0x1a8
    u8 pad_0x1b8[0x1d8];
    u32 state;  // +0x390
};
static_assert(__builtin_offsetof(UnkFlockingSwarm_l73912c, empty_groups) == 0x168, "placeholder layout");
static_assert(__builtin_offsetof(UnkFlockingSwarm_l73912c, groups) == 0x1a8, "placeholder layout");
static_assert(__builtin_offsetof(UnkFlockingSwarm_l73912c, state) == 0x390, "placeholder layout");

// The swarm and its member as the unit's caller names them (fn_710073f888.cpp).
struct UnkFlockingSwarm_l73f888;
struct UnkSwarmMember_l73f888;

void fn_710073912c(UnkFlockingSwarm_l73f888* swarm, UnkSwarmMember_l73f888* member, s32 index) {
    auto* self = reinterpret_cast<UnkFlockingSwarm_l73912c*>(swarm);
    auto* group = reinterpret_cast<UnkSwarmGroup_l73912c*>(fn_71007410a4(&self->groups, index));
    u32 previous = group->entries.count;
    group->entries.PushBack(reinterpret_cast<UnkEntry*>(member));
    if (previous != 0 || self->state == 3)
        return;

    UnkEntryList_fs* list = fn_7100738c9c(&self->field_0x140, index);
    for (UnkEntry **it = list->data, **end = list->data + list->count; it != end; ++it)
        fn_7100d35a98(*it, true);

    UnkEmptyGroups_l73912c& empty = self->empty_groups;
    UnkEmptyGroupIter_l73912c it = Find(empty, index);
    if (it != End(empty))
        EraseAt(empty, empty.data, it.group - empty.data);
}
