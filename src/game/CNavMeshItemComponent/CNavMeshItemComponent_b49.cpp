// CNavMeshItemComponent unit (tools/tu_map.py): fn_71009c0fc8 stores a string id under the owner's
// name (+0x30 of +0x18) within a named definition (built on first use, as
// src/game/CMinimapManager/CMinimapManager_ReadFlag_b43.cpp's SubId) in the blackboard section of the
// current scenario, unless the blackboard is locked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkNavMeshNamedDef_b49.h"
#include "game/UnkTUProperty.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "types.h"
#include "game/UnkTypedValue.h"

using base::global::CStrId;

static inline UnkSubId_7100fc4b34 SubId(UnkNavMeshNamedDef_b49& def, const CStrId& name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, base::global::CStrId::Empty());
    return fn_71003327a4(&def.name, &name);
}

struct UnkNavMeshItemOwner_b49 {
    u8 pad_0x0[0x30];
    CStrId name;
};

struct UnkNavMeshItem_b49 {
    u8 pad_0x0[0x18];
    UnkNavMeshItemOwner_b49* owner;
};

static inline void SetValue(CBlackboard* blackboard, const CStrId& section,
                                                    const UnkSubId_7100fc4b34& key, void* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<CStrId>();
            v.value = value;
            fn_7100332c80(s, (UnkPropertyName*)&key.id, &v);
        }
    }
}

void fn_71009c0fc8(UnkNavMeshItem_b49* self, CStrId* value) {
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    SetValue(blackboard, fn_71011a2fbc(manager->field_0x608), SubId(g_unk_717273e3e0, self->owner->name), value);
}
