// CScenario unit: for the layer `index` of a scenario, finds the entries stored under two keys and walks the
// second one's links from the last to the first, in step with the first one's links (ordered by actor name),
// taking each live actor that still needs it off the scenario's lists and registering it with the game manager.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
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

struct UnkScenarioKey_l1a3a5c {
    u8 pad_0x0[0x30];
    u32 lo;  // 0x30
    u32 hi;  // 0x34
};

struct UnkScenarioActorName_l1a3a5c {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkScenarioActor_l1a3a5c {
    u8 pad_0x0[0x30];
    UnkScenarioActorName_l1a3a5c* name;  // 0x30
    u8 pad_0x38[0x170];
    void* field_0x1a8;
    u8 pad_0x1b0[5];
    u8 field_0x1b5;
};
static_assert(__builtin_offsetof(UnkScenarioActor_l1a3a5c, field_0x1b5) == 0x1b5, "UnkScenarioActor layout");

struct UnkScenarioActorTarget_l1a3a5c {
    u8 pad_0x0[0x10];
    UnkScenarioActor_l1a3a5c* actor;  // 0x10
};

struct UnkScenarioLink_l1a3a5c {
    u8 pad_0x0[8];
    u8 member[0x28];  // 0x8
    s32 state;  // 0x30
    u8 pad_0x34[4];
    UnkScenarioActorTarget_l1a3a5c* target;  // 0x38
};

struct UnkScenarioEntry_l1a3a5c {
    UnkScenarioKey_l1a3a5c* key;
    u8 links[8];  // 0x8
    u32 count;  // 0x10
    u8 pad_0x14[0x2c];
    UnkScenarioEntry_l1a3a5c* next;  // 0x40
};

struct UnkScenarioLayer_l1a3a5c {
    u8 pad_0x0[0x20];
    u8 field_0x20[0x90];
    UnkScenarioEntry_l1a3a5c** buckets;  // 0xb0
    u32 modulus;  // 0xb8
    u32 divisor;  // 0xbc
    u8 pad_0xc0[8];
};
static_assert(sizeof(UnkScenarioLayer_l1a3a5c) == 0xc8, "UnkScenarioLayer layout");

struct UnkCaterzillaLink_ovb0054;
struct UnkCaterzillaLinks_ovb0054;
struct UnkScenarioLayer_l1a3574;
struct UnkScenarioKey_l1a3574;
u64 fn_71011a3574(UnkScenarioLayer_l1a3574* layers, u32 index, UnkScenarioKey_l1a3574* const* key);
void fn_7100e02498(UnkGameManager* manager, void* actor);

// The link's target, resolving a pending link first.
static UnkScenarioActorTarget_l1a3a5c* ResolveTarget_l1a3a5c(UnkScenarioLink_l1a3a5c* link) {
    if (link->state == 1) {
        {
            UnkRefPtr ref = fn_710023b580(link->member);
            fn_7100234f78(reinterpret_cast<base::CountedRef*>(&link->target),
                          reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link->state = 2;
    }
    return link->target;
}

static UnkScenarioEntry_l1a3a5c* FindEntry_l1a3a5c(UnkScenarioLayer_l1a3a5c* layer, UnkScenarioKey_l1a3a5c* k) {
    UnkScenarioEntry_l1a3a5c** bucket = &layer->buckets[(k->lo ^ k->hi) % layer->divisor];
    if (!bucket)
        return nullptr;
    UnkScenarioEntry_l1a3a5c* entry = *bucket;
    if (!entry)
        return nullptr;
    while (entry->key != k) {
        entry = entry->next;
        if (!entry)
            return nullptr;
    }
    return entry;
}

u64 fn_71011a3a5c(UnkScenarioLayer_l1a3a5c* layers, u32 index, UnkScenarioKey_l1a3a5c* const* keyA,
                  UnkScenarioKey_l1a3a5c* const* keyB) {
    fn_710025bda0(layers[index].field_0x20);
    if (layers[index].modulus != 0) {
        UnkScenarioEntry_l1a3a5c* entryA = FindEntry_l1a3a5c(&layers[index], *keyA);
        if (entryA) {
            UnkGameManager* manager = g_unk_7101d47310;
            UnkScenarioEntry_l1a3a5c* entryB = FindEntry_l1a3a5c(&layers[index], *keyB);
            if (!entryB)
                return 1;
            u32 countA = entryA->count;
            u32 countB = entryB->count;
            UnkManager* sub = g_unk_7101d47360;
            if (!sub) {
                sub = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
                fn_7100ee1f34(sub);
                g_unk_7101d47360 = reinterpret_cast<::UnkManager*>(sub);
            }
            u32 state = sub->ready;
            while (countB != 0) {
                --countB;
                UnkScenarioLink_l1a3a5c* linkB = reinterpret_cast<UnkScenarioLink_l1a3a5c*>(
                    fn_7100247340(reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(entryB->links), countB));
                UnkScenarioActorTarget_l1a3a5c* targetB = ResolveTarget_l1a3a5c(linkB);
                if (!targetB)
                    continue;
                UnkScenarioActor_l1a3a5c* actor = targetB->actor;
                if (!actor || actor->field_0x1b5)
                    continue;
                u64 found = reinterpret_cast<u64>(fn_7100360044(actor)) | reinterpret_cast<u64>(fn_71007c04f0(actor));
                bool wanted = state == 2 ? found != 0 : false;
                if (!wanted) {
                    UnkScenarioActor_l1a3a5c* other = nullptr;
                    if (countA != 0) {
                        while (countA != 0) {
                            u32 i = countA - 1;
                            UnkScenarioLink_l1a3a5c* linkA = reinterpret_cast<UnkScenarioLink_l1a3a5c*>(
                                fn_7100247340(reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(entryA->links), i));
                            UnkScenarioActorTarget_l1a3a5c* targetA = ResolveTarget_l1a3a5c(linkA);
                            other = targetA ? targetA->actor : nullptr;
                            if (other && other->name->id <= actor->name->id)
                                break;
                            countA = i;
                        }
                        if (other == actor)
                            continue;
                    } else if (!actor->field_0x1a8) {
                        continue;
                    }
                }
                if (!actor->field_0x1a8)
                    continue;
                fn_71011a2a24(reinterpret_cast<UnkGameManagerSub_0x608*>(layers), actor);
                u64 id = actor->name->id;
                alignas(8) u32 flags = 4;
                if (fn_7100deba8c(manager, &id, &flags))
                    fn_7100e02498(manager, actor);
            }
            return 1;
        }
    }
    fn_71011a3574(reinterpret_cast<UnkScenarioLayer_l1a3574*>(layers), index,
                  reinterpret_cast<UnkScenarioKey_l1a3574* const*>(keyB));
    return 1;
}
