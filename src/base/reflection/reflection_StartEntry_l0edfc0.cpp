// Unit 92 (the listing of a reflected object's values): starts the list entry of a value: a copy of it, the object
// it names and that object's first and past-the-last child (a class's fields or a collection's elements).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAssignedRecord_a1ba4.h"
#include "base/UnkCloneHelpers.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReadTypedValue.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkListEntry_b0236.h"
#include "game/UnkTU80.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CCollectionType;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkEnumType;
UnkEnumType* fn_71000b4b24();  // the type of an iterator over a class's fields
UnkReflValue& fn_71000a1d34(UnkReflValue& self, const UnkTypedRef& ref);

static inline void SetEmpty(UnkReflValue* value) {
    value->data = nullptr;
    value->type = nullptr;
    value->alloc_flags = 2;
    value->by_reference = 1;
}

// A value that is released when it goes out of scope.
struct UnkOwnedValue_l0edfc0 : UnkReflValue {
    UnkOwnedValue_l0edfc0() { SetEmpty(this); }
    ~UnkOwnedValue_l0edfc0() { fn_71000a1c60(this); }
};

// The value's address: through data when flagged or larger than 8 bytes, else in place.
static inline void* ValueData(UnkReflValue* v) {
    if (!v->type)
        return nullptr;
    if (v->by_reference == 1 || v->type->m_size > 8)
        return v->data;
    return v;
}

static inline void SetEmpty(UnkReflTypedPtr* typed) {
    typed->type = nullptr;
    typed->ptr = nullptr;
}

// The value as a typed pointer to it.
static inline UnkReflTypedPtr AddressOf(UnkReflValue* value) {
    UnkReflTypedPtr typed;
    typed.type = reinterpret_cast<char*>(const_cast<CType*>(value->type));
    typed.ptr = ValueData(value);
    return typed;
}

static inline void Assign(UnkReflTypedPtr* self, const UnkReflTypedPtr& other) {
    if (&other != self) {
        self->type = other.type;
        self->ptr = other.ptr;
    }
}

static inline void Assign(UnkReflValue* self, const UnkReflValue& other) {
    fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(self),
                  reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&other));
}

static inline const CType* ClassOf(const CType* type) {
    return reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass();
}

// The typed pointer with its dynamic type.
static inline UnkReflTypedPtr Refined(const UnkReflTypedPtr* obj) {
    char* type = obj->type;
    void* ptr = obj->ptr;
    UnkReflTypedPtr typed;
    typed.type = fn_710009dcd8(fn_710009dcd8(type, ptr), ptr);
    typed.ptr = ptr;
    return typed;
}

static inline const CClass* AsClass(const CType* type) {
    return type && fn_710009d50c(ClassOf(type), fn_7100096100()) ? static_cast<const CClass*>(type) : nullptr;
}

static inline const CCollectionType* AsCollection(const CType* type) {
    return type && fn_710009d50c(ClassOf(type), fn_71000986d0()) ? static_cast<const CCollectionType*>(type) : nullptr;
}

// Iterators to a collection's first element and past its last one; empty when the type has none.
static inline UnkOwnedValue_l0edfc0 Begin(const UnkReflTypedPtr& object) {
    const CCollectionType* collection = AsCollection(reinterpret_cast<const CType*>(object.type));
    UnkOwnedValue_l0edfc0 it;
    if (collection->m_const_iterator && collection->m_const_begin &&
        object.type == reinterpret_cast<const char*>(collection)) {
        fn_71000a2014(&it, collection->m_const_iterator);
        reinterpret_cast<void (*)(void*, void*)>(collection->m_const_begin)(object.ptr, ValueData(&it));
    }
    return it;
}

static inline UnkOwnedValue_l0edfc0 End(const UnkReflTypedPtr& object) {
    const CCollectionType* collection = AsCollection(reinterpret_cast<const CType*>(object.type));
    UnkOwnedValue_l0edfc0 it;
    if (collection->m_const_iterator && collection->m_const_end &&
        object.type == reinterpret_cast<const char*>(collection)) {
        fn_71000a2014(&it, collection->m_const_iterator);
        reinterpret_cast<void (*)(void*, void*)>(collection->m_const_end)(object.ptr, ValueData(&it));
    }
    return it;
}

// An iterator over a class's fields.
struct UnkFieldIterator_l0edfc0 {
    const CVariable* field;
};

static inline void SetIterator(UnkReflValue* value, const CVariable* field) {
    UnkFieldIterator_l0edfc0 it = {field};
    UnkTypedRef ref = {reinterpret_cast<const CType*>(fn_71000b4b24()), &it};
    fn_71000a1d34(*value, ref);
}

void fn_71000edfc0(UnkListEntry_b0236* out, const UnkReflValue* value, void* arg) {
    fn_71000a179c(&out->value, value);
    SetEmpty(&out->typed);
    SetEmpty(&out->field_0x30);
    SetEmpty(&out->field_0x48);
    out->field_0x60 = reinterpret_cast<u64>(arg);
    Assign(&out->typed, fn_710009c460(AddressOf(&out->value)));

    const CType* type = fn_710009deb0(reinterpret_cast<const CType*>(out->typed.type));
    const CClass* cls = AsClass(type);
    if (cls) {
        if (out->typed.type && out->typed.ptr) {
            SetIterator(&out->field_0x30, cls->m_fields.values);
            SetIterator(&out->field_0x48, cls->m_fields.End());
        }
        out->kind = 0;
    } else if (fn_710009d50c(ClassOf(type), fn_71000986d0())) {
        if (out->typed.type && out->typed.ptr) {
            const UnkReflTypedPtr object = Refined(&out->typed);
            Assign(&out->field_0x30, Begin(object));
            Assign(&out->field_0x48, End(object));
        }
        out->kind = 1;
    } else {
        out->kind = 2;
    }
}
