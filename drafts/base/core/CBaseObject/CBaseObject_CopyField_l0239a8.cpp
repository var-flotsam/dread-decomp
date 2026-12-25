// base::core::CBaseObject's unit (unit 29): copies the reflected field of `src` into the field of the same
// name in `dst`, reading and writing the value as the field's type code says.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CRntString;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::CVector4D;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::UnkReflValue;
using base::reflection::ValueType;

struct UnkClassField_b49a1 {
    u8 data[0xb0];
};

struct UnkBaseObject_b49a1 {
    virtual const CClass* vf_0x0() const;
};

namespace {

// Where a reflected value's data is: inline when it fits in 8 bytes, else through data.
inline const void* ValueData(const UnkReflValue& v) {
    if (!v.type)
        return nullptr;
    if (v.by_reference == 1 || v.type->m_size > 8)
        return v.data;
    return &v;
}

// An object or a value with its type, as the field accessors take them.
struct UnkCopyRef {
    const void* type;
    const void* ptr;

    UnkCopyRef() {}
    UnkCopyRef(const void* type_, const void* ptr_) : type(type_), ptr(ptr_) {}
    // The value's own storage, to be written to.
    explicit UnkCopyRef(const UnkReflValue& storage) : type(storage.type), ptr(ValueData(storage)) {}
};

// A reflected value as an argument.
struct UnkCopyArg : UnkCopyRef {
    explicit UnkCopyArg(const UnkReflValue& value) {
        fn_71000a1710(reinterpret_cast<UnkReflValueArg*>(this), &value);
    }
};

inline bool GetField(CVariable* field, const UnkCopyRef& obj, const UnkCopyRef& value) {
    return ReadReflectedFieldIntoTypedRef(reinterpret_cast<UnkReflField*>(field),
                                          reinterpret_cast<const UnkReflFieldObject*>(&obj),
                                          reinterpret_cast<UnkReflValueArg*>(const_cast<UnkCopyRef*>(&value)));
}
inline bool SetField(CVariable* field, const UnkCopyRef& obj, const UnkCopyRef& value) {
    return SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field),
                                  reinterpret_cast<const UnkReflFieldObject*>(&obj),
                                  reinterpret_cast<UnkReflValueArg*>(const_cast<UnkCopyRef*>(&value)));
}

// A value made for a type, released at the end of its scope.
struct UnkScopedValue : UnkReflValue {
    explicit UnkScopedValue(const CType* value_type) {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
        fn_71000a2014(this, value_type);
    }
    ~UnkScopedValue() { fn_71000a1c60(this); }
};

}  // namespace

bool fn_71000239a8(void* dst, UnkBaseObject_b49a1* src, UnkClassField_b49a1* field, u32 flag) {
    UnkBaseObject_b49a1* self = static_cast<UnkBaseObject_b49a1*>(dst);
    CVariable* from = reinterpret_cast<CVariable*>(field);
    UnkCopyRef source(src->vf_0x0(), src);
    UnkCopyRef target(fn_710009dcd8(reinterpret_cast<char*>(const_cast<CClass*>(self->vf_0x0())), self), self);
    CClass* cls = const_cast<CClass*>(self->vf_0x0());
    CVariable* to = cls->m_fields.FindIf([from](const u64& key) { return from->name.data->Key() == key; });
    const CVariable* end = cls->m_fields.End();
    if (!to || to == end)
        return false;

    // Each case reads the field of `source` and writes the value to the field of `target`.
    switch (fn_7100024140(from->type)) {
    case 'b': {
        bool value = false;
        if (GetField(from, source, UnkCopyRef(ValueType<bool>(), &value)))
            return SetField(to, target, UnkCopyRef(ValueType<bool>(), &value));
        break;
    }
    case 'f': {
        f32 value = 0.0f;
        if (GetField(from, source, UnkCopyRef(ValueType<f32>(), &value)))
            return SetField(to, target, UnkCopyRef(ValueType<f32>(), &value));
        break;
    }
    case 'i': {
        s32 value = 0;
        if (GetField(from, source, UnkCopyRef(ValueType<s32>(), &value)))
            return SetField(to, target, UnkCopyRef(ValueType<s32>(), &value));
        break;
    }
    case 's': {
        CRntString value(g_empty_text);
        if (GetField(from, source, UnkCopyRef(ValueType<CRntString>(), &value)))
            return SetField(to, target, UnkCopyRef(ValueType<CRntString>(), &value));
        break;
    }
    case 'v': {
        CVector3D value;
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        if (GetField(from, source, UnkCopyRef(ValueType<CVector3D>(), &value)))
            return SetField(to, target, UnkCopyRef(ValueType<CVector3D>(), &value));
        break;
    }
    case 'w': {
        CVector4D value = {0.0f, 0.0f, 0.0f, 0.0f};
        if (GetField(from, source, UnkCopyRef(ValueType<CVector4D>(), &value)))
            return SetField(to, target, UnkCopyRef(ValueType<CVector4D>(), &value));
        break;
    }
    case 'y': {
        CVector2D value = {0.0f, 0.0f};
        if (GetField(from, source, UnkCopyRef(ValueType<CVector2D>(), &value)))
            return SetField(to, target, UnkCopyRef(ValueType<CVector2D>(), &value));
        break;
    }
    case 'e': {
        UnkScopedValue value(from->type);
        if (GetField(from, source, UnkCopyRef(value)))
            return SetField(to, target, UnkCopyArg(value));
        break;
    }
    }
    return false;
}
