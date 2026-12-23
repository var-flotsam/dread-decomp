// CScenario unit: for the layer `index` of a scenario, hands over from the entry stored under `from` to the one
// stored under `to`: takes the actors of `to` off the lists, except those `from` also holds. Names and layouts
// are placeholders.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CDrop.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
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

struct UnkCaterzillaLink_ovb0054;
struct UnkCaterzillaLinks_ovb0054;
void fn_7100e02498(UnkGameManager* manager, void* actor);
u64 fn_71011a3574(UnkScenarioLayer_l1a3574* layers, u32 index, UnkScenarioKey_l1a3574* const* key);

static inline UnkManager* SubAreaManager_l1a3a5c() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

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

// The actor the link points at, resolving a pending link first.
static inline UnkScenarioActor_l1a3574* LinkedActor_l1a3a5c(UnkScenarioLink_l1a3574* link) {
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

static inline UnkScenarioLink_l1a3574* LinkAt_l1a3a5c(UnkScenarioEntry_l1a3574* entry, u32 index) {
    return reinterpret_cast<UnkScenarioLink_l1a3574*>(
        fn_7100247340(reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(entry->links), index));
}

u64 fn_71011a3a5c(UnkGameManagerSub_0x608* self, u32 index, const CStrId& from, const CStrId& to) {
    UnkScenarioLayer_l1a3574* layers = reinterpret_cast<UnkScenarioLayer_l1a3574*>(self);
    UnkScenarioKey_l1a3574* const* fromKey = reinterpret_cast<UnkScenarioKey_l1a3574* const*>(&from);
    UnkScenarioKey_l1a3574* const* toKey = reinterpret_cast<UnkScenarioKey_l1a3574* const*>(&to);
    fn_710025bda0(reinterpret_cast<UnkLinkSets_l25bda0*>(layers[index].field_0x20));
    if (layers[index].modulus != 0) {
        UnkScenarioKey_l1a3574* key = *fromKey;
        u32 slot = (key->lo ^ key->hi) % layers[index].divisor;
        UnkScenarioEntry_l1a3574** bucket = &layers[index].buckets[slot];
        if (bucket) {
            UnkScenarioEntry_l1a3574* fromEntry = *bucket;
            if (fromEntry) {
                UnkGameManager* manager = g_unk_7101d47310;
                do {
                    if (fromEntry->key == key) {
                        UnkScenarioEntry_l1a3574* toEntry = FindEntry_l1a3a5c(&layers[index], *toKey);
                        if (!toEntry)
                            return 1;
                        u32 fromCount = fromEntry->count;
                        u32 toCount = toEntry->count;
                        UnkManager* subAreas = SubAreaManager_l1a3a5c();
                        if (toCount == 0)
                            return 1;
                        u32 state = subAreas->ready;
                        do {
                            --toCount;
                            UnkScenarioActor_l1a3574* actor = LinkedActor_l1a3a5c(LinkAt_l1a3a5c(toEntry, toCount));
                            if (!actor || actor->field_0x1b5)
                                continue;
                            void* first = fn_7100360044(actor);
                            void* second = fn_71007c04f0(actor);
                            bool kept = state == 2 && (first || second);
                            UnkScenarioActor_l1a3574* other = nullptr;
                            if (!kept) {
                                while (fromCount != 0) {
                                    other = LinkedActor_l1a3a5c(LinkAt_l1a3a5c(fromEntry, fromCount - 1));
                                    if (other && other->name->id <= actor->name->id)
                                        break;
                                    --fromCount;
                                }
                            }
                            if ((kept || other != actor) && actor->field_0x1a8) {
                                fn_71011a2a24(self, actor);
                                u64 id = actor->name->id;
                                alignas(8) u32 flags = 4;
                                if (fn_7100deba8c(manager, &id, &flags))
                                    fn_7100e02498(manager, actor);
                            }
                        } while (toCount != 0);
                        return 1;
                    }
                    fromEntry = fromEntry->next;
                } while (fromEntry);
            }
        }
    }
    fn_71011a3574(layers, index, toKey);
    return 1;
}
