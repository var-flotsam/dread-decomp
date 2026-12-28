// Unit 2618: the Lua value at a stack index as a reflected value: a bool, a float, a string, a table as an array
// or map of such values (read through this function again), or the object of a userdata the game made; empty for
// anything else.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/global/CRntString.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkReflValueArg.h"
#include "game/UnkTU2676.h"
#include "game/UnkTU341.h"
#include "game/UnkTU57.h"
#include "game/lua_lib.h"
#include "types.h"

using base::global::CRntString;
using base::reflection::CClass;
using base::reflection::CCollectionType;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

const base::reflection::CType& fn_710000d228();   // refl_GetType<bool>
const base::reflection::CType& fn_710000abbc();   // refl_GetType<float>
const base::reflection::CType& fn_7100007f84();   // refl_GetType<base::global::CRntString>
const base::reflection::CType& fn_71000246e4();   // refl_GetType<base::math::CVector3D>
const CType* fn_7100fc1020(); // the display object handle's type
extern char g_unk_7101d5e6c8[];  // base::global::CRntVector<base::reflection::CTypedValue>

bool fn_71010bee20(lua_State* L, bool* out, u32 index);
UnkReflValue& fn_710009efb8(UnkReflValue* value, const UnkReflValue* other);  // Copy-assigns a reflected value.

namespace {

// A string that starts empty and is destroyed with its scope.
struct LuaString {
    u64 storage[sizeof(CRntString) / sizeof(u64)];

    LuaString() { fn_710007e6c4(this); }
    ~LuaString() { CRntString_Destroy(Get()); }
    void Assign(const CRntString& other) { CRntString_Assign(Get(), &other); }
    CRntString* Get() { return reinterpret_cast<CRntString*>(this); }
};

}  // namespace

// Reads the string at `index` into `out`, which stays as it is when there is none.
static inline void ReadString(lua_State* L, s32 index, LuaString* out) {
    if (lua_isstring(L, index))
        out->Assign(CRntString(luaL_checkstring(L, index)));
}

// Assigns a copy of `object` to `value`, in place when the type it holds takes it.
static inline void SetValue(UnkReflValue* value, const CType* type, const void* object) {
    const CType* current = value->type;
    if (current && value->by_reference == 0 &&
        (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
        fn_71000a1cc8(value, type, object);
    } else {
        fn_71000a1c60(value);
        fn_71000a18d4(value, type, object, false);
    }
}

// Where a reflected value's data is: inline when small, else behind its pointer.
static inline void* ValueAddress(UnkReflValue* value) {
    if (value->by_reference == 1 || value->type->m_size > 8)
        return value->data;
    return value;
}

static inline bool IsKindOf(const char* type, const CClass* (*get_class)()) {
    const CType* cls = reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass();
    return fn_710009d50c(cls, get_class());
}

// `type` if it describes a collection, else null.
static inline const CCollectionType* AsCollection(const char* type) {
    return type && IsKindOf(type, fn_71000986d0) ? reinterpret_cast<const CCollectionType*>(type) : nullptr;
}

using AddElementFn = void (*)(void* collection, void* key, void* element);

// Adds a copy of an element when the key and the element are of the collection's types.
static inline void AddElement(const char* type, void* object, const UnkReflValueArg& key,
                              const UnkReflValueArg& element) {
    const CCollectionType* collection = AsCollection(type);
    if (collection->m_add_copy && type == reinterpret_cast<const char*>(collection) && collection->m_key == key.type &&
        collection->m_element == element.type)
        reinterpret_cast<AddElementFn>(collection->m_add_copy)(object, key.ptr, element.ptr);
}

UnkReflValue fn_7100fbdfd0(lua_State* L, s32 index) {
    UnkReflValue result;
    result.data = nullptr;
    result.type = nullptr;
    result.alloc_flags = 2;
    result.by_reference = 1;

    switch (lua_type(L, index)) {
    case LUA_TBOOLEAN: {
        bool value;
        fn_71010bee20(L, &value, index);
        SetValue(&result, &fn_710000d228(), &value);
        break;
    }
    case LUA_TNUMBER: {
        f32 value;
        if (lua_isnumber(L, index))
            value = luaL_checknumber(L, index);
        SetValue(&result, &fn_710000abbc(), &value);
        break;
    }
    case LUA_TSTRING: {
        LuaString value;
        ReadString(L, index, &value);
        SetValue(&result, &fn_7100007f84(), &value);
        break;
    }
    case LUA_TTABLE: {
        // Only a table that starts at the key 1, or at a string, is read.
        lua_pushnil(L);
        if (!lua_next(L, index))
            break;
        if (lua_type(L, -2) == LUA_TSTRING) {
            lua_pop(L, 2);
        } else {
            int first = luaL_checkint(L, -2);
            lua_pop(L, 2);
            if (first != 1)
                break;
        }
        fn_71000a2014(&result, reinterpret_cast<const CType*>(g_unk_7101d5e6c8));
        const char* type = reinterpret_cast<const char*>(result.type);
        void* list = type ? ValueAddress(&result) : nullptr;
        lua_pushnil(L);
        while (lua_next(L, index)) {
            UnkReflValue key = fn_7100fbdfd0(L, -2);
            UnkReflValueArg key_arg;
            fn_71000a1710(&key_arg, &key);
            UnkReflValue element = fn_7100fbdfd0(L, -1);
            UnkReflValueArg element_arg;
            fn_71000a1710(&element_arg, &element);
            AddElement(type, list, key_arg, element_arg);
            fn_71000a1c60(&element);
            fn_71000a1c60(&key);
            lua_pop(L, 1);
        }
        break;
    }
    case LUA_TUSERDATA:
        if (void* value = fn_71010a4740(L, index, "__TypedValueType"))
            fn_710009efb8(&result, static_cast<const UnkReflValue*>(value));
        else if (void* vector = fn_71010a4740(L, index, "base::math::CVector3D"))
            SetValue(&result, &fn_71000246e4(), vector);
        else if (void* object = fn_71010a4740(L, index, "__GameObjectType"))
            SetValue(&result, reinterpret_cast<const CType*>(fn_7100231c1c()), object);
        else if (void* display_object = fn_71010a4740(L, index, "__DisplayObjectType"))
            SetValue(&result, fn_7100fc1020(), display_object);
        break;
    }
    return result;
}
