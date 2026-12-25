// Unit 2618 (tools/tu_map.py, "lua_lib"): a typed value's method closure: calls the member named by the
// upvalue on the value's pointee, by its class or collection kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU2676.h"
#include "game/UnkTU80.h"
#include "game/lua_lib.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

int fn_7100fbebf0(lua_State* L, UnkGameObjectTyped_ovb0115* value, CStrId* name);

// Whether `type` is a descriptor of the class `cls` returns (or of a derived one).
static inline bool IsKindOf(const char* type, const base::reflection::CClass* (*cls)()) {
    return fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(), cls());
}

// The address of a reflected value's object: inline when it fits in 8 bytes, else through
// its data pointer; null for an empty value.
static inline void* ValueAddress(UnkReflValue* value) {
    if (!value->type)
        return nullptr;
    if (value->by_reference == 1 || value->type->m_size > 8)
        return value->data;
    return value;
}

static inline UnkReflTypedPtr TypedAddress(UnkReflValue* value) {
    UnkReflTypedPtr r;
    r.type = const_cast<char*>(reinterpret_cast<const char*>(value->type));
    r.ptr = ValueAddress(value);
    return r;
}

int fn_7100fbf2c0(lua_State* L) {
    const char* method = luaL_checkstring(L, lua_upvalueindex(1));
    luaL_checktype(L, 1, LUA_TUSERDATA);
    UnkReflValue* value = static_cast<UnkReflValue*>(fn_71010a4740(L, 1, "__TypedValueType"));
    if (!value) {
        luaL_typerror(L, 1, "__TypedValueType");
        return 0;
    }
    UnkReflTypedPtr target = fn_710009c460(TypedAddress(value));
    if (!target.type || !target.ptr)
        return 0;
    if (IsKindOf(target.type, fn_7100096100)) {
        UnkReflTypedPtr typed;
        void* object = target.ptr;
        typed.type = fn_710009dcd8(fn_710009dcd8(target.type, object), object);
        typed.ptr = object;
        CStrId name(method, true);
        return fn_7100fbe7b0(L, reinterpret_cast<UnkGameObjectTyped_ovb0115*>(&typed), &name);
    }
    if (IsKindOf(target.type, fn_71000986d0)) {
        UnkReflTypedPtr typed;
        void* object = target.ptr;
        typed.type = fn_710009dcd8(fn_710009dcd8(target.type, object), object);
        typed.ptr = object;
        CStrId name(method, true);
        return fn_7100fbebf0(L, reinterpret_cast<UnkGameObjectTyped_ovb0115*>(&typed), &name);
    }
    return 0;
}
