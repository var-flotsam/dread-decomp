// Unit 2666 (lua_bind): with a positive value from the script and a player present, sets the
// inventory section's maximum life to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

static inline UnkStrIdHandle MakeKey(const char* name) {
    return UnkStrIdHandle(CStrId(name, true));
}

static inline void SetValue(CBlackboard* blackboard, const CStrId& section, const UnkStrIdHandle& key,
                            f32* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<f32>();
            v.value = value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&key.id)), &v);
        }
    }
}

s32 fn_710107bc60(lua_State* L) {
    f32 value = 0.0f;
    if (fn_71010c0270(L, "f", &value) && value > 0.0f) {
        if (fn_7100dec788(g_unk_7101d47310)) {
            {
                UnkGameManager* manager = g_unk_7101d47310;
                CBlackboard* blackboard = &manager->field_0x968;
                UnkStrIdHandle key = MakeKey("ITEM_MAX_LIFE");
                SetValue(blackboard, CStrId("PLAYER_INVENTORY", true), key, &value);
            }
            fn_7100dffd48(g_unk_7101d47310);
        }
    }
    return 0;
}
