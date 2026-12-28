// Unit 2617 (tools/tu_map.py, "lua_lib"): a game object's __index. The object's own property, then a
// reflected field (read through fn_7100fbd670), then a reflected method (a closure over its name); any
// other name raises a Lua error and gives nil.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkTU2676.h"
#include "game/UnkTU341.h"
#include "game/lua_lib.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CVariable;

// The game object behind the userdata: its class and its own (non-reflected) properties.
struct UnkLuaGameObject_lfbcf00 {
    virtual CClass* GetClass();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    // Pushes the property the name names, if the object has one.
    virtual bool PushProperty(lua_State* L, CStrId* name);
};

// The userdata's referent: the game object, null once deleted.
struct UnkGameObjectRef_lfbcf00 {
    u8 pad_0x0[0x10];
    UnkLuaGameObject_lfbcf00* object;  // 0x10
};

struct UnkTypedPair_ovb0016 {
    char* type;
    void* obj;
};

__attribute__((visibility("hidden"))) int fn_7100fbc640(lua_State* L);

// The class's field with that name hash, null when there is none.
static inline CVariable* FindField_lfbcf00(CClass* cls, u64 key) {
    CVariable* it = cls->m_fields.Find(key);
    return it != cls->m_fields.End() ? it : nullptr;
}

// Pushes the field the name names, read from the handle as a typed value.
static inline int PushField_lfbcf00(lua_State* L, UnkGameObjectRef_lfbcf00** ud, CStrId* name) {
    UnkTypedPair_ovb0016 value = {reinterpret_cast<char*>(fn_7100231c1c()), ud};
    return fn_7100fbd670(L, &value, name);
}

static inline char* AsClass_lfbcf00(char* type) {
    return type && fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(
                                     reinterpret_cast<UnkLuaGameObject_lfbcf00*>(type)->GetClass()),
                                 reinterpret_cast<const base::reflection::CType*>(fn_7100096100()))
               ? type
               : nullptr;
}

static inline bool HasMethod_lfbcf00(char* type, const CStrId& key) {
    CStrId name = key;
    return fn_71000978e4(AsClass_lfbcf00(type), &name) != nullptr;
}

int fn_7100fbcf00(lua_State* L) {
    if (lua_type(L, 1) != LUA_TUSERDATA)
        return 0;
    UnkGameObjectRef_lfbcf00** ud =
        static_cast<UnkGameObjectRef_lfbcf00**>(fn_71010a4740(L, 1, "__GameObjectType"));
    if (!ud) {
        luaL_typerror(L, 1, "__GameObjectType");
        return 0;
    }
    UnkLuaGameObject_lfbcf00* object;
    if (!*ud || !(object = (*ud)->object)) {
        lua_pushnil(L);
        return 1;
    }
    CStrId key(luaL_checkstring(L, 2), true);
    if (object->PushProperty(L, &key))
        return 1;

    u64 hash = key.data->Key();
    if (FindField_lfbcf00(object->GetClass(), hash))
        return PushField_lfbcf00(L, ud, &key);
    if (HasMethod_lfbcf00(fn_710009dcd8(reinterpret_cast<char*>(object->GetClass()), object), key)) {
        lua_pushstring(L, key.Text());
        lua_pushcclosure(L, fn_7100fbc640, 1);
    } else {
        luaL_error(L, "GameObject '%s'. Property '%s' not found", object->GetClass()->sName.Text(), key.Text());
        lua_pushnil(L);
    }
    return 1;
}
