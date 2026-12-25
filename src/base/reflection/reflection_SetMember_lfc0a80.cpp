// Unit 2618 (tools/tu_map.py, "lua_lib"): __newindex of the typed values: sets the member named `name` of a
// reflected value from the Lua value on top of the stack. A class sets the field of that name; a collection adds
// the element under the name as a key or, when the name converts to no key, sets the element at the name read as
// an index; a pointer passes the assignment on to its pointee.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "../../../lib/lua/lua.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkLuaReadScratch_b49a6.h"
#include "game/UnkTU2620.h"
#include "game/UnkTU85.h"
#include "types.h"

extern template const base::reflection::CType& base::reflection::PrimitiveType<u64>::Get();

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CCollectionType;
using base::reflection::CPointerType;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;
using base::reflection::ValueType;

struct UnkTypedPair_ovb0016 {
    char* type;
    void* obj;
};

UnkReflValue fn_710009da40(const CType* type, const UnkTypedRef* src, const CType* to);

using SetElementFn = void (*)(void* collection, void* key, void* element);

// A reference to a value with the type of its declaration.
template <class T>
struct UnkRefTo_lfc0a80 : UnkTypedRef {
    explicit UnkRefTo_lfc0a80(const T& value) {
        type = ValueType<T>();
        ptr = const_cast<void*>(static_cast<const void*>(&value));
    }
};

static inline bool IsKindOf(const char* type, const CClass* (*get_class)()) {
    const CType* cls = reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass();
    return fn_710009d50c(cls, get_class());
}

static inline const CCollectionType* AsCollection(const char* type) {
    return type && IsKindOf(type, fn_71000986d0) ? reinterpret_cast<const CCollectionType*>(type) : nullptr;
}

// The class's field with that name hash, null when there is none.
static inline const CVariable* FindField(const CClass* cls, u64 key) {
    const CVariable* it = cls->m_fields.Find(key);
    return it == cls->m_fields.End() ? nullptr : it;
}

// Makes `value` a default-constructed value of `type`.
static inline void Construct(UnkReflValue* value, const CType* type) {
    value->data = nullptr;
    value->type = nullptr;
    value->alloc_flags = 2;
    value->by_reference = 1;
    fn_71000a2014(value, type);
}

// The value's address: through data when flagged or larger than 8 bytes, else in place.
static inline void* ValueData(UnkReflValue* value) {
    if (!value->type)
        return nullptr;
    if (value->by_reference == 1 || value->type->m_size > 8)
        return value->data;
    return value;
}

// The value `src` refers to, converted to the type `to`.
static inline UnkReflValue Converted(const CType* from, const UnkTypedRef& src, const CType* to) {
    return fn_710009da40(from, &src, to);
}

static inline void AddElement(const char* type, void* obj, const UnkTypedRef& key, const UnkTypedRef& element) {
    const CCollectionType* collection = AsCollection(type);
    if (collection->m_add_copy && type == reinterpret_cast<const char*>(collection) && collection->m_key == key.type &&
        collection->m_element == element.type)
        reinterpret_cast<SetElementFn>(collection->m_add_move)(obj, key.ptr, element.ptr);
}

static inline void SetElement(const char* type, void* obj, const UnkTypedRef& key, const UnkTypedRef& element) {
    const CCollectionType* collection = AsCollection(type);
    if (collection->m_set_copy && type == reinterpret_cast<const char*>(collection) &&
        collection->m_element == element.type)
        reinterpret_cast<SetElementFn>(collection->m_set_copy)(obj, key.ptr, element.ptr);
}

// A reference to the object a typed pair names.
struct UnkObjectRef_lfc0a80 : UnkTypedRef {
    explicit UnkObjectRef_lfc0a80(const UnkTypedPair_ovb0016* value) { fn_71000a174c(this, value); }
};

// The object a reflected pointer points to, with its type; empty when the pointer is of another type.
inline UnkReflTypedPtr PointeeOf_lfc0a80(const CPointerType* type, const UnkTypedRef& ref) {
    if (type->m_get && ref.type == type)
        return reinterpret_cast<UnkReflTypedPtr (*)(void*)>(type->m_get)(ref.ptr);
    UnkReflTypedPtr none;
    none.type = nullptr;
    none.ptr = nullptr;
    return none;
}

void fn_7100fc0a80(lua_State* L, UnkTypedPair_ovb0016* value, CStrId* name) {
    char* class_type = value->type;
    if (IsKindOf(class_type, fn_7100096100)) {
        const CVariable* field = FindField(reinterpret_cast<const CClass*>(class_type), name->data->Key());
        if (!field)
            return;
        UnkReflValue read;
        Construct(&read, field->type);
        {
            UnkTypedRef target = {read.type, ValueData(&read)};
            UnkLuaReadScratch_b49a6 scratch = {};
            fn_7100fc22a0(L, -1, &target, 2, &scratch);
        }
        void* obj = value->obj;
        UnkTypedPair_ovb0016 target = {fn_710009dcd8(class_type, obj), obj};
        UnkTypedRef arg;
        fn_71000a1710(reinterpret_cast<UnkReflValueArg*>(&arg), &read);
        SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(const_cast<CVariable*>(field)),
                               reinterpret_cast<const UnkReflFieldObject*>(&target),
                               reinterpret_cast<UnkReflValueArg*>(&arg));
        fn_71000a1c60(&read);
        return;
    }

    char* collection_type = value->type;
    if (IsKindOf(collection_type, fn_71000986d0)) {
        auto* collection = reinterpret_cast<const CCollectionType*>(collection_type);
        void* obj = value->obj;
        char* type = fn_710009dcd8(collection_type, obj);

        // The name as a key.
        UnkReflValue key =
            Converted(ValueType<const char*>(), UnkRefTo_lfc0a80<const char*>(name->Text()), collection->m_key);
        if (key.type) {
            UnkReflValue element;
            Construct(&element, collection->m_element);
            {
                UnkTypedRef target = {element.type, ValueData(&element)};
                UnkLuaReadScratch_b49a6 scratch = {};
                fn_7100fc22a0(L, -1, &target, 2, &scratch);
            }
            UnkTypedRef key_ref;
            fn_71000a1710(reinterpret_cast<UnkReflValueArg*>(&key_ref), &key);
            UnkTypedRef element_ref = {element.type, ValueData(&element)};
            AddElement(type, obj, key_ref, element_ref);
            fn_71000a1c60(&element);
        } else {
            // The name as an index.
            char* end = nullptr;
            u64 index = strtol(name->Text(), &end, 10);
            if (end == name->Text() + name->data->string.length) {
                UnkReflValue position =
                    Converted(ValueType<u64>(), UnkRefTo_lfc0a80<u64>(index), collection->m_key);
                if (position.type) {
                    UnkReflValue element;
                    Construct(&element, collection->m_element);
                    {
                        UnkTypedRef target = {element.type, ValueData(&element)};
                        UnkLuaReadScratch_b49a6 scratch = {};
                        fn_7100fc22a0(L, -1, &target, 2, &scratch);
                    }
                    UnkTypedRef position_ref;
                    fn_71000a1710(reinterpret_cast<UnkReflValueArg*>(&position_ref), &position);
                    UnkTypedRef element_ref;
                    fn_71000a1710(reinterpret_cast<UnkReflValueArg*>(&element_ref), &element);
                    SetElement(type, obj, position_ref, element_ref);
                    fn_71000a1c60(&element);
                }
                fn_71000a1c60(&position);
            }
        }
        fn_71000a1c60(&key);
        return;
    }

    char* pointer_type = value->type;
    bool is_pointer = IsKindOf(pointer_type, fn_710009bedc);
    if (!pointer_type || !is_pointer)
        return;
    UnkReflTypedPtr pointee =
        PointeeOf_lfc0a80(reinterpret_cast<const CPointerType*>(pointer_type), UnkObjectRef_lfc0a80(value));
    if (pointee.type && pointee.ptr) {
        void* obj = pointee.ptr;
        UnkTypedPair_ovb0016 target = {fn_710009dcd8(pointee.type, obj), obj};
        fn_7100fc0a80(L, &target, name);
    }
}
