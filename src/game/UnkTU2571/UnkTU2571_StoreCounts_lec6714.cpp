// Unit 2571: stores three counters under their names in the game manager's blackboard (section 0x229
// of the reflection id table), unless the blackboard is locked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkStrIdHandleBox_7100ae986c.h"
#include "game/UnkTU2571.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

// The counters' names in the blackboard.

struct UnkCountsOwner_ec6714 {
    s32* counts;  // three
};

// Stores counter `index` under `name`.
static inline void StoreCount(UnkGameManager* manager, CBlackboard* blackboard, const CStrId& name,
                              const UnkCountsOwner_ec6714* self, u32 index) {
    s32 value;
    UnkTypedValue v;
    UnkStrIdHandleBox_7100ae986c handle(name);
    value = self->counts[index];
    const CStrId& section = GameManagerIdTable().field_0x1148;
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!manager->field_0x968.field_0xe8) {
            v.type = base::reflection::ValueType<s32>();
            v.value = &value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(handle.get()), &v);
        }
    }
}

void fn_7100ec6714(UnkCountsOwner_ec6714* self) {
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    for (u32 i = 0; i < 3; ++i)
        StoreCount(manager, blackboard, g_unk_71729ce1a0[i], self, i);
}
