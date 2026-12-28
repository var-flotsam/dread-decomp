// CSpawnPointComponent unit: when the component is automanaged, reads its "Enabled" flag from the current
// scenario's blackboard section and enables or disables the component by it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/CSpawnPointComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2704.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;

// The name the component's "Enabled" property has in the blackboard.
static inline const CStrId* EnabledName(CSpawnPointComponent* self) {
    u64 index = 0;
    u32 count = self->field_0x290.count;
    if (count) {
        CStrId* keys = self->field_0x290.keys;
        auto key = g_unk_7172a06908.name.data;
        for (; index != count; ++index) {
            if (keys[index].data == key)
                break;
        }
    }
    UnkStrIdTableValue* values = self->field_0x290.values;
    return &values[index].id;
}

// Reads the bool `name` from the blackboard section `section_id`; false when the section or the value is
// missing.
static inline bool ReadSectionBool(CBlackboard* blackboard, const CStrId& section_id, const CStrId* name,
                                   bool* value) {
    CBlackboard::CSection* section = fn_7101047270(blackboard, section_id);
    return section && fn_710006d11c(section, name, value);
}

void fn_710112688c(CSpawnPointComponent* self, CBlackboard* blackboard) {
    if (!self->bAutomanaged)
        return;
    bool enabled = false;
    if (ReadSectionBool(blackboard, fn_71011a2fbc(g_unk_7101d47310->field_0x608), EnabledName(self), &enabled)) {
        if (enabled)
            fn_71011269c0(self);
        else
            fn_7101126af4(self);
    }
}
