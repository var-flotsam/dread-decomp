// base::reflection's unit (unit 82): a visitor's walk over a reflected object: each field it accepts is handed
// to the field type's visit slot with the field's value, then each function of the class is reported, and
// the object last.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/IsLinkAttributeSet.h"
#include "game/UnkTU85.h"
#include "game/UnkTunableFieldHandle.h"
#include "game/UnkTunableReflValue.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CFunction;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

bool fn_71000e74bc(UnkReflField* field);  // whether a field without an accessor can be set

struct UnkObjectVisitor_l0a23f0;

// A field's type as the walk sees it: its visit slot.
struct UnkVisitedType_l0a23f0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40(UnkTypedRef* value, UnkObjectVisitor_l0a23f0* visitor);
};

struct UnkObjectVisitor_l0a23f0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual s32 vf_0xe8();
    virtual void vf_0xf0(const UnkReflTypedPtr* obj);
    virtual s32 vf_0xf8(CVariable* field);
    virtual void vf_0x100(CVariable* field);
    virtual void vf_0x108(CFunction* function);

    u32 field_0x8;  // nonzero: only fields of pointer type are read through values
};

static inline const CClass* AsClass(const CType* type) {
    return fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(), fn_7100096100())
               ? static_cast<const CClass*>(type)
               : nullptr;
}

static inline bool IsPointerType(const CType* type) {
    return fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(), fn_710009bedc());
}

static inline UnkVisitedType_l0a23f0* AsVisited(const CType* type) {
    return reinterpret_cast<UnkVisitedType_l0a23f0*>(const_cast<CType*>(type));
}

// The dynamic type of the object of `type` at `ptr`.
static inline const CType* DynamicType(const CType* type, void* ptr) {
    return reinterpret_cast<const CType*>(
        fn_710009dcd8(const_cast<char*>(reinterpret_cast<const char*>(type)), ptr));
}

// Where a reflected value's data is: inline when it fits in 8 bytes, else through its pointer.
static inline void* ValueData(UnkReflValue* value) {
    if (!value->type)
        return nullptr;
    if (value->by_reference == 1 || value->type->m_size > 8)
        return value->data;
    return value;
}

// Hands the field's type the value at `at`, by its dynamic type, if there is one.
static inline void VisitAt(UnkObjectVisitor_l0a23f0* self, const CVariable* field, UnkTypedRef at) {
    UnkTypedRef ref;
    if (at.type && at.ptr) {
        UnkVisitedType_l0a23f0* type = AsVisited(field->type);
        ref.type = DynamicType(at.type, at.ptr);
        ref.ptr = at.ptr;
        type->vf_0x40(&ref, self);
    }
}

static inline void Assign(UnkReflValue* to, const UnkReflValue& from) {
    fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(to), reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&from));
}

bool fn_71000a23f0(UnkObjectVisitor_l0a23f0* self, const UnkReflTypedPtr* obj) {
    if (self->vf_0xe8() == 1) {
        const CType* type = reinterpret_cast<const CType*>(obj->type);
        const CClass* cls = nullptr;
        if (type)
            cls = AsClass(type);
        for (CVariable *field = cls->m_fields.values, *end = field + cls->m_fields.count; field != end; ++field) {
            if (self->vf_0xf8(field) == 1) {
                if (fn_71000e74bc(reinterpret_cast<UnkReflField*>(field))) {
                    UnkReflTypedPtr at = GetReflectedFieldTypedPtr(reinterpret_cast<UnkReflField*>(field), obj);
                    if (at.type && at.ptr) {
                        UnkVisitedType_l0a23f0* type = AsVisited(field->type);
                        void* ptr = at.ptr;
                        UnkTypedRef ref = {DynamicType(reinterpret_cast<const CType*>(at.type), ptr), ptr};
                        type->vf_0x40(&ref, self);
                    }
                } else if (self->field_0x8 != 0) {
                    if (IsPointerType(field->type)) {
                        UnkTunableReflValue value(base::reflection::refl_EmptyValue());
                        UnkTunableFieldHandle* handle = reinterpret_cast<UnkTunableFieldHandle*>(field);
                        if (handle->accessor || fn_71000e750c(handle))
                            Assign(&value, fn_71000e76dc(handle, obj));
                        void* ptr = ValueData(&value);
                        VisitAt(self, field, {value.type, ptr});
                    }
                } else {
                    UnkTunableReflValue value(base::reflection::refl_EmptyValue());
                    UnkTunableFieldHandle* handle = reinterpret_cast<UnkTunableFieldHandle*>(field);
                    if (handle->accessor || fn_71000e750c(handle))
                        Assign(&value, fn_71000e76dc(handle, obj));
                    else
                        fn_71000a2014(&value, field->type);
                    void* ptr = ValueData(&value);
                    VisitAt(self, field, {value.type, ptr});
                }
            }
            self->vf_0x100(field);
        }
        for (CFunction *function = cls->m_functions.values, *end = function + cls->m_functions.count;
             function != end; ++function)
            self->vf_0x108(function);
    }
    self->vf_0xf0(obj);
    return true;
}
