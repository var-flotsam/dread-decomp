// base::reflection's unit: when marked out of date, rebuilds a map of link sets from another one. Each set is
// added again under its name and gets copies of the links whose target actor is live, ordered by the id the
// actor's name holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "base/CountedRef.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntDictionary;
using base::global::CRntVector;
using base::global::CStrId;

// A set of 0x40-byte links, moved by their move constructor and destroyed through their first virtual.
using UnkLinkSet_l25bda0 = CRntVector<UnkHalf_cu>;

struct UnkSetArray;
struct UnkCallbackSet_7101a20950;
// Inserts a copy of a link at `index` of a set.
void fn_7100246eb8(UnkSetArray* self, const UnkCallbackSet_7101a20950* value, u32 index);

struct UnkLinkName_l25bda0 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkLinkActor_l25bda0 {
    u8 pad_0x0[0x30];
    UnkLinkName_l25bda0* name;  // 0x30
};

// The weak handle a resolved link holds.
struct UnkLinkTarget_l25bda0 : base::RefCounted {
    UnkLinkActor_l25bda0* actor;  // 0x10
};

// A link of a set, seen as a reference to an actor.
struct UnkLink_l25bda0 {
    u8 pad_0x0[8];
    u8 property[0x28];  // 0x8
    u32 state;          // 0x30: 1 until resolved, then 2
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38

    // The link's target, resolving it first if that has not been done.
    UnkLinkTarget_l25bda0* Target() {
        if (state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(property);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&ref));
            }
            state = 2;
        }
        return static_cast<UnkLinkTarget_l25bda0*>(handle.ptr);
    }

    u64 Id() { return Target()->actor->name->id; }
};

// The link at `index` of a set, growing the set to reach it.
static inline UnkLink_l25bda0* LinkAt(UnkLinkSet_l25bda0* set, u32 index) {
    return reinterpret_cast<UnkLink_l25bda0*>(fn_7100247340(reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(set), index));
}

// Grows a set to hold at least `capacity` links, moving them over one by one.
static inline void Reserve(UnkLinkSet_l25bda0* set, u32 capacity) {
    if (set->capacity >= capacity)
        return;
    UnkHalf_cu* links =
        static_cast<UnkHalf_cu*>(set->allocator->Allocate((u64)capacity * sizeof(UnkHalf_cu), 8, set->flags));
    if (UnkHalf_cu* from = set->data) {
        UnkHalf_cu* to = links;
        for (u32 i = 0; i < set->count; ++i) {
            new (to) UnkHalf_cu(static_cast<UnkHalf_cu&&>(*from));
            (from++)->vf_0x0();
            ++to;
        }
        set->allocator->Free(set->data);
    }
    set->data = links;
    set->capacity = capacity;
}

using UnkLinkMap_l25bda0 = CRntDictionary<CStrId, UnkLinkSet_l25bda0>;
static_assert(sizeof(UnkLinkMap_l25bda0) == 0x48, "layout");

// Removes every node; the buckets stay, emptied.
static inline void Clear(UnkLinkMap_l25bda0* map) {
    if (map->count) {
        for (UnkLinkMap_l25bda0::TNode* node = map->first; node;) {
            UnkLinkMap_l25bda0::TNode* next = node->next;
            fn_71002486a8(reinterpret_cast<UnkNodeMap_710025ad0c*>(map), reinterpret_cast<UnkNode_710025ad0c*>(node));
            node = next;
        }
        memset(map->buckets.data, 0, (u64)map->buckets.capacity * 8);
        map->count = 0;
        map->last = nullptr;
        map->first = nullptr;
    }
}

struct UnkLinkSets_l25bda0 {
    u8 pad_0x0[0x30];
    UnkLinkMap_l25bda0 links;   // 0x30
    bool dirty;                 // 0x78
    UnkLinkMap_l25bda0 sorted;  // 0x80
};

void fn_710025bda0(UnkLinkSets_l25bda0* self) {
    if (!self->dirty)
        return;
    Clear(&self->sorted);
    for (UnkLinkMap_l25bda0::TNode* src = self->links.first; src; src = src->next) {
        UnkLinkSet_l25bda0& set = self->sorted.Insert(src->key, UnkLinkSet_l25bda0(0xf))->value;
        u32 count = src->value.count;
        Reserve(&set, count);
        for (u32 i = 0; i < count; ++i) {
            UnkLink_l25bda0* link = LinkAt(&src->value, i);
            UnkLinkTarget_l25bda0* target = link->Target();
            if (!target || !target->actor)
                continue;
            u32 index = 0;
            for (; index < set.count; ++index) {
                if (LinkAt(&set, index)->Id() > link->Id())
                    break;
            }
            fn_7100246eb8(reinterpret_cast<UnkSetArray*>(&set),
                          reinterpret_cast<const UnkCallbackSet_7101a20950*>(link), index);
        }
    }
    self->dirty = false;
}
