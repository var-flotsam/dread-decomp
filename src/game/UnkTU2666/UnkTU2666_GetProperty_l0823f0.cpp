// Unit 2666 (Lua bindings): reads the property named by the second argument in the section named by the
// first from the game manager's blackboard at +0x968, and returns it to the script as an integer, bool or
// number by its type letter; returns nothing when it is missing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CWaterTriggerChangeComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU500.h"
#include "types.h"

using base::global::CStrId;

s32 fn_71010823f0(lua_State* L) {
    const char* key_name;
    const char* section_name;
    if (fn_71010c0270(L, "ss", &section_name, &key_name)) {
        CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
        UnkStrIdHandle key(CStrId(key_name, true));
        CStrId section(section_name, true);
        if (!fn_71010474f4(blackboard, section, key.id))
            return 0;
        s32 type = fn_71010475d0(blackboard, section, key.id);
        if (type == 'i' || type == 'u') {
            u32 value = 0xffffffff;
            if (CBlackboard::CSection* found = fn_7101047270(blackboard, section))
                fn_7100a68fb0(found, &key.id, &value);
            return fn_71010c0b40(L, "i", value);
        }
        if (type == 'b') {
            bool value = false;
            if (CBlackboard::CSection* found = fn_7101047270(blackboard, section))
                fn_710006d11c(found, &key.id, &value);
            return fn_71010c0b40(L, "b", value);
        }
        if (type == 'f') {
            f32 value = -1.0f;
            if (CBlackboard::CSection* found = fn_7101047270(blackboard, section))
                fn_7100395b34(found, &key.id, &value);
            return fn_71010c0b40(L, "f", value);
        }
    }
    return 0;
}
