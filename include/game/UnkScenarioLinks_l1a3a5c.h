// The linked actors of a scenario's layers, and the lookups its handover functions (fn_71011a3714 and
// fn_71011a3a5c) share.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#pragma once

#include "base/CountedRef.h"
#include "base/reflection.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkManager {
    u8 unk_0x0[0x110];
    u32 ready;
};

struct UnkScenarioKey_l1a3574 {
    u8 pad_0x0[0x30];
    u32 lo;  // 0x30
    u32 hi;  // 0x34
};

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

struct UnkScenarioEntry_l1a3574 {
    UnkScenarioKey_l1a3574* key;
    u8 links[8];  // 0x8
    u32 count;  // 0x10
    u8 pad_0x14[0x2c];
    UnkScenarioEntry_l1a3574* next;  // 0x40
};

struct UnkScenarioLayer_l1a3574 {
    u8 pad_0x0[0x20];
    u8 field_0x20[0x90];
    UnkScenarioEntry_l1a3574** buckets;  // 0xb0
    u32 modulus;  // 0xb8 (count)
    u32 divisor;  // 0xbc
    u8 pad_0xc0[8];
};
static_assert(sizeof(UnkScenarioLayer_l1a3574) == 0xc8, "UnkScenarioLayer layout");

// The sub-area manager, created on first use.
static inline UnkManager* SubAreaManager_l1a3a5c() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

// The entry of the layer stored under `key`, or null.
static inline UnkScenarioEntry_l1a3574* FindEntry_l1a3a5c(UnkScenarioLayer_l1a3574* layer,
                                                          UnkScenarioKey_l1a3574* key) {
    u32 slot = (key->lo ^ key->hi) % layer->divisor;
    UnkScenarioEntry_l1a3574** bucket = &layer->buckets[slot];
    if (!bucket)
        return nullptr;
    for (UnkScenarioEntry_l1a3574* entry = *bucket; entry; entry = entry->next) {
        if (entry->key == key)
            return entry;
    }
    return nullptr;
}

static inline UnkCaterzillaLinks_ovb0054* LinksOf_l1a3a5c(UnkScenarioEntry_l1a3574* entry) {
    return reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(entry->links);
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
