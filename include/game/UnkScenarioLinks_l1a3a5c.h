// The linked actors of a scenario's layers, and the lookups its handover functions (fn_71011a3714 and
// fn_71011a3a5c) share.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#pragma once

#include "base/CountedRef.h"
#include "base/reflection.h"
#include "game/UnkLinkSets_l25bda0.h"
#include "game/UnkScenario.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkScenarioActorName_l1a3574 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkScenarioActor_l1a3574 {
    u8 pad_0x0[0x30];
    UnkScenarioActorName_l1a3574* name;  // 0x30
    u8 pad_0x38[0x170];
    void* field_0x1a8;
    u8 pad_0x1b0[5];
    u8 field_0x1b5;
};
static_assert(__builtin_offsetof(UnkScenarioActor_l1a3574, field_0x1b5) == 0x1b5, "UnkScenarioActor layout");

struct UnkScenarioActorTarget_l1a3574 {
    u8 pad_0x0[0x10];
    UnkScenarioActor_l1a3574* actor;  // 0x10
};

struct UnkScenarioLink_l1a3574 {
    u8 pad_0x0[8];
    u8 member[0x28];  // 0x8
    s32 state;  // 0x30
    u8 pad_0x34[4];
    UnkScenarioActorTarget_l1a3574* target;  // 0x38
};

using UnkScenarioEntry_l1a3574 = decltype(UnkLinkSets_l25bda0::field_0x80)::TNode;

// The sub-area manager, created on first use.
static inline UnkSubAreaMgr_b190* SubAreaManager_l1a3a5c() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaMgr_b190*>(manager);
}

// The entry of the layer stored under `key`, or null.
static inline UnkScenarioEntry_l1a3574* FindEntry_l1a3a5c(UnkLinkSets_l25bda0* layer, const CStrId& key) {
    u32 slot = key.Hash() % layer->field_0x80.buckets.capacity;
    UnkScenarioEntry_l1a3574** bucket = &layer->field_0x80.buckets.data[slot];
    if (!bucket)
        return nullptr;
    for (UnkScenarioEntry_l1a3574* entry = *bucket; entry; entry = entry->bucket_next) {
        if (entry->key == key)
            return entry;
    }
    return nullptr;
}

static inline UnkCaterzillaLinks_ovb0054* LinksOf_l1a3a5c(UnkScenarioEntry_l1a3574* entry) {
    return reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(&entry->value);
}

// The actor link `index` points at, resolving a pending link first; null when it has none.
static inline UnkScenarioActor_l1a3574* LinkedActor_l1a3a5c(UnkCaterzillaLinks_ovb0054* links, u32 index) {
    UnkScenarioLink_l1a3574* link = reinterpret_cast<UnkScenarioLink_l1a3574*>(fn_7100247340(links, index));
    if (link->state == 1) {
        {
            UnkRefPtr ref = fn_710023b580(link->member);
            fn_7100234f78(reinterpret_cast<base::CountedRef*>(&link->target),
                          reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link->state = 2;
    }
    return link->target ? link->target->actor : nullptr;
}

// Whether the actor has to change hands: always, or because the other entry does not hold it as well.
static inline bool ChangesHands_l1a3a5c(bool always, const UnkScenarioActor_l1a3574* actor,
                                        const UnkScenarioActor_l1a3574* other) {
    return always || actor != other;
}
