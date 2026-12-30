// CScenario unit: fn_71011a2fd0 makes the scenario collider named by `id` the active one (weak reference
// at +0x850), swapping it in the collision tracker and, if asked, recording its name in the game blackboard
// under ScenarioActiveCollider.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkScenario.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2510.h"
#include "game/UnkTypedValue.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkStruct_7100861148_Collider;
struct UnkTracker_71008618cc;

struct UnkScenarioCollider_l1a2fd0 : UnkWeakTarget {
    u8 pad_0x8[0x10];
    s64 key;  // 0x18: the key of the collider's name string
    CStrId name;     // 0x20
};

// The collider whose key `desc` names, or null.
static inline UnkScenarioCollider_l1a2fd0* FindCollider(UnkScenario* self, const CStrId& id) {
    for (WeakHandle **it = self->field_0x828.data, **end = self->field_0x828.data + self->field_0x828.count; it != end;
         ++it) {
        UnkScenarioCollider_l1a2fd0* c = static_cast<UnkScenarioCollider_l1a2fd0*>((*it)->target);
        if (id.data->string.key == c->key)
            return c;
    }
    return nullptr;
}

// Stores the string id at `value` under `name` in the blackboard section `section` names (unless the
// blackboard is locked).
static inline void SetSectionStrId(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name,
                                   CStrId* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<CStrId>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

void fn_71011a2fd0(UnkGameManagerSub_0x608* scenario, const CStrId& id, bool record) {
    UnkScenario* self = reinterpret_cast<UnkScenario*>(scenario);
    UnkScenarioCollider_l1a2fd0* collider = FindCollider(self, id);
    if (!collider)
        return;

    if (WeakHandle* active = self->field_0x850) {
        UnkWeakTarget* current = active->target;
        if (collider == current)
            return;
        if (current)
            fn_7100d5abfc(self->field_0x820, reinterpret_cast<UnkStruct_7100861148_Collider*>(current));
    }
    AssignRef(&self->field_0x850, GetWeakHandle(collider));
    fn_7100d59994(reinterpret_cast<UnkTracker_71008618cc*>(self->field_0x820),
                  reinterpret_cast<ReflectedObject*>(collider));
    if (!record)
        return;

    UnkGameManager* gm = g_unk_7101d47310;
    CBlackboard* blackboard = &gm->field_0x968;
    CStrId section = fn_7100dfbda4(gm, self->sScenarioID);
    CGameBBPropID& qid = ItemQualifiedId(g_unk_7172759808);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_7172759808), g_empty_str_id);
    SetSectionStrId(blackboard, section, reinterpret_cast<UnkPropertyName*>(&qid), &collider->name);
}
