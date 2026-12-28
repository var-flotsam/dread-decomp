// Unit 2666 Lua binding: sets a property of a section of the blackboard of the entity named by argument 1,
// from a value of the type the letter in argument 4 names (b, f, i or s).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2676.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

struct UnkEnumType;
UnkEnumType* fn_710009ffd4();  // base::global::TRntString256's type

struct UnkBlackboardOwner_l085540 {
    u8 pad_0x0[0x1260];
    CBlackboard blackboard;  // 0x1260
};

// The entity as this function sees it.
struct UnkEntity_l085540 {
    u8 pad_0x0[0x240];
    UnkBlackboardOwner_l085540* owner;  // 0x240
};

struct UnkIdHash_l085540 {
    u8 pad_0x0[0x30];
    u64 hash;
};

// The entity with that name.
static inline UnkWeakTarget* FindEntity_l085540(UnkGameManager* manager, const CStrId& name) {
    u32 flags_value = g_unk_71727bebb8;
    u64 key = reinterpret_cast<UnkIdHash_l085540*>(name.data)->hash;
    alignas(8) u32 flags = flags_value;
    return fn_7100debbc8(manager, &key, &flags);
}

// Stores `value` under `name` in the section `section` names, unless the blackboard is locked.
template <typename T>
static inline void SetSectionValue_l085540(CBlackboard* blackboard, const CStrId& section, CStrId& name, T value) {
    if (CBlackboard::CSection* found = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v = {base::reflection::ValueType<T>(), &value};
            fn_7100332c80(found, reinterpret_cast<UnkPropertyName*>(&name), &v);
        }
    }
}

// The same for a string, copied into a string with inline storage only when it is stored.
static inline void SetSectionString_l085540(CBlackboard* blackboard, const CStrId& section, CStrId& name,
                                            const char* text) {
    if (CBlackboard::CSection* found = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            UnkBufferString<0x100, g_inline_string_256_allocator_vtable> value(text);
            v.type = reinterpret_cast<const base::reflection::CType*>(fn_710009ffd4());
            v.value = &value;
            fn_7100332c80(found, reinterpret_cast<UnkPropertyName*>(&name), &v);
        }
    }
}

int fn_7101085540(lua_State* L) {
    const char* entity_name = luaL_checkstring(L, 1);
    UnkWeakTarget* target = FindEntity_l085540(g_unk_7101d47310, CStrId(entity_name, true));
    if (!target)
        return 0;
    UnkBlackboardOwner_l085540* owner = reinterpret_cast<UnkEntity_l085540*>(target)->owner;
    if (!owner)
        return 0;

    CStrId section(luaL_checkstring(L, 2), true);
    CStrId name(luaL_checkstring(L, 3), true);
    const char* type = luaL_checkstring(L, 4);
    if (__builtin_strlen(type) != 1)
        return 0;

    CBlackboard* blackboard = &owner->blackboard;
    if (fn_71010474f4(blackboard, section, name)) {
        s32 current = fn_71010475d0(blackboard, section, name);
        if (current != 'n' && type[0] != static_cast<char>(current))
            return 0;
    }

    switch (type[0]) {
    case 'b':
        SetSectionValue_l085540(blackboard, section, name, fn_71010a4900(L, 5) != 0);
        break;
    case 'f':
        SetSectionValue_l085540(blackboard, section, name, static_cast<f32>(luaL_checknumber(L, 5)));
        break;
    case 'i':
        SetSectionValue_l085540(blackboard, section, name, static_cast<s32>(luaL_checknumber(L, 5)));
        break;
    case 's':
        SetSectionString_l085540(blackboard, section, name, luaL_checkstring(L, 5));
        break;
    }
    return 0;
}
