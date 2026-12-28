// Unit 2618 (tools/tu_map.py, "lua_lib"): pushes a typed value (a type descriptor and a pointer) onto the
// Lua stack as a full userdata holding a reflected value (kind 6, stored through its pointer) with the
// "__TypedValueType" metatable. In mode 1, and in mode 0 for a value that isn't a plain type, enum or flag
// set (fn_710009c7b8, fn_710009921c, fn_710009a11c) when it is a pointer or `owned` is set, the value is
// then handed on with fn_710109cfb0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "../../../lib/lua/lauxlib.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CEnumType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/lua_lib.h"
#include "reflected/CGameObject.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

struct UnkTypedValue_b49a6 {
    ReflectedObject* type;
    void* ptr;
};

void fn_710109cfb0(UnkReflValue* value);

static inline bool HandsOn(ReflectedObject* type, u32 owned) {
    const CType* cls = type->refl_GetDynamicClass();
    if (cls == fn_710009c7b8() || cls == fn_710009921c() || cls == fn_710009a11c())
        return false;
    bool pointer = fn_710009d50c(type->refl_GetDynamicClass(), fn_710009bedc());
    return owned || pointer;
}

s32 fn_7100fbd320(lua_State* L, UnkTypedValue_b49a6* value, u32 owned, s32 mode) {
    UnkReflValue* v = static_cast<UnkReflValue*>(lua_newuserdata(L, sizeof(UnkReflValue)));
    v->data = nullptr;
    v->type = nullptr;
    v->alloc_flags = 6;
    v->by_reference = 1;
    luaL_getmetatable(L, "__TypedValueType");
    lua_setmetatable(L, -2);
    ReflectedObject* type = value->type;
    void* ptr = value->ptr;
    fn_71000a1c60(v);
    fn_71000a18d4(v, reinterpret_cast<const CType*>(type), ptr, owned);
    if (mode == 1 || (mode == 0 && HandsOn(value->type, owned)))
        fn_710109cfb0(v);
    return true;
}

// The pointer type's view (CPointerType, fn_710009bedc): whether the pointee is owned (+0xe0) and the
// pointee's type (+0xe8).
struct UnkPointerType_b49a6 {
    u8 pad_0x0[0xe0];
    u8 owned;
    u8 pad_0xe1[7];
    ReflectedObject* pointee;
};

struct UnkLuaPusher_b49a6 {
    u8 pad_0x0[0x10];
    lua_State* L;
    u8 pad_0x18[4];
    s32 mode;    // 0x1c
    u32 pushed;  // 0x20
};

bool fn_71010befa0(lua_State* L, void* object);
bool fn_71010befc0(lua_State* L, void* object);

static inline UnkPointerType_b49a6* AsPointerType(ReflectedObject* type) {
    return fn_710009d50c(type->refl_GetDynamicClass(), fn_710009bedc()) ? reinterpret_cast<UnkPointerType_b49a6*>(type)
                                                             : nullptr;
}

// Pushes a typed pointer: a display object (fn_71010befa0) or game object (fn_71010befc0) as itself,
// anything else as a typed value (fn_7100fbd320); counts what it pushed.
bool fn_7100fbf55c(UnkLuaPusher_b49a6* self, UnkTypedValue_b49a6* value) {
    lua_State* L = self->L;
    s32 mode = self->mode;
    ReflectedObject* pointee = AsPointerType(value->type)->pointee;
    bool ok;
    if (fn_710009d50c(reinterpret_cast<const CType*>(pointee), fn_71011c3868())) {
        ok = fn_71010befa0(L, *static_cast<void**>(value->ptr));
    } else if (fn_710009d50c(reinterpret_cast<const CType*>(pointee), CGameObject::refl_GetClass())) {
        ok = fn_71010befc0(L, *static_cast<void**>(value->ptr));
    } else {
        fn_7100fbd320(L, value, AsPointerType(value->type)->owned, mode);
        ok = true;
    }
    if (!ok)
        return false;
    ++self->pushed;
    return true;
}

// Pushes an enum value as its name (fn_71000999cc on the enum type, CEnumType fn_710009921c); counts it.
using base::global::CStrId;

CStrId CEnumType_GetNameOfValue(const base::reflection::CEnumType* self, s32 value);

struct UnkCountedStrData_b49a6 {
    u8 pad_0x0[0x10];
    const char* str;
    u8 pad_0x18[0x2c];
    union {
        s32 field_0x44;
    };
};

// Reading the string bumps the data's use count (as in src/base/reflection/CType/fn_71000a0660.cpp).
static inline const char* CStr(const CStrId& id) {
    auto* data = reinterpret_cast<UnkCountedStrData_b49a6*>(id.data);
    ++data->field_0x44;
    return data->str ? data->str : "";
}

bool fn_7100fbf690(UnkLuaPusher_b49a6* self, UnkTypedValue_b49a6* value) {
    lua_State* L = self->L;
    ReflectedObject* type = value->type;
    ReflectedObject* as_enum = type && fn_710009d50c(type->refl_GetDynamicClass(), fn_710009921c()) ? type : nullptr;
    auto* enum_type = reinterpret_cast<const base::reflection::CEnumType*>(as_enum);
    {
        CStrId name = CEnumType_GetNameOfValue(enum_type, *static_cast<s32*>(value->ptr));
        lua_pushstring(L, CStr(name));
    }
    ++self->pushed;
    return true;
}
