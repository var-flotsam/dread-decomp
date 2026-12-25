// Unit 72 (base::reflection::CClass): adds a member field of type `type` to a class under the hash of
// its name and returns it; a class whose "_EditorOnly" attribute is set marks the new field the same
// way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAliasWord_71000dc190.h"
#include "base/UnkValue_71000dc190.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CTypedValue.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU83.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::AttributeKey;
using base::reflection::Attributes;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::CTypedValue;
using base::reflection::CVariable;

using UnkKeyedArray_71000dc190 = base::global::CRntSmallDictionary<UnkAliasWord_71000dc190, UnkValue_71000dc190>;
struct UnkRecordB0_b44a1;

void fn_71000e6e4c(CVariable* self, const CType* type);
void fn_7100097d18(void* self, void* other);
void fn_7100097e4c(UnkKeyedArray_71000dc190* self, u32 capacity);

namespace refl_add_field {

// The attribute value under `key`'s name, or the end of the values (a 64-bit index).
inline CTypedValue* FindValue(Attributes* attrs, const AttributeKey& key) {
    auto& values = attrs->values;
    for (u64 i = 0; i < values.count; ++i)
        if (values.keys[i].data == key.name.data)
            return &values.values[i];
    return values.End();
}

// The bool under `key`, or `def` when there is none or it is not a bool.
inline const bool& GetBool(Attributes* attrs, const AttributeKey& key, const bool& def) {
    const bool* result = &def;
    CTypedValue* v = FindValue(attrs, key);
    if (v != attrs->values.End() && v->type && fn_710009d50c(v->type, base::reflection::ValueType<bool>())) {
        if (v->by_reference == 1 || v->type->m_size > 8)
            result = static_cast<const bool*>(v->data);
        else
            result = reinterpret_cast<const bool*>(v);
    }
    return *result;
}

}  // namespace refl_add_field

using namespace refl_add_field;

CVariable* fn_7100097378(CClass* cls, const u64& key, const CType* type) {
    auto& fields = cls->m_fields;
    u64 hash = key;
    CVariable* field;
    {
        alignas(8) u8 storage[sizeof(CVariable)];
        CVariable* init = reinterpret_cast<CVariable*>(storage);
        fn_71000e6e4c(init, type);
        if (fields.count == fields.capacity)
            fn_7100097e4c(reinterpret_cast<UnkKeyedArray_71000dc190*>(&fields), fields.step + fields.count);
        fields.keys[fields.count] = hash;
        fn_7100097d18(&fields.values[fields.count], init);
        ++fields.count;
        field = fields.count ? fields.End() - 1 : fields.values;
        fn_71000e70c4(reinterpret_cast<UnkRecordB0_b44a1*>(init));
    }
    Attributes* attrs = TypeAttributes(cls);
    if (GetBool(attrs, fn_710000d120(), g_unk_7101d5bdd8 != 0))
        field->attrs.Add<bool>(fn_710000d120(), true);
    return field;
}
