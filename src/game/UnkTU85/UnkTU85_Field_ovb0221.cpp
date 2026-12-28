// Unit 85 (no reflected class; 0x71000e6ce0-0x71000e8728, after src/base/reflection/UnkUnit85/): helpers over
// reflected fields. A bool attribute test of a holder (fn_71000e6db0, over the attribute fn_710009ddd4 finds); the
// pass over the attributes of a class entry that hands each one to the handler registered for its key
// (fn_71000e7420); the typed pointer of a field of an object (fn_71000e7614) and its value (fn_71000e77dc), through
// the field's accessor (+0x18) or from its storage at the offset (+0x8); a member field's constructor
// (base::reflection::CVariable: no accessors, two empty attribute containers; fn_71000e6e4c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAssignedRecord_a1ba4.h"
#include "base/UnkCloneHelpers.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/reflection.h"
#include "base/reflection/CType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkFieldArgs85 {
    void* a;
    void* b;
};

struct UnkFieldAccessor85 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkReflValue vf_0x10(const UnkTypedRef& obj, const UnkFieldArgs85& args, u32 flags);
};

// Whether the bool attribute under the key (fn_7100090910) is set; false for a null holder.
bool IsLinkAttributeSet(UnkVersionEntry* self) {
    u32 ok = (u64)self;
    if (self) {
        ok = 0;
        UnkReflValue v = CType_GetAttributeValue(self, base::reflection::attr::IsLink());
        const CType* type = v.type;
        if (type && fn_710009d50c(type, base::reflection::ValueType<bool>()))
            ok = *base::reflection::refl_ArgValue<u8>(&v);
        fn_71000a1c60(&v);
    }
    return ok != 0;
}

struct UnkVersionRegistry;
struct UnkAttrHandler85 {
    u8 pad_0x0[8];
    void (*handler)(void* key, void* value, void* field, void* owner);
};
UnkAttrHandler85* fn_71000a5350(UnkVersionRegistry* registry, const base::global::CStrId* key);

// Hands each attribute of the field to the handler registered for its key.
void fn_71000e7420(base::reflection::CVariable* self, base::reflection::CClass* owner) {
    auto& attrs = self->attrs.values;
    for (u64 i = 0; i < attrs.count; ++i) {
        UnkAttrHandler85* h = fn_71000a5350(g_unk_7101d4c8d0, &attrs.keys[i]);
        if (h) {
            auto fn = h->handler;
            base::reflection::CTypedValue* value = &attrs.values[i];
            fn(&attrs.keys[i], value, self, owner);
        }
    }
}

// A reflected field: its offset in the object (-1 when it has an accessor), its type and its accessor.
struct UnkReflField_ovb0221 {
    void* vtable;
    u32 offset;  // 0x8
    u8 pad_0xc[4];
    char* type;                    // 0x10
    UnkFieldAccessor85* accessor;  // 0x18
};

// Where a reflected value's data is: inline when it fits in 8 bytes, else through field_0x0.
static inline void* ValueData85(UnkReflValue* v) {
    if (!v->type)
        return nullptr;
    if (v->by_reference == 1 || v->type->m_size > 8)
        return v->data;
    return v;
}

// The typed pointer of a field of the object `obj` points to: its storage in the object, or the value its
// accessor gives.
UnkReflTypedPtr fn_71000e7614(UnkReflField_ovb0221* self, const UnkReflTypedPtr* obj) {
    UnkReflTypedPtr r;
    if (self->offset == 0xffffffff) {
        UnkReflTypedPtr o;
        o = *obj;
        void* p = o.ptr;
        UnkTypedRef typed = {reinterpret_cast<const CType*>(fn_710009dcd8(o.type, p)), p};
        UnkReflValue value = self->accessor->vf_0x10(typed, UnkFieldArgs85{nullptr, nullptr}, 0);
        r.type = const_cast<char*>(reinterpret_cast<const char*>(value.type));
        r.ptr = ValueData85(&value);
        fn_71000a1c60(&value);
        return r;
    }
    char* type = self->type;
    char* ptr = static_cast<char*>(obj->ptr) + self->offset;
    r.type = fn_710009dcd8(type, ptr);
    r.ptr = ptr;
    return r;
}

// The value of a field of the object `obj` points to, through its accessor or copied out of its storage.
UnkReflValue fn_71000e77dc(UnkReflField_ovb0221* field, const UnkReflTypedPtr* obj) {
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    if (UnkFieldAccessor85* accessor = field->accessor) {
        void* p = obj->ptr;
        UnkReflValue v = accessor->vf_0x10(
            UnkTypedRef{reinterpret_cast<const CType*>(fn_710009dcd8(obj->type, p)), p}, UnkFieldArgs85{nullptr, nullptr}, 0);
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(&r), reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&v));
        fn_71000a1c60(&v);
        return r;
    }
    fn_71000a2014(&r, reinterpret_cast<const CType*>(field->type));
    char* type = field->type;
    UnkTypedRef ref;
    fn_71000a16e0(&ref, reinterpret_cast<const CType*>(type), static_cast<char*>(obj->ptr) + field->offset);
    UnkTypedRef dst = {r.type, ValueData85(&r)};
    CType_AssignOrConvertValue(reinterpret_cast<const CType*>(type), &ref, &dst);
    return r;
}

// Makes the accessor hold the index -1 (no function) as a u64: the old value destroyed, the new one
// constructed from a temporary.
static inline void InitNoAccessor(base::reflection::InlineValue* slot) {
    s64 index = -1;
    slot->type = nullptr;
    const CType* t = fn_7100010e58();
    if (slot->type) {
        slot->type->m_destroy(slot);
        slot->type = nullptr;
    }
    slot->type = t;
    if (t->m_moveConstruct)
        t->m_moveConstruct(slot, &index);
}

// A member field's constructor: no name, no offset, no accessors and two empty attribute containers.
void fn_71000e6e4c(base::reflection::CVariable* self, const CType* type) {
    using base::reflection::Attributes;
    using base::reflection::EAttributeTarget;
    self->name.data = nullptr;
    if (__builtin_expect(!g_string_pool, 1))
        base::global::EnsureStringPool();
    self->name.data = &g_string_pool->empty;
    self->offset = 0xffffffff;
    self->type = type;
    InitNoAccessor(&self->getter);
    InitNoAccessor(&self->setter);
    new (&self->attrs) Attributes(type, EAttributeTarget::Variable);
    new (&self->element_attrs) Attributes(nullptr, EAttributeTarget::Variable);
    self->inherited = false;
    self->field_0xa9 = false;
}
