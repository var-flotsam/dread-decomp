// base::reflection::CClass's unit (unit 72): a class takes its parent's part: the type attributes, then
// each member field and function, merged into its own of the same name or copied and marked inherited.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAliasWord_71000dc190.h"
#include "base/UnkValue_71000dc190.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::Attributes;
using base::reflection::CClass;
using base::reflection::CFunction;
using base::reflection::CType;
using base::reflection::CVariable;

using UnkKeyedArray_71000dc190 = base::global::CRntSmallDictionary<UnkAliasWord_71000dc190, UnkValue_71000dc190>;

namespace refl_function_insert_b62a1 {
template <class T>
struct UnkKeyedArray;
struct UnkReflFunctionData;
}  // namespace refl_function_insert_b62a1

using refl_function_insert_b62a1::UnkKeyedArray;
using refl_function_insert_b62a1::UnkReflFunctionData;

char* fn_71000e7f74(char* p0, char* p1);
void fn_7100097e4c(UnkKeyedArray_71000dc190* self, u32 capacity);
void fn_7100097f80(UnkKeyedArray<UnkReflFunctionData>*, u32);
char* fn_710009a6e0(char* p0, char* p1);
void fn_710009b594(CFunction* self, const CFunction* parent);

// Whether the stored key is the name's; the stored key is loaded first.
static inline bool SameKey(const u64& key, const CStrId& name) {
    return name.data->Key() == key;
}

// The value with this name, or the end.
template <class Fields>
static inline CVariable* FindByName(Fields& fields, const CStrId& name) {
    for (u32 i = 0; i < fields.count; ++i) {
        if (SameKey(fields.keys[i], name))
            return &fields.values[i];
    }
    return fields.End();
}

void fn_7100096884(CClass* self, const CType* parent) {
    Attributes* attrs = TypeAttributes(self);
    fn_71000937a8(attrs, reinterpret_cast<const Attributes*>(
                             fn_710009dd04(reinterpret_cast<char*>(const_cast<CType*>(parent)))));

    CClass* base_class = static_cast<CClass*>(const_cast<CType*>(parent));
    auto& fields = self->m_fields;
    for (CVariable* it = base_class->m_fields.values; it != base_class->m_fields.End(); ++it) {
        CVariable* own = FindByName(fields, it->name);
        if (own != fields.End()) {
            fn_71000e7f74(reinterpret_cast<char*>(own), reinterpret_cast<char*>(it));
        } else {
            u64 key = it->name.data->Key();
            if (fields.count == fields.capacity)
                fn_7100097e4c(reinterpret_cast<UnkKeyedArray_71000dc190*>(&fields), fields.step + fields.count);
            fields.keys[fields.count] = key;
            fn_71000e6fd8(&fields.values[fields.count], it);
            ++fields.count;
            CVariable* added = fields.count ? fields.End() - 1 : fields.values;
            added->inherited = true;
            added->field_0xa9 = false;
        }
    }

    for (CFunction* it = base_class->m_functions.values; it != base_class->m_functions.End(); ++it) {
        auto& functions = self->m_functions;
        CFunction* own = functions.Find(it->GetName());
        if (own != functions.End()) {
            fn_710009b594(own, it);
        } else {
            const CStrId& name = it->GetName();
            if (functions.count == functions.capacity)
                fn_7100097f80(reinterpret_cast<UnkKeyedArray<UnkReflFunctionData>*>(&functions),
                              functions.step + functions.count);
            new (&functions.keys[functions.count]) CStrId(name);
            fn_710009a6e0(reinterpret_cast<char*>(&functions.values[functions.count]), reinterpret_cast<char*>(it));
            ++functions.count;
            CFunction* added = functions.count ? functions.End() - 1 : functions.values;
            added->inherited = true;
            added->field_0xb1 = false;
        }
    }
}
