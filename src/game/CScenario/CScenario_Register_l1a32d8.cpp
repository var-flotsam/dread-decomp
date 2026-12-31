// CScenario unit: for the layer `index` of a scenario, finds the entry stored under `name`, walks its links
// from the last to the first, resolves each pending link to an actor and registers it with the scenario and the
// game manager; with `flag` set, not one with a cutscene component (fn_71004067a4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/reflection.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkScenarioLinks_l1a3a5c.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCaterzillaLink_ovb0054;
struct UnkCaterzillaLinks_ovb0054;
void fn_7100dea774(UnkGameManager* manager, void* actor);

static UnkScenarioActor_l1a3574* ResolveActor_l1a32d8(UnkScenarioLink_l1a3574* link) {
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
    UnkScenarioActor_l1a3574* actor = link->target->actor;
    if (!actor || actor->field_0x1b5)
        return nullptr;
    return actor;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
u64 fn_71011a32d8(UnkGameManagerSub_0x608* self, u32 index, const base::global::CStrId& name, bool flag) {
    UnkScenario* scenario = reinterpret_cast<UnkScenario*>(self);
    UnkGameManager* manager = g_unk_7101d47310;
    fn_710025bda0(&LinkSets_l25bda0(scenario, index));
    if (LinkSets_l25bda0(scenario, index).field_0x80.buckets.count == 0)
        return 1;
    // The string id's pool entry, its hash read as two words.
    base::global::StringPoolEntry* k = name.data;
    u32 hash = k->Hash();
    u32 slot = hash % LinkSets_l25bda0(scenario, index).field_0x80.buckets.capacity;
    UnkScenarioEntry_l1a3574** bucket = &LinkSets_l25bda0(scenario, index).field_0x80.buckets.data[slot];
    if (!bucket)
        return 1;
    UnkScenarioEntry_l1a3574* entry = *bucket;
    if (!entry)
        return 1;
    while (entry->key.data != k) {
        entry = entry->bucket_next;
        if (!entry)
            return 1;
    }
    for (s32 i = (s32)entry->value.count - 1; i != -1; --i) {
        UnkScenarioLink_l1a3574* link = reinterpret_cast<UnkScenarioLink_l1a3574*>(
            fn_7100247340(LinksOf_l1a3a5c(entry), i));
        UnkScenarioActor_l1a3574* actor = ResolveActor_l1a32d8(link);
        if (!actor)
            continue;
        if (flag) {
            if (actor->field_0x1a8 != self && !fn_71004067a4(actor))
                fn_71011a2770(self, actor);
            u64 id = actor->name->id;
            alignas(8) u32 flags = 4;
            if (!fn_7100deba8c(manager, &id, &flags) && !fn_71004067a4(actor))
                fn_7100dea774(manager, actor);
        } else {
            if (actor->field_0x1a8 != self)
                fn_71011a2770(self, actor);
            u64 id = actor->name->id;
            alignas(8) u32 flags = 4;
            if (!fn_7100deba8c(manager, &id, &flags))
                fn_7100dea774(manager, actor);
        }
    }
    return 1;
}
