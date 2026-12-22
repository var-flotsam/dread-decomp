// Unit 92 (the listing of a reflected object's values): steps the listing on, descending into the current
// value's next child and popping exhausted entries. Names and layouts are placeholders.
#include "base/UnkAssignedRecord_a1ba4.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkCompared_0x18.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkListEntry_b0236.h"
#include "game/UnkListOwner_b0236.h"
#include "game/UnkTU85.h"
#include "game/UnkTunableFieldHandle.h"
#include "game/UnkTunableReflValue.h"
#include "types.h"

using base::reflection::CPointerType;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkReadArg_b0026;
struct UnkReflField_ovb0221;

bool fn_71000e750c(UnkTunableFieldHandle* field);  // whether the field can be read
void fn_71000a1a24(UnkReflValue* out, const UnkTypedRef* v, u32 by_ref, u32 kind);
UnkReflTypedPtr fn_71000e7614(UnkReflField_ovb0221* self, const UnkReflTypedPtr* obj);
UnkReflTypedPtr fn_71000ee8f0(const UnkReflTypedPtr* self, const u64* key);
void fn_71000edfc0(UnkListEntry_b0236* out, const UnkReflValue* value, void* arg);
void fn_71000ee3d8(UnkEntryList_b0236* list, const UnkListEntry_b0236* source);
void fn_71000eef84(UnkEntryList_b0236* list, u32 n);

// A value that is released when it goes out of scope.
struct UnkOwnedValue_l0ee4e8 : UnkReflValue {
    ~UnkOwnedValue_l0ee4e8() { fn_71000a1c60(this); }
    void Assign(const UnkReflValue& other) {
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(static_cast<UnkReflValue*>(this)),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&other));
    }
};

// A list entry that releases its values.
struct UnkOwnedEntry_l0ee4e8 : UnkListEntry_b0236 {
    ~UnkOwnedEntry_l0ee4e8() {
        fn_71000a1c60(&field_0x48);
        fn_71000a1c60(&field_0x30);
        fn_71000a1c60(&value);
    }
};

// The value's address: through data when flagged or larger than 8 bytes, else in place.
static inline void* ValueData(UnkReflValue* v) {
    if (!v->type)
        return nullptr;
    if (v->by_reference == 1 || v->type->m_size > 8)
        return v->data;
    return v;
}


// The object a reflected pointer value points to, with its type; empty when the type is no pointer type.
static inline UnkReflTypedPtr PointeeOf(const CType* type, void* data) {
    const CPointerType* ptr_type =
        type && fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(), fn_710009bedc())
            ? static_cast<const CPointerType*>(type)
            : nullptr;
    if (ptr_type->m_get && ptr_type == type)
        return reinterpret_cast<UnkReflTypedPtr (*)(void*)>(ptr_type->m_get)(data);
    UnkReflTypedPtr none;
    none.ptr = nullptr;
    none.type = nullptr;
    return none;
}

// Advances a reflected iterator value by one.
static inline void Advance(UnkReflValue* value) {
    const CType* type = value->type;
    void* data = ValueData(value);
    const CPointerType* ptr_type =
        type && fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(), fn_710009bedc())
            ? static_cast<const CPointerType*>(type)
            : nullptr;
    if (ptr_type->m_increment && type == ptr_type)
        reinterpret_cast<void (*)(void*)>(ptr_type->m_increment)(data);
}

// The typed pointer with its dynamic type.
static inline UnkReflTypedPtr Refined(const UnkReflTypedPtr* obj) {
    char* type = obj->type;
    void* ptr = obj->ptr;
    UnkReflTypedPtr typed;
    typed.type = fn_710009dcd8(type, ptr);
    typed.ptr = ptr;
    return typed;
}

// A reference to the object a typed pointer names.
struct UnkObjectRef_l0ee4e8 : UnkTypedRef {
    explicit UnkObjectRef_l0ee4e8(const UnkReflTypedPtr& typed) { fn_71000a174c(this, &typed); }
};

// The object's member described by `field`, as a typed pointer.
static inline UnkReflTypedPtr MemberOf(UnkTunableFieldHandle* field, const UnkTypedRef& object) {
    return fn_71000e7614(reinterpret_cast<UnkReflField_ovb0221*>(field),
                         reinterpret_cast<const UnkReflTypedPtr*>(&object));
}

// The object's member whose name has the key `key`, as a typed pointer.
static inline UnkReflTypedPtr MemberNamed(const UnkTypedRef& object, const u64& key) {
    return fn_71000ee8f0(reinterpret_cast<const UnkReflTypedPtr*>(&object), &key);
}

// Makes `value` refer to a collection's element.
static inline void ReferToElement(UnkReflValue* value, const UnkReflTypedPtr& element) {
    fn_71000a1a24(value, reinterpret_cast<const UnkTypedRef*>(&element), 1, 2);
}

// Makes `value` refer to an object's member.
static inline void ReferToMember(UnkReflValue* value, const UnkReflTypedPtr& member) {
    fn_71000a1ae4(value, reinterpret_cast<const UnkTypedRef*>(&member), 1, 2);
}

// Pushes an entry for the current child of `entry`; false when there is none.
static inline bool PushChild(UnkListOwner_b0236* self, UnkListEntry_b0236* entry) {
    UnkOwnedValue_l0ee4e8 next;
    next.data = nullptr;
    next.type = nullptr;
    next.kind = 2;
    next.by_reference = 1;
    const CType* type = entry->field_0x30.type;
    void* data = ValueData(&entry->field_0x30);
    switch (entry->kind) {
    case 1: {
        UnkReflTypedPtr ref = PointeeOf(type, data);
        char* ref_type = ref.type;
        void* p = ref.ptr;
        UnkTypedRef obj;
        obj.type = reinterpret_cast<const CType*>(fn_710009dcd8(fn_710009dcd8(ref_type, p), p));
        obj.ptr = p;
        UnkTunableReflValue value;
        ReferToElement(&value, MemberNamed(obj, base::reflection::ElementFieldName().data->Key()));
        next.Assign(value);
        break;
    }
    case 0: {
        UnkTunableFieldHandle* field = static_cast<UnkTunableFieldHandle*>(PointeeOf(type, data).ptr);
        if (fn_71000e750c(field)) {
            UnkTunableReflValue value;
            ReferToMember(&value, MemberOf(field, UnkObjectRef_l0ee4e8(Refined(&entry->typed))));
            next.Assign(value);
        } else if (field->accessor || fn_71000e750c(field)) {
            UnkReflTypedPtr typed = Refined(&entry->typed);
            UnkTunableReflValue value = fn_71000e76dc(field, &typed);
            next.Assign(value);
        } else {
            fn_71000a2014(&next, field->type);
        }
        break;
    }
    }
    if (!next.type)
        return false;
    UnkOwnedEntry_l0ee4e8 child;
    fn_71000edfc0(&child, &next, entry);
    fn_71000ee3d8(&self->list, &child);
    return true;
}

bool fn_71000ee4e8(void* reader, u32 kind, UnkReadArg_b0026* arg, const base::global::CStrId* name) {
    UnkListOwner_b0236* self = static_cast<UnkListOwner_b0236*>(reader);
    s32 previous = self->field_0x28b8;
    self->field_0x28b8 = kind;
    if (previous >= static_cast<s32>(kind)) {
        while (self->list.count) {
            UnkListEntry_b0236* entry = &self->list.entries[self->list.count - 1];
            if (entry->field_0x30.type && !self->field_0x28bc &&
                !fn_71000a1ed4(reinterpret_cast<const UnkCompared_0x18*>(&entry->field_0x30),
                               reinterpret_cast<const UnkCompared_0x18*>(&entry->field_0x48)) &&
                PushChild(self, entry)) {
                self->field_0x28bc = 0;
                break;
            }
            self->field_0x28bc = 0;
            fn_71000eef84(&self->list, self->list.count - 1);
            if (self->list.count)
                Advance(&self->list.entries[self->list.count - 1].field_0x30);
        }
    }
    return self->list.count != 0;
}
