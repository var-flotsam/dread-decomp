// CTriggerComponent unit (tools/tu_map.py): fn_7100a61790 stores a flag under the unit's property
// (g_unk_717274d6c8) in the current section (fn_7100de9c30) when bPersistentState (+0x278) is set,
// current board +0xe8 is clear and fn_7100ded930 returns false. Look up the property name
// in the key list at +0x298 (count +0x2a0, values +0x290) as in
// CCharClassActivatableComponent_b48.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CTriggerComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTUProperty.h"
#include "game/UnkUsableValue_b48.h"
#include "types.h"
#include "game/UnkTypedValue.h"

using base::global::CStrId;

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

struct UnkTriggerSaved_ovb0067 {
    u8 pad_0x0[0x278];
    bool field_0x278;
    u8 pad_0x279[0x17];
    UnkUsableValue_b48* values;  // 0x290
    u64* keys;                   // 0x298
    u32 count;                   // 0x2a0
};

// Stores the flag under the unit's property (g_unk_717274d6c8) in the current scenario's blackboard
// section when persistence is on and both write guards pass.
void CTriggerComponent_SaveEnabled(UnkTriggerSaved_ovb0067* self, bool flag) {
    bool value = flag;
    if (!self->field_0x278)
        return;
    if (g_unk_7101d47310->field_0x968.field_0xe8 || fn_7100ded930(g_unk_7101d47310))
        return;
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_7100de9c30(manager);
    u64 index = 0;
    u32 count = self->count;
    if (count) {
        u64* keys = self->keys;
        u64 key = (u64)g_unk_717274d6c8.name.data;
        for (; index != count; ++index) {
            if (keys[index] == key)
                break;
        }
    }
    UnkUsableValue_b48* values = self->values;
    SetSectionBool(blackboard, section_id, &values[index].name, &value);
}
