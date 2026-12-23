// Unit 69 (base::reflection::attr): reads what a collection field's "CreateElement" function needs: the
// element class's fields (up to the first marked "XmlAttribute") and each parameter's name and "Required"
// attribute. The results are not used. Names and layouts are placeholders.
#include <algorithm>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU80.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::AttributeKey;
using base::reflection::Attributes;
using base::reflection::CClass;
using base::reflection::CCollectionType;
using base::reflection::CFunction;
using base::reflection::CType;
using base::reflection::CTypedValue;
using base::reflection::CVariable;
using base::reflection::ReflectedObject;

// The parameter list, returned in memory (src/base/reflection/UnkEnumValueNames.cpp's layout): each
// parameter's name and type.
struct UnkEnumType;
struct UnkReflParam {
    CStrId name;
    const CType* type;
};
struct UnkEnumNames : base::global::CRntVector<UnkReflParam> {
    UnkEnumNames(const UnkEnumNames& other);
    ~UnkEnumNames() { Free(); }
};
UnkEnumNames fn_710009b050(const UnkEnumType* type);
CFunction* fn_71000979a0(CClass* self, CVariable* field, const AttributeKey& key);

// An owned copy of an attribute's value.
struct UnkAttrValue_l08ef70 : CTypedValue {
    UnkAttrValue_l08ef70() {
        data = nullptr;
        type = nullptr;
        kind = 2;
        by_reference = 1;
    }
    UnkAttrValue_l08ef70(const CTypedValue& other) {
        data = nullptr;
        type = nullptr;
        kind = other.kind;
        const void* value = nullptr;
        if (other.type)
            value = other.by_reference == 1 || other.type->m_size > 8 ? other.data : &other;
        fn_71000a18d4(this, other.type, value, false);
    }
    ~UnkAttrValue_l08ef70() { fn_71000a1c60(this); }

    // The byte of a bool value, zero for a value of another type.
    u8 BoolByte() const {
        if (type && fn_710009d50c(type, base::reflection::ValueType<bool>()))
            return *static_cast<const u8*>(by_reference == 1 || type->m_size > 8 ? data : this);
        return 0;
    }
};

// A copy of the value under `key`, an empty one without it.
static inline UnkAttrValue_l08ef70 GetAttr(const Attributes& attrs, const AttributeKey& key) {
    const CTypedValue* found = attrs.values.Find(key.name);
    return found != attrs.values.End() ? UnkAttrValue_l08ef70(*found) : UnkAttrValue_l08ef70();
}

// The type if its own class is `base` or derives from it.
static inline bool IsA(const CType* type, const CClass* (*base)()) {
    const CClass* dynamic = reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass();
    return fn_710009d50c(dynamic, base());
}

static inline const CType* ResolveType(const CType* type) {
    return fn_710009c640(reinterpret_cast<ReflectedObject*>(const_cast<CType*>(type)));
}

void fn_710008ef70(void*, void*, CVariable* field, CClass* cls) {
    const CFunction* create = fn_71000979a0(cls, field, base::reflection::attr::CreateElement());
    if (!create)
        return;
    const CType* type = ResolveType(field->type);
    const CCollectionType* collection =
        IsA(type, fn_71000986d0) ? static_cast<const CCollectionType*>(type) : nullptr;
    const CType* element = ResolveType(collection->m_element);
    if (!element || !IsA(element, fn_7100096100))
        return;

    // Whether a field of the element is written as an XML attribute (the result is not used).
    const CClass* element_class = static_cast<const CClass*>(element);
    std::any_of(element_class->m_fields.values, element_class->m_fields.values + element_class->m_fields.count,
                [](const CVariable& f) {
                    return GetAttr(f.attrs, base::reflection::attr::XmlAttribute()).BoolByte();
                });

    // The parameters' names and whether each is required (the results are not used).
    UnkEnumNames params = fn_710009b050(reinterpret_cast<const UnkEnumType*>(create));
    for (u64 i = 0; i < params.count; ++i) {
        params.data[i].name.Text();
        const Attributes* attrs = create->ParamAttrs(i);
        if (attrs->values.count != 0)
            GetAttr(*attrs, base::reflection::attr::Required()).BoolByte();
    }
}
