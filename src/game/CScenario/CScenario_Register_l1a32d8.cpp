// CScenario unit: for the layer `index` of a scenario, finds the entry stored under `name`, walks its links
// from the last to the first, resolves each pending link to an actor and registers or unregisters it with the
// game manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/reflection.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A string id's pool entry, its hash read as two words.
struct UnkScenarioKey_l1a32d8 {
    u8 pad_0x0[0x30];
    u32 lo;  // 0x30
    u32 hi;  // 0x34
};

struct UnkScenarioActorName_l1a32d8 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkScenarioActor_l1a32d8 {
    u8 pad_0x0[0x30];
    UnkScenarioActorName_l1a32d8* name;  // 0x30
    u8 pad_0x38[0x170];
    void* field_0x1a8;
    u8 pad_0x1b0[5];
    u8 field_0x1b5;
};
static_assert(__builtin_offsetof(UnkScenarioActor_l1a32d8, field_0x1b5) == 0x1b5, "UnkScenarioActor layout");

struct UnkScenarioActorTarget_l1a32d8 {
    u8 pad_0x0[0x10];
    UnkScenarioActor_l1a32d8* actor;  // 0x10
};

struct UnkScenarioLink_l1a32d8 {
    u8 pad_0x0[8];
    u8 member[0x28];  // 0x8
    s32 state;  // 0x30
    u8 pad_0x34[4];
    UnkScenarioActorTarget_l1a32d8* target;  // 0x38
};

struct UnkScenarioEntry_l1a32d8 {
    UnkScenarioKey_l1a32d8* key;
    u8 links[8];  // 0x8
    u32 count;  // 0x10
    u8 pad_0x14[0x2c];
    UnkScenarioEntry_l1a32d8* next;  // 0x40
};

struct UnkScenarioLayer_l1a32d8 {
    u8 pad_0x0[0x20];
    u8 field_0x20[0x90];
    UnkScenarioEntry_l1a32d8** buckets;  // 0xb0
    u32 modulus;  // 0xb8
    u32 divisor;  // 0xbc
    u8 pad_0xc0[8];
};
static_assert(sizeof(UnkScenarioLayer_l1a32d8) == 0xc8, "UnkScenarioLayer layout");

struct UnkCaterzillaLink_ovb0054;
struct UnkCaterzillaLinks_ovb0054;
void fn_7100dea774(UnkGameManager* manager, void* actor);

static UnkScenarioActor_l1a32d8* ResolveActor_l1a32d8(UnkScenarioLink_l1a32d8* link) {
    if (link->state == 1) {
        {
            UnkRefPtr ref = fn_710023b580(link->member);
            fn_7100234f78(reinterpret_cast<base::CountedRef*>(&link->target),
                          reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link->state = 2;
    }
    if (!link->target)
        return nullptr;
    UnkScenarioActor_l1a32d8* actor = link->target->actor;
    if (!actor || actor->field_0x1b5)
        return nullptr;
    return actor;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
u64 fn_71011a32d8(UnkGameManagerSub_0x608* self, u32 index, const base::global::CStrId& name, bool flag) {
    UnkScenarioLayer_l1a32d8* layers = reinterpret_cast<UnkScenarioLayer_l1a32d8*>(self);
    UnkGameManager* manager = g_unk_7101d47310;
    fn_710025bda0(reinterpret_cast<UnkLinkSets_l25bda0*>(layers[index].field_0x20));
    if (layers[index].modulus == 0)
        return 1;
    UnkScenarioKey_l1a32d8* k = reinterpret_cast<UnkScenarioKey_l1a32d8*>(name.data);
    u32 hash = k->lo ^ k->hi;
    u32 slot = hash % layers[index].divisor;
    UnkScenarioEntry_l1a32d8** bucket = &layers[index].buckets[slot];
    if (!bucket)
        return 1;
    UnkScenarioEntry_l1a32d8* entry = *bucket;
    if (!entry)
        return 1;
    while (entry->key != k) {
        entry = entry->next;
        if (!entry)
            return 1;
    }
    for (s32 i = (s32)entry->count - 1; i != -1; --i) {
        UnkScenarioLink_l1a32d8* link = reinterpret_cast<UnkScenarioLink_l1a32d8*>(
            fn_7100247340(reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(entry->links), i));
        UnkScenarioActor_l1a32d8* actor = ResolveActor_l1a32d8(link);
        if (!actor)
            continue;
        if (flag) {
            if (actor->field_0x1a8 != layers && !fn_71004067a4(actor))
                fn_71011a2770(reinterpret_cast<UnkGameManagerSub_0x608*>(layers), actor);
            u64 id = actor->name->id;
            alignas(8) u32 flags = 4;
            if (!fn_7100deba8c(manager, &id, &flags) && !fn_71004067a4(actor))
                fn_7100dea774(manager, actor);
        } else {
            if (actor->field_0x1a8 != layers)
                fn_71011a2770(reinterpret_cast<UnkGameManagerSub_0x608*>(layers), actor);
            u64 id = actor->name->id;
            alignas(8) u32 flags = 4;
            if (!fn_7100deba8c(manager, &id, &flags))
                fn_7100dea774(manager, actor);
        }
    }
    return 1;
}
