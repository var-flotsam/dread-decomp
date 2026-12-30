// CWeightActivatedPlatformSmartObjectComponent unit (tools/tu_map.py, unit 1516): fn_7100a0a2dc returns the
// platform's state machine (+0x180) to its "none" state 6, clears the "Finished" flag in the current scenario's blackboard
// section when it is stored there, and makes the linked usable component unusable.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdTable.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/CUsableComponent.h"
#include "game/CWeightActivatedPlatformSmartObjectComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/UnkWeightActivatedPlatform_7100a0b86c.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

// The index of the "Finished" property's value (one past the last when it has none).
static inline u64 FinishedIndex(const UnkWeightActivatedPlatform_7100a0b86c* self) {
    u64 index = 0;
    u32 count = self->count;
    if (count) {
        u64* keys = self->keys;
        u64 key = (u64)g_unk_71727434e0.name.data;
        for (; index != count; ++index) {
            if (keys[index] == key)
                break;
        }
    }
    return index;
}

// Stores the bool at `value` under `name` in the blackboard section `section` names (unless the
// blackboard is locked).
static inline void SetSectionBool(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, bool* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

void CWeightActivatedPlatformSmartObjectComponent_RequestState6AndClearFinished(UnkWeightPlatform_b49a4* platform) {
    UnkWeightActivatedPlatform_7100a0b86c* self = reinterpret_cast<UnkWeightActivatedPlatform_7100a0b86c*>(platform);
    self->machine.Request(6);

    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    bool stored;
    {
        CStrId section = fn_71011a2fbc(manager->field_0x608);
        u64 index = FinishedIndex(self);
        UnkStrIdTableValue* values = self->values;
        stored = fn_71010474f4(blackboard, section, values[index].id);
    }
    if (stored) {
        CStrId section = fn_71011a2fbc(g_unk_7101d47310->field_0x608);
        u64 index = FinishedIndex(self);
        UnkStrIdTableValue* values = self->values;
        bool finished = false;
        SetSectionBool(blackboard, section, reinterpret_cast<UnkPropertyName*>(&values[index].id), &finished);
    }

    if (WeakHandle* handle = self->usable_component) {
        if (auto* usable = reinterpret_cast<UnkUsableComponent_b49a4*>(handle->target))
            fn_7100a9ffcc(usable, false);
    }
}
