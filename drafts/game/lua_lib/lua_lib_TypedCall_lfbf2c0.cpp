// Unit 2618 (tools/tu_map.py, "lua_lib"): a typed value's method closure: calls the member named by the
// upvalue on the value's pointee, by its class or collection kind. Names and layouts are placeholders.
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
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

struct UnkTypedPair_lfbf2c0 {
    char* type;
    void* obj;
};

int fn_7100fbebf0(lua_State* L, UnkGameObjectTyped_ovb0115* value, CStrId* name);

// Where the value lives: inline when it fits in 8 bytes, else through data.
static inline void* ValuePtr_lfbf2c0(UnkReflValue* v) {
    if (!v->type)
        return nullptr;
    if (v->by_reference == 1 || v->type->m_size > 8)
        return v->data;
    return v;
}

int fn_7100fbf2c0(lua_State* L) {
    const char* str = luaL_checkstring(L, lua_upvalueindex(1));
    luaL_checktype(L, 1, LUA_TUSERDATA);
    UnkReflValue* v = static_cast<UnkReflValue*>(fn_71010a4740(L, 1, "__TypedValueType"));
    if (!v) {
        luaL_typerror(L, 1, "__TypedValueType");
        return 0;
    }
    UnkReflTypedPtr in;
    in.type = const_cast<char*>(reinterpret_cast<const char*>(v->type));
    in.ptr = ValuePtr_lfbf2c0(v);
    UnkReflTypedPtr target = fn_710009c460(in);
    if (!target.type || !target.ptr)
        return 0;
    ReflectedObject* t = reinterpret_cast<ReflectedObject*>(target.type);
    if (fn_710009d50c(reinterpret_cast<const CType*>(t->refl_GetDynamicClass()),
                      reinterpret_cast<const CType*>(fn_7100096100()))) {
        UnkTypedPair_lfbf2c0 value = {fn_710009dcd8(fn_710009dcd8(target.type, target.ptr), target.ptr), target.ptr};
        CStrId name(str, true);
        return fn_7100fbe7b0(L, reinterpret_cast<UnkGameObjectTyped_ovb0115*>(&value), &name);
    }
    if (fn_710009d50c(reinterpret_cast<const CType*>(t->refl_GetDynamicClass()),
                      reinterpret_cast<const CType*>(fn_71000986d0()))) {
        UnkTypedPair_lfbf2c0 value = {fn_710009dcd8(fn_710009dcd8(target.type, target.ptr), target.ptr), target.ptr};
        CStrId name(str, true);
        return fn_7100fbebf0(L, reinterpret_cast<UnkGameObjectTyped_ovb0115*>(&value), &name);
    }
    return 0;
}
