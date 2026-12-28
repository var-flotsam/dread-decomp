// CGameBlackboard's unit (tools/tu_map.py unit 1647): brings every property of the sections whose key +0xf0 doesn't
// hold to the type the registry's object for its name gives, converting the value where the types allow it and
// resetting it otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkCollectionIter.h"
#include "base/UnkParallelFind.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "game/CGameBlackboard.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkGameBlackboard_ovb0064;

UnkReflValue& fn_71000a1d34(UnkReflValue& self, const UnkTypedRef& ref);

// The object fn_7100aeb78c finds for a property's name: vf_0x30 gives the type its values have.
struct UnkPropertyDef_laeb1e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual const CType* vf_0x30();
};

struct UnkGameBlackboard_laeb1e4 : CBlackboard {
    base::global::CRntSmallDictionary<CStrId, void*> field_0xf0;
};
static_assert(__builtin_offsetof(UnkGameBlackboard_laeb1e4, field_0xf0) == 0xf0, "layout");

// A property's value (a reflected value's fields), released by its destructor. The fields are its own, not a base
// or a member of type UnkReflValue: the iterator's element then has one address expression.
struct UnkPropertyValue_laeb1e4 {
    void* data;
    const CType* type;
    u32 alloc_flags;
    u32 by_reference;

    // A default value of `type_`.
    explicit UnkPropertyValue_laeb1e4(const CType* type_)
        : data(nullptr), type(nullptr), alloc_flags(2), by_reference(1) {
        fn_71000a2014(AsRefl(), type_);
    }
    ~UnkPropertyValue_laeb1e4() { fn_71000a1c60(AsRefl()); }

    UnkReflValue* AsRefl() { return reinterpret_cast<UnkReflValue*>(this); }

    // Where the value is: the object it points to, or its own first field when that holds it.
    const void* Object() const { return by_reference == 1 || type->m_size > 8 ? data : this; }
};
static_assert(sizeof(UnkPropertyValue_laeb1e4) == sizeof(UnkReflValue), "layout");

inline UnkPropertyValue_laeb1e4* Values_laeb1e4(const UnkSectionData* data) {
    return static_cast<UnkPropertyValue_laeb1e4*>(data->properties.values);
}

inline UnkPropertyValue_laeb1e4* End_laeb1e4(const UnkSectionData* data) {
    return &Values_laeb1e4(data)[data->properties.count];
}

// The value stored under `name`, or the end of the values.
inline UnkPropertyValue_laeb1e4* Find_laeb1e4(const UnkSectionData* data, const CStrId& name) {
    for (u32 i = 0; i < data->properties.count; ++i) {
        if (data->properties.ids[i] == name)
            return &Values_laeb1e4(data)[i];
    }
    return End_laeb1e4(data);
}

// An iterator over a section's properties: it walks the ids and the values together and hands out the
// current pair through an iterator value that refers to them.
struct UnkPropertyIter_laeb1e4 {
    UnkSectionData* data;
    base::UnkIterValue<UnkPropertyValue_laeb1e4, CStrId> current;

    UnkPropertyIter_laeb1e4(UnkSectionData* data, const CStrId* ids, UnkPropertyValue_laeb1e4* values) : data(data) {
        current.state = 2;
        SetValue(values);
        SetName(ids);
    }

    void SetValue(UnkPropertyValue_laeb1e4* value) { current.ref.element = value; }
    void SetName(const CStrId* name) { current.ref.index = name; }
    const CStrId& Name() const { return current.Index(); }

    bool AtEnd() const { return current.ref.index == &data->properties.ids[data->properties.count]; }
    void operator++() {
        ++current.ref.index;
        ++current.ref.element;
    }

    // Finds the place of `name` among the ids.
    bool FindIndex(const CStrId& name, u32& index) const {
        for (u32 i = 0; i < data->properties.count; ++i) {
            if (data->properties.ids[i] == name) {
                index = i;
                return true;
            }
        }
        return false;
    }

    UnkReflValue* Values() const { return static_cast<UnkReflValue*>(data->properties.values); }
    UnkReflValue* End() const { return &Values()[data->properties.count]; }

    // The value stored under `name`, or the end of the values.
    UnkReflValue* Find(const CStrId& name) const {
        u32 index;
        if (FindIndex(name, index))
            return &Values()[index];
        return End();
    }

    const CType* ValueType() const {
        UnkPropertyValue_laeb1e4* value = Find_laeb1e4(data, Name());
        return value != End_laeb1e4(data) ? value->type : nullptr;
    }
};

void fn_7100aeb1e4(UnkGameBlackboard_laeb1e4* self) {
    for (CBlackboard::CSection **it = self->sections, **end = self->sections + self->count; it != end; ++it) {
        CBlackboard::CSection* section = *it;
        if (UnkParallelFindSlot(&self->field_0xf0, section->key) != &self->field_0xf0.values[self->field_0xf0.count])
            continue;
        for (UnkPropertyIter_laeb1e4 property(&section->data, section->data.properties.ids, Values_laeb1e4(&section->data));
             !property.AtEnd(); ++property) {
            const CStrId& name = property.Name();
            UnkReflValue* current = property.Find(name);
            const CType* current_type = nullptr;
            void* current_object = nullptr;
            if (current != property.End()) {
                current_type = current->type;
                if (current_type)
                    current_object =
                        current->by_reference == 1 || current_type->m_size > 8 ? current->data : current;
            }
            UnkTypedRef current_ref;
            fn_71000a16e0(&current_ref, current_type, current_object);
            UnkPropertyDef_laeb1e4** def = reinterpret_cast<UnkPropertyDef_laeb1e4**>(
                fn_7100aeb78c(reinterpret_cast<UnkGameBlackboard_ovb0064*>(self), section->key, name));
            if (!*def || (*def)->vf_0x30() == property.ValueType())
                continue;
            if (fn_710009d52c(property.ValueType(), (*def)->vf_0x30())) {
                UnkPropertyValue_laeb1e4 converted((*def)->vf_0x30());
                UnkPropertyValue_laeb1e4* source = Find_laeb1e4(property.data, property.Name());
                const CType* source_type = nullptr;
                void* source_object = nullptr;
                if (source != End_laeb1e4(property.data)) {
                    source_type = source->type;
                    if (source_type)
                        source_object =
                            source->by_reference == 1 || source_type->m_size > 8 ? source->data : source;
                }
                UnkTypedRef source_ref;
                fn_71000a16e0(&source_ref, source_type, source_object);
                fn_71000a1d34(*converted.AsRefl(), source_ref);
                UnkPropertyValue_laeb1e4* value = Find_laeb1e4(&section->data, property.Name());
                const CType* type = converted.type;
                const void* object = type ? converted.Object() : nullptr;
                fn_71000a1c60(value->AsRefl());
                fn_71000a18d4(value->AsRefl(), type, object, false);
            } else {
                fn_71000a2014(Find_laeb1e4(&section->data, property.Name())->AsRefl(), (*def)->vf_0x30());
            }
        }
    }
}
