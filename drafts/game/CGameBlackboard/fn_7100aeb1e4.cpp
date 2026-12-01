// CGameBlackboard's unit (1647): brings every property of the sections that have no id set to the type
// its declaration expects, converting the value where it can and resetting it otherwise.
// Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "game/UnkTunableReflValue.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::CTypedValue;
using base::reflection::UnkTypedRef;

// A property's declaration: its type is what vf_0x30 returns.
struct UnkPropertyDecl_laeb1e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual const CType* vf_0x30();
};

struct UnkGameBlackboard_laeb1e4 : CBlackboard {
    base::global::CRntSmallDictionary<CStrId, void*> id_sets;
};
static_assert(__builtin_offsetof(UnkGameBlackboard_laeb1e4, id_sets) == 0xf0, "id_sets offset");

UnkPropertyDecl_laeb1e4** fn_7100aeb78c(UnkGameBlackboard_laeb1e4* self, CBlackboard::CSection* section,
                                        const CStrId& key);
bool fn_71000a1d34(base::reflection::UnkReflValue* self, const UnkTypedRef* src);

// The value stored under `key` in a section's properties, or the end slot.
inline CTypedValue* FindProperty(UnkSectionData* data, const CStrId& key) {
    UnkPropertyArrays& a = data->properties;
    for (u32 i = 0; i < a.count; ++i)
        if (a.ids[i] == key)
            return &static_cast<CTypedValue*>(a.values)[i];
    return &static_cast<CTypedValue*>(a.values)[a.count];
}

inline bool IsEnd(UnkSectionData* data, const CTypedValue* v) {
    return v == &static_cast<CTypedValue*>(data->properties.values)[data->properties.count];
}

// Where a value's data is: the pointer it holds, or the value itself when that is small enough.
inline void* ValueData(CTypedValue* v) {
    const char* type = v->type;
    if (!type)
        return nullptr;
    return v->by_reference == 1 || *reinterpret_cast<const u64*>(type + 0x18) > 8 ? v->data : v;
}

// An iterator over a section's properties that keeps the current (id, value) pair.
struct UnkPropertyIter_laeb1e4 {
    UnkSectionData* data;
    base::UnkIterValue<UnkTunableReflValue, CStrId> current;

    UnkPropertyIter_laeb1e4(UnkSectionData* d, const CStrId* ids, UnkTunableReflValue* values) : data(d) {
        current.state = 2;
        current.ref.element = values;
        current.ref.index = ids;
    }
    static UnkPropertyIter_laeb1e4 Begin(UnkSectionData* d) {
        return UnkPropertyIter_laeb1e4(d, d->properties.ids, static_cast<UnkTunableReflValue*>(d->properties.values));
    }
    bool AtEnd() const { return current.ref.index == &data->properties.ids[data->properties.count]; }
    void Next() {
        ++current.ref.index;
        ++current.ref.element;
    }
    const CStrId& Key() { return current.Index(); }

    const CType* ValueType() {
        CTypedValue* v = FindProperty(data, Key());
        return IsEnd(data, v) ? nullptr : reinterpret_cast<const CType*>(v->type);
    }
    void ValueRef(UnkTypedRef* out, const CStrId& key) {
        CTypedValue* v = FindProperty(data, key);
        const char* type = nullptr;
        void* p = nullptr;
        if (!IsEnd(data, v)) {
            type = v->type;
            p = ValueData(v);
        }
        fn_71000a16e0(out, type, p);
    }
};

void fn_7100aeb1e4(UnkGameBlackboard_laeb1e4* self) {
    for (CBlackboard::CSection **it = self->sections, **end = self->sections + self->count; it != end; ++it) {
        CBlackboard::CSection* section = *it;
        if (self->id_sets.Find(section->key) != self->id_sets.End())
            continue;
        for (UnkPropertyIter_laeb1e4 prop = UnkPropertyIter_laeb1e4::Begin(&section->data); !prop.AtEnd(); prop.Next()) {
            const CStrId& key = prop.Key();
            UnkTypedRef old_value;
            prop.ValueRef(&old_value, key);
            UnkPropertyDecl_laeb1e4** decl = fn_7100aeb78c(self, section, key);
            if (!*decl)
                continue;
            if ((*decl)->vf_0x30() == prop.ValueType())
                continue;
            if (fn_710009d52c(prop.ValueType(), (*decl)->vf_0x30())) {
                UnkTunableReflValue converted;
                converted.data = nullptr;
                converted.type = nullptr;
                converted.kind = 2;
                converted.by_reference = 1;
                fn_71000a2014(&converted, (*decl)->vf_0x30());
                UnkTypedRef src;
                prop.ValueRef(&src, prop.Key());
                fn_71000a1d34(&converted, &src);
                CTypedValue* slot = FindProperty(&section->data, prop.Key());
                const char* type = converted.type;
                void* p = ValueData(&converted);
                fn_71000a1c60(slot);
                fn_71000a18d4(slot, reinterpret_cast<const CType*>(type), p, false);
            } else {
                fn_71000a2014(FindProperty(&section->data, prop.Key()), (*decl)->vf_0x30());
            }
        }
    }
}
