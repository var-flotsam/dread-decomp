// Unit 604 of tools/tu_map.py (no name hint): finds an actor in its AI group's list and refreshes the data of the
// entries from it on (fn_71003f6c74). The search goes through a copy of the list. The lists are those of
// UnkTU604_Lists_ovb0256.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "game/UnkListEntry_b256.h"
#include "game/UnkListGroup_b256.h"
#include "game/UnkListGroups_b256.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU604.h"
#include "types.h"

void fn_71003f6c74(char* data);

struct UnkValueList_l3f9d0c;
void fn_71003f9d0c(UnkValueList_l3f9d0c* self, const UnkValueList_l3f9d0c* other);

// A list whose nodes come from its own pool.
struct UnkPooledList_l3fa37c {
    void** vtable;
    u32 count;
    UnkListEntry_b256* head;      // 0x10
    UnkListEntry_b256* tail;      // 0x18
    base::IAllocator* allocator;  // 0x20
    u32 flags;                    // 0x28
    char* pool_vtable;            // 0x30
    base::IAllocator* pool_parent;
    BlockFreeList pool_blocks;  // 0x40
    u32 field_0x68;
    bool field_0x6c;

    explicit UnkPooledList_l3fa37c(const UnkListGroup_b256* other) {
        fn_71003f9d0c(reinterpret_cast<UnkValueList_l3f9d0c*>(this),
                      reinterpret_cast<const UnkValueList_l3f9d0c*>(other));
    }
    ~UnkPooledList_l3fa37c() {
        vtable = g_unk_7101a32660 + 2;
        field_0x6c = true;
        FreeNodes();
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = nullptr;
        pool_vtable = g_block_pool_vtable + 0x10;
        if (void* buffer = pool_blocks.buffer) {
            BlockFreeList_Reset(&pool_blocks);
            pool_parent->Free(buffer);
            pool_parent = nullptr;
        }
        vtable = g_unk_7101a32680 + 2;
        FreeNodes();
        count = 0;
        head = nullptr;
        tail = nullptr;
    }

    void FreeNodes() {
        for (UnkListEntry_b256* n = head; n;) {
            UnkListEntry_b256* next = n->next;
            allocator->Free(n);
            n = next;
        }
    }
};
static_assert(sizeof(UnkPooledList_l3fa37c) == 0x70, "layout");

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

// The group with this key, or null.
static inline UnkListGroup_b256* FindGroup(const UnkListGroups_b256* groups, void* key) {
    u32 total = groups->count;
    if (!total)
        return nullptr;
    UnkListGroup_b256* head = groups->head;
    u32 found = 0;
    for (;; ++found) {
        if (NthGroup(head, found)->key == key)
            break;
        if (found + 1 == total)
            return nullptr;
    }
    UnkListGroup_b256* group = head;
    for (u32 k = 0; k != found; ++k) {
        if (k == total - 1)
            return nullptr;
        group = group->next;
    }
    return group;
}

// Whether the list, given by value, holds `value`, and where.
inline bool FindValue_l3fa37c(UnkPooledList_l3fa37c list, const void* value, u32* index) {
    for (u32 i = 0; i < list.count; ++i) {
        if (NthEntry(list.head, i)->value == value) {
            *index = i;
            return true;
        }
    }
    return false;
}

struct UnkAISource_l3fa37c {
    u8 pad_0x0[0x10];
    void* group_source;  // 0x10
};

struct UnkActor_l3fa37c {
    u8 pad_0x0[0x398];
    UnkAISource_l3fa37c* ai;  // 0x398
};

void fn_71003fa37c(UnkListGroups_b256* self, UnkActor_l3fa37c* actor) {
    UnkListGroup_b256* group = FindGroup(self, fn_71011277a4(actor->ai ? actor->ai->group_source : nullptr));
    u32 start;
    if (!FindValue_l3fa37c(UnkPooledList_l3fa37c(group), actor, &start))
        return;
    u32 count = group->count;
    for (u32 i = start; i < count; ++i) {
        if (!NthEntry(group->head, i)->value)
            continue;
        fn_71003f6c74(fn_71003f92ac(NthEntry(group->head, i)->value));
    }
}
