// CActorComponentDef's unit (tools/tu_map.py unit 343): reads a reflected object's fields from a file: a count, then
// for each field its name, the name of its value's type and the value; a nested object is read the same way. False
// as soon as a field's value cannot be read.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/UnkCloneHelpers.h"
#include "base/core/CBaseObject.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CEnumType.h"
#include "base/reflection/CPointerType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkTU56.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CEnumType;
using base::reflection::CPointerType;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkTypedRef;
using base::reflection::ValueType;

const base::reflection::CClass* fn_7100023464();  // base::core::CBaseObject::refl_GetClass
bool CEnumType_TryGetValueByNameId(const CEnumType* self, const base::global::CStrId* name, s32* out);

// The result of fn_7100024140 for a string type.
static const s32 kStringKind = 's';

// Whether a type descriptor is of the class `Get` describes.
template <const CClass* (*Get)()>
static inline bool IsKind_l253b80(const CType* type) {
    return fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(), Get());
}

// The type as a pointer type, or null.
static inline const CPointerType* AsPointer_l253b80(const CType* type) {
    return IsKind_l253b80<fn_710009bedc>(type) ? static_cast<const CPointerType*>(type) : nullptr;
}

// The class's field of that name, or the end of its fields.
static inline CVariable* FindField_l253b80(CClass* cls, const CStrId& name) {
    return cls->m_fields.FindIf([&name](u64 key) { return key == name.data->Key(); });
}

// The object with its class, as the target of a field's setter.
static inline UnkTypedRef RefTo_l253b80(ReflectedObject* object) {
    return UnkTypedRef{object->refl_GetDynamicClass(), object};
}

// A value with its type.
template <class T>
static inline UnkTypedRef PointTo_l253b80(const T& value) {
    return UnkTypedRef{ValueType<T>(), const_cast<T*>(&value)};
}

// Sets a field of the object from a typed value.
static inline void Set_l253b80(CVariable* field, const UnkTypedRef& target, const UnkTypedRef& value) {
    SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(&target),
                           reinterpret_cast<UnkReflValueArg*>(const_cast<UnkTypedRef*>(&value)));
}

// The member object a field of the object holds.
static inline UnkReflTypedPtr Member_l253b80(CVariable* field, const UnkTypedRef& owner) {
    return GetReflectedFieldTypedPtr(reinterpret_cast<UnkReflField*>(field),
                                     reinterpret_cast<const UnkReflTypedPtr*>(&owner));
}

// The type of what a pointer holds, refined for the object.
static inline const CType* DynamicType_l253b80(char* type, void* object) {
    return reinterpret_cast<const CType*>(fn_710009dcd8(fn_710009dcd8(type, object), object));
}

// What the pointer points to; nothing when its type cannot be followed.
static inline UnkReflTypedPtr Pointee_l253b80(const CType* type, void* pointer) {
    const CPointerType* pointer_type = type ? AsPointer_l253b80(type) : nullptr;
    if (pointer_type->m_get && pointer_type == type)
        return reinterpret_cast<UnkReflTypedPtr (*)(void*)>(pointer_type->m_get)(pointer);
    UnkReflTypedPtr none;
    none.type = nullptr;
    none.ptr = nullptr;
    return none;
}

// NON_MATCHING(minor): one compare has its two operands swapped.
bool fn_7100253b80(CRntFile* file, ReflectedObject* object) {
    CClass* cls = const_cast<CClass*>(object->refl_GetDynamicClass());
    s32 count = 0;
    CRntFile_Read(file, &count, 4, 1);
    bool result = true;
    for (s32 i = 0; result && i < count; ++i) {
        const char* type;
        const char* name;
        CRntFile_ReadCString(file, &name);
        CRntFile_ReadCString(file, &type);
        CVariable* field = FindField_l253b80(cls, CStrId(name, true));

        bool read = true;
        bool known = true;
        if (strcmp(type, "float") == 0) {
            f32 value = 0.0f;
            CRntFile_Read(file, &value, 4, 1);
            if (field != cls->m_fields.End())
                Set_l253b80(field, RefTo_l253b80(object), PointTo_l253b80(value));
        } else if (strcmp(type, "int") == 0) {
            s32 value = 0;
            CRntFile_Read(file, &value, 4, 1);
            if (field != cls->m_fields.End())
                Set_l253b80(field, RefTo_l253b80(object), PointTo_l253b80(value));
        } else if (strcmp(type, "bool") == 0) {
            bool value;
            CRntFile_Read(file, &value, 1, 1);
            if (field != cls->m_fields.End())
                Set_l253b80(field, RefTo_l253b80(object), PointTo_l253b80(value));
        } else if (strcmp(type, "vec2") == 0) {
            base::math::CVector2D value = {0.0f, 0.0f};
            CRntFile_Read(file, &value, 8, 1);
            if (field != cls->m_fields.End())
                Set_l253b80(field, RefTo_l253b80(object), PointTo_l253b80(value));
        } else if (strcmp(type, "vec3") == 0) {
            base::math::CVector3D value;
            value.x = 0.0f;
            value.y = 0.0f;
            value.z = 0.0f;
            CRntFile_Read(file, &value, 12, 1);
            if (field != cls->m_fields.End())
                Set_l253b80(field, RefTo_l253b80(object), PointTo_l253b80(value));
        } else if (strcmp(type, "vec4") == 0) {
            base::math::CVector4D value = {0.0f, 0.0f, 0.0f, 0.0f};
            CRntFile_Read(file, &value, 16, 1);
            if (field != cls->m_fields.End())
                Set_l253b80(field, RefTo_l253b80(object), PointTo_l253b80(value));
        } else if (strcmp(type, "string") == 0) {
            char text[0x80];
            fn_710007ca94(file, text);
            if (field != cls->m_fields.End()) {
                if (fn_7100024140(field->type) == kStringKind) {
                    Set_l253b80(field, RefTo_l253b80(object), PointTo_l253b80<const char*>(text));
                } else {
                    // An enumerator's name.
                    const CType* field_type = field->type;
                    const bool is_enum = IsKind_l253b80<fn_710009921c>(field_type);
                    if (field_type && is_enum) {
                        s32 value;
                        if (CEnumType_TryGetValueByNameId(static_cast<const CEnumType*>(field_type),
                                                          &static_cast<const CStrId&>(CStrId(text, true)), &value)) {
                            UnkTypedRef target = {object->refl_GetDynamicClass(), object};
                            UnkTypedRef arg;
                            fn_71000a16e0(&arg, field_type, &value);
                            Set_l253b80(field, target, arg);
                        }
                    }
                }
            }
        } else if (strcmp(type, "assetid") == 0) {
            char text[0x80];
            fn_710007ca94(file, text);
            if (field != cls->m_fields.End())
                Set_l253b80(field, RefTo_l253b80(object), PointTo_l253b80<const char*>(text));
        } else if (strcmp(type, "object") == 0) {
            known = false;
            read = false;
            UnkReflTypedPtr member = Member_l253b80(field, RefTo_l253b80(object));
            if (member.type && member.ptr) {
                void* member_object = nullptr;
                char* member_type = nullptr;
                if (IsKind_l253b80<fn_7100096100>(reinterpret_cast<const CType*>(member.type))) {
                    member_object = member.ptr;
                    member_type = member.type;
                } else if (member.type &&
                           IsKind_l253b80<fn_710009bedc>(reinterpret_cast<const CType*>(member.type))) {
                    void* pointer = member.ptr;
                    const CType* pointer_type = DynamicType_l253b80(member.type, pointer);
                    if (IsKind_l253b80<fn_7100096100>(AsPointer_l253b80(pointer_type)->m_pointee)) {
                        UnkReflTypedPtr pointee = Pointee_l253b80(pointer_type, pointer);
                        member_type = pointee.type;
                        member_object = pointee.ptr;
                    }
                }
                if (member_object && member_type) {
                    known = true;
                    if (fn_710009d50c(DynamicType_l253b80(member_type, member_object), fn_7100023464()))
                        read = fn_7100253b80(file, static_cast<ReflectedObject*>(member_object));
                }
            }
        } else {
            known = false;
        }
        result = (read & known) != 0;
    }
    return result;
}
