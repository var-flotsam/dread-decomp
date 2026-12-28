// Unit 2666 (Lua bindings): pushes the value of property `name` (argument 3) in section `section`
// (argument 2) of the blackboard of the entity named by argument 1, when it is a bool, float, int
// or string.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "../../../lib/lua/lauxlib.h"
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU500.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;


struct UnkBlackboardOwner_l0858c0 {
    u8 pad_0x0[0x1260];
    CBlackboard blackboard;  // 0x1260
};

// The entity as this function sees it.
struct UnkEntity_l0858c0 {
    u8 pad_0x0[0x240];
    UnkBlackboardOwner_l0858c0* owner;  // 0x240
};

// The entity with that name.
inline UnkWeakTarget* FindEntity(UnkGameManager* manager, const CStrId& name) {
    u64 key;
    alignas(8) u32 flags;
    u32 flags_value = g_unk_71727bebb8;
    key = name.data->Key();
    flags = flags_value;
    return fn_7100debbc8(manager, &key, &flags);
}

// The owner of the entity's blackboard, when there is an entity.
static inline UnkBlackboardOwner_l0858c0* GetBlackboardOwner(UnkWeakTarget* target) {
    return target ? reinterpret_cast<UnkEntity_l0858c0*>(target)->owner : nullptr;
}

s32 fn_71010858c0(lua_State* L) {
    const char* entity_name = luaL_checklstring(L, 1, nullptr);
    UnkWeakTarget* target = FindEntity(g_unk_7101d47310, CStrId(entity_name, true));
    if (UnkBlackboardOwner_l0858c0* owner = GetBlackboardOwner(target)) {
        CBlackboard* blackboard = &owner->blackboard;
        CStrId section(luaL_checklstring(L, 2, nullptr), true);
        CStrId name(luaL_checklstring(L, 3, nullptr), true);
        if (fn_71010474f4(blackboard, section, name)) {
            switch (fn_71010475d0(blackboard, section, name)) {
            case 'b': {
                bool value = false;
                if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
                    fn_710006d11c(s, &name, &value);
                return fn_71010c0b40(L, "b", value);
            }
            case 'f': {
                f32 value = 0.0f;
                if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
                    fn_7100395b34(s, &name, &value);
                return fn_71010c0b40(L, "f", (f64)value);
            }
            case 'i': {
                s32 value = 0;
                if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
                    fn_7100395a30(s, &name, &value);
                return fn_71010c0b40(L, "i", value);
            }
            case 's': {
                UnkBufferString<0x100, g_inline_string_256_allocator_vtable> value(g_empty_text);
                if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
                    fn_7100395c38(s, &name, value.Str());
                const char* text = value.Str()->data;
                return fn_71010c0b40(L, "s", text ? text : g_empty_text);
            }
            }
        }
    }
    return 0;
}
