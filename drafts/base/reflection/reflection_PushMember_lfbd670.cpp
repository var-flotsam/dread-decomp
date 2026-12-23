// Unit 2618 (tools/tu_map.py, "lua_lib"): __index of the typed values: pushes the member named `name` of a
// reflected value. A class pushes the field of that name (or a closure calling its method of that name);
// a collection pushes one of its methods, or the element under the name as a key or, failing that, at the
// name read as an index; a pointer passes the lookup on to its pointee. Names and layouts are placeholders.
#include <stdlib.h>

#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkReflValueArg.h"
#include "game/UnkTU85.h"
#include "game/UnkTunableReflValue.h"
#include "game/lua_lib.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CCollectionType;
using base::reflection::CPointerType;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkFormatArgs;
struct UnkTextBuffer200;

struct UnkTypedPair_ovb0016 {
    char* type;
    void* obj;
};

UnkReflValue fn_710009da40(const CType* type, const UnkTypedRef* src, const CType* to);
void* fn_71000978e4(char* cls, const CStrId* name);
bool fn_71000e74bc(base::reflection::CVariable* field);
UnkReflTypedPtr GetReflectedFieldTypedPtr(base::reflection::CVariable* field, const UnkReflTypedPtr* obj);
int fn_7100fbf2c0(lua_State* L) __attribute__((visibility("hidden")));

// The names of the methods every collection has.
extern CStrId g_unk_71729efef0[7] __attribute__((visibility("hidden")));

// A value that is released when it goes out of scope.
struct UnkOwnedValue_lfbd670 {
    UnkReflValue value;

    ~UnkOwnedValue_lfbd670() { fn_71000a1c60(&value); }
};

// A reference to a reflected value's object.
struct UnkValueRef_lfbd670 : UnkReflValueArg {
    explicit UnkValueRef_lfbd670(const UnkReflValue& value) { fn_71000a1710(this, &value); }
};

static inline UnkReflTypedPtr TypedPtr(const CType* type, void* ptr) {
    UnkReflTypedPtr r;
    r.type = const_cast<char*>(reinterpret_cast<const char*>(type));
    r.ptr = ptr;
    return r;
}

// A reference to a text.
static inline UnkTypedRef TextRef(const char* const& text) {
    return {base::reflection::ValueType<const char*>(), const_cast<const char**>(&text)};
}

// A reference converted to the type `to`.
static inline UnkReflValue Convert(const CType* type, const UnkTypedRef& ref, const CType* to) {
    return fn_710009da40(type, &ref, to);
}


using UnkFindFn = void* (*)(void* obj, void* key);
using UnkAtFn = void* (*)(void* obj, long index);
using UnkGetFn = UnkReflTypedPtr (*)(void* ptr);

// The unit's stack visitor (vtable 0x7101cab628, address point 0x7101cab638), as fn_7100fbde20 uses it.
struct UnkLuaVisitor_lfbd670 {
    void** vtable;
    u32 kind;
    void* state;
    s32 arg0;
    s32 arg1;
    s32 result;
};

// Whether the type descriptor `type` is of the descriptor class `Class` gives.
template <const CClass* (*Class)()>
static inline bool IsKindOf(const char* type) {
    const CType* t = reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass();
    return fn_710009d50c(t, Class());
}

template <const CClass* (*Class)()>
static inline char* As(char* type) {
    if (!type)
        return nullptr;
    return IsKindOf<Class>(type) ? type : nullptr;
}

// fn_7100fbde20: pushes the value onto the Lua stack, returning how many values were pushed.
static inline s32 PushValue(lua_State* L, UnkTypedPair_ovb0016* value, s32 arg0, s32 arg1) {
    UnkLuaVisitor_lfbd670 v;
    v.kind = 1;
    v.vtable = g_unk_7101cab638;
    v.state = L;
    v.arg0 = arg0;
    v.arg1 = arg1;
    v.result = 0;
    fn_71000a1784(reinterpret_cast<UnkFormatArgs*>(value), reinterpret_cast<UnkTextBuffer200*>(&v));
    return v.result;
}

// Pushes a closure calling the method `name`.
static inline int PushMethod(lua_State* L, const CStrId* name) {
    lua_pushstring(L, name->Text());
    lua_pushcclosure(L, fn_7100fbf2c0, 1);
    return 1;
}

// The field of a class with the given name hash, or the end of the fields.
static inline base::reflection::CVariable* FindField(const CClass* cls, u64 key) {
    for (u64 i = 0; i < cls->m_fields.count; ++i)
        if (cls->m_fields.keys[i] == key)
            return cls->m_fields.values + i;
    return cls->m_fields.values + cls->m_fields.count;
}

// The same, or null when the class has none of that name.
static inline base::reflection::CVariable* FieldOrNull(const CClass* cls, u64 key) {
    base::reflection::CVariable* field = FindField(cls, key);
    return field != cls->m_fields.values + cls->m_fields.count ? field : nullptr;
}

// The method of a class with the given name.
static inline void* FindMethod(char* type, const CStrId& name) {
    CStrId copy(name);
    return fn_71000978e4(As<fn_7100096100>(type), &copy);
}

// Where the value lives: inline when it fits in 8 bytes, else through data.
static inline void* ValuePtr(UnkReflValue* v) {
    if (!v->type)
        return nullptr;
    if (v->by_reference == 1 || reinterpret_cast<const CType*>(v->type)->m_size > 8)
        return v->data;
    return v;
}

static inline bool IsCollectionMethod(const CStrId* name) {
    for (const CStrId& method : g_unk_71729efef0)
        if (method == *name)
            return true;
    return false;
}

// Whether the collection `c` is of the type `actual` itself and takes the key `key`.
static inline bool Accepts(const CCollectionType* c, const char* actual, const UnkReflValueArg& key) {
    if (reinterpret_cast<const CCollectionType*>(actual) != c)
        return false;
    return c->m_key == key.type || fn_710009d52c(key.type, c->m_key);
}

// The element of the collection at `key` (its m_find) with its type, or an empty reference.
static inline UnkReflTypedPtr FindElement(char* actual, void* obj, const UnkReflValueArg& key) {
    const CCollectionType* c = reinterpret_cast<const CCollectionType*>(As<fn_71000986d0>(actual));
    if (!c->m_find)
        return TypedPtr(nullptr, nullptr);
    if (!Accepts(c, actual, key))
        return TypedPtr(nullptr, nullptr);
    void* element = reinterpret_cast<UnkFindFn>(c->m_find)(obj, key.ptr);
    if (!element)
        return TypedPtr(nullptr, nullptr);
    return TypedPtr(c->m_element, element);
}

// The element of the collection at position `index` (its m_at) with its type, or an empty reference.
static inline UnkReflTypedPtr ElementAt(char* actual, void* obj, u64 index) {
    const CCollectionType* c = reinterpret_cast<const CCollectionType*>(As<fn_71000986d0>(actual));
    if (!c->m_at)
        return TypedPtr(nullptr, nullptr);
    if (reinterpret_cast<const CCollectionType*>(actual) != c)
        return TypedPtr(nullptr, nullptr);
    void* element = reinterpret_cast<UnkAtFn>(c->m_at)(obj, index);
    if (!element)
        return TypedPtr(nullptr, nullptr);
    return TypedPtr(c->m_element, element);
}

// A typed reference to the value a typed value holds.
struct UnkHeldRef_lfbd670 : UnkTypedRef {
    explicit UnkHeldRef_lfbd670(const UnkTypedPair_ovb0016* value) { fn_71000a174c(this, value); }
};

// What a pointer of the type `type` refers to, or an empty reference.
static inline UnkReflTypedPtr Pointee(const CPointerType* type, const UnkTypedRef& pointer) {
    if (!type->m_get || pointer.type != type)
        return TypedPtr(nullptr, nullptr);
    return reinterpret_cast<UnkGetFn>(type->m_get)(pointer.ptr);
}

int fn_7100fbd670(lua_State* L, UnkTypedPair_ovb0016* value, CStrId* name) {
    char* type = value->type;
    if (IsKindOf<fn_7100096100>(type)) {
        const CClass* cls = reinterpret_cast<const CClass*>(type);
        void* obj = value->obj;
        UnkReflTypedPtr target;
        target.type = fn_710009dcd8(type, obj);
        target.ptr = obj;
        if (base::reflection::CVariable* field = FieldOrNull(cls, name->data->Key())) {
            if (fn_71000e74bc(field)) {
                UnkReflTypedPtr member = GetReflectedFieldTypedPtr(field, &target);
                if (member.type && member.ptr) {
                    void* object = member.ptr;
                    UnkTypedPair_ovb0016 pair = {fn_710009dcd8(member.type, object), object};
                    return PushValue(L, &pair, 1, 0);
                }
            } else {
                UnkTunableReflValue read = fn_71000e76dc(reinterpret_cast<UnkTunableFieldHandle*>(field), &target);
                UnkReflValue* v = &read;
                if (v->type) {
                    UnkTypedPair_ovb0016 pair = {const_cast<char*>(reinterpret_cast<const char*>(v->type)),
                                                 ValuePtr(v)};
                    return PushValue(L, &pair, v->by_reference, 0);
                }
            }
        } else {
            // Not a field: a method of that name (looked up with a copy of the name), or an error.
            if (FindMethod(target.type, *name))
                return PushMethod(L, name);
            luaL_error(L, "TypedObject '%s'. Property '%s' not found", cls->sName.Text(), name->Text());
            lua_pushnil(L);
            return 1;
        }
        return 0;
    }

    char* collection_type = value->type;
    if (IsKindOf<fn_71000986d0>(collection_type)) {
        if (IsCollectionMethod(name))
            return PushMethod(L, name);

        const CCollectionType* collection = reinterpret_cast<const CCollectionType*>(collection_type);
        void* obj = value->obj;
        char* actual = fn_710009dcd8(collection_type, obj);

        // The name as a key.
        UnkOwnedValue_lfbd670 key = {
            Convert(base::reflection::ValueType<const char*>(), TextRef(name->Text()), collection->m_key)};
        UnkReflTypedPtr element = TypedPtr(nullptr, nullptr);
        if (key.value.type)
            element = FindElement(actual, obj, UnkValueRef_lfbd670(key.value));
        if (!element.type) {
            // The name as an index.
            char* index_end = nullptr;
            u64 index = strtol(name->Text(), &index_end, 10);
            if (index_end == name->Text() + name->data->String().length) {
                UnkOwnedValue_lfbd670 position = {
                    Convert(fn_7100010e58(), UnkTypedRef{fn_7100010e58(), &index}, collection->m_key)};
                if (position.value.type)
                    element = FindElement(actual, obj, UnkValueRef_lfbd670(position.value));
                else
                    element = ElementAt(actual, obj, index);
            }
        }
        if (element.ptr && element.type) {
            void* object = element.ptr;
            UnkTypedPair_ovb0016 pair = {fn_710009dcd8(element.type, object), object};
            return PushValue(L, &pair, 1, 0);
        }
    } else {
    char* pointer_type = value->type;
    bool is_pointer = IsKindOf<fn_710009bedc>(pointer_type);
    if (pointer_type && is_pointer) {
        UnkReflTypedPtr pointee = Pointee(reinterpret_cast<const CPointerType*>(pointer_type), UnkHeldRef_lfbd670(value));
        if (pointee.type && pointee.ptr) {
            void* object = pointee.ptr;
            UnkTypedPair_ovb0016 target = {fn_710009dcd8(pointee.type, object), object};
            return fn_7100fbd670(L, &target, name);
        }
    }
    }
    return 0;
}
