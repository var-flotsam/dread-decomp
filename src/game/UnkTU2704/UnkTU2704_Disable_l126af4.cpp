// CSpawnPointComponent's unit (tools/tu_map.py unit 2704): disables the component and its owner entity and, when
// automanaged, stores false for its "Enabled" property in the current scenario's blackboard section.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CActorComponent.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/CSpawnPointComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU341.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

struct UnkPropertyName;

// The slot of the "Enabled" property among the component's keys; the key count when it is not there.
static inline u64 IndexOfKey(CSpawnPointComponent* self) {
    u64 count = self->field_0x290.count;
    for (u64 i = 0; i != count; i++) {
        if (self->field_0x290.keys[i].data == g_unk_7172a06908.name.data)
            return i;
    }
    return count;
}

bool fn_7101126af4(CSpawnPointComponent* self) {
    fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(self), false);
    fn_7100232864(static_cast<UnkEntityState*>(self->field_0x18), false);
    if (self->bAutomanaged) {
        UnkGameManager* manager = g_unk_7101d47310;
        UnkTypedValue typed;
        bool value;
        CBlackboard* blackboard = &manager->field_0x968;
        CBlackboard::CSection* section;
        {
            CStrId scenario = fn_71011a2fbc(manager->field_0x608);
            section = fn_71010472e0(blackboard, scenario);
        }
        if (section) {
            u64 index = IndexOfKey(self);
            UnkPropertyName* name = reinterpret_cast<UnkPropertyName*>(&self->field_0x290.values[index].id);
            value = false;
            if (!blackboard->field_0xe8) {
                typed.type = base::reflection::ValueType<bool>();
                typed.value = &value;
                fn_7100332c80(section, name, &typed);
            }
        }
    }
    return true;
}
