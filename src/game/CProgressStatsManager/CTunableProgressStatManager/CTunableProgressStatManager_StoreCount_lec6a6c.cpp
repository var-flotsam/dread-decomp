// CTunableProgressStatManager unit: stores one of the three counters under its name in the game manager's blackboard, if the
// blackboard already has that name and is not locked.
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

// The unit's string ids, reached from the start of their block; the counters' names are the three from
// index 5 (g_unk_71729ce1a0).
struct UnkNameBlock2571 {
    CStrId others[5];
    CStrId counters[3];  // 0x28
};
extern CStrId g_unk_71729ce178[] __attribute__((visibility("hidden")));

static inline const CStrId& CounterName(u32 index) {
    return reinterpret_cast<UnkNameBlock2571*>(g_unk_71729ce178)->counters[index];
}

void fn_7100ec6a6c(UnkCounters2571* self, u32 index) {
    if (!self->enabled)
        return;
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    if (index > 2)
        return;
    UnkTypedValue v;
    UnkStrIdHandleBox_7100ae986c handle(CounterName(index));
    if (fn_71010474f4(blackboard, GameManagerIdTable().field_0x1148, handle.get()->id)) {
        s32 value = self->values[index];
        if (CBlackboard::CSection* s = fn_71010472e0(blackboard, GameManagerIdTable().field_0x1148)) {
            if (!manager->field_0x968.field_0xe8) {
                v.type = base::reflection::ValueType<s32>();
                v.value = &value;
                fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(handle.get()), &v);
            }
        }
    }
}
