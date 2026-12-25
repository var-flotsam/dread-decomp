// base::reflection::CClass's unit (unit 72): adds a member field of type `type` to a class under the hash
// of its name and returns it; a class whose "_EditorOnly" attribute is set marks the new field the same
// way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAliasWord_71000dc190.h"
#include "base/UnkValue_71000dc190.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU83.h"
#include "game/UnkTU85.h"
#include "types.h"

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

// A field under construction: built by fn_71000e6e4c, moved into the class's array, then destroyed.
struct UnkNewField_l097378 {
    alignas(8) u8 storage[sizeof(CVariable)];

    explicit UnkNewField_l097378(const CType* type) { fn_71000e6e4c(Get(), type); }
    ~UnkNewField_l097378() { fn_71000e70c4(reinterpret_cast<UnkRecordB0_b44a1*>(storage)); }
    CVariable* Get() { return reinterpret_cast<CVariable*>(storage); }
};

// The value of `key` if the attributes have one of type T (or derived), else `def`.
template <class T>
static inline const T& GetAttribute(Attributes* attrs, const AttributeKey& key, const T& def) {
    CTypedValue* v = attrs->values.Find(key.name);
    if (v == attrs->values.End()) {
        // Keeps the default in memory: the value is read through the chosen pointer on every path.
        asm("" : : "m"(def));
        return def;
    }
    if (!v->type || !fn_710009d50c(v->type, base::reflection::ValueType<T>()))
        return def;
    if (v->by_reference == 1 || v->type->m_size > 8)
        return *static_cast<const T*>(v->data);
    return *reinterpret_cast<const T*>(v);
}

// CLEANUP(steering): barrier: keeps the "_EditorOnly" default in memory (GetAttribute)
CVariable* fn_7100097378(CClass* cls, const u64& key, const CType* type) {
    auto& fields = cls->m_fields;
    u64 hash = key;
    CVariable* field;
    {
        UnkNewField_l097378 init(type);
        if (fields.count == fields.capacity)
            fn_7100097e4c(reinterpret_cast<UnkKeyedArray_71000dc190*>(&fields), fields.step + fields.count);
        fields.keys[fields.count] = hash;
        fn_7100097d18(&fields.values[fields.count], init.Get());
        ++fields.count;
        field = fields.count ? fields.End() - 1 : fields.values;
    }
    Attributes* attrs = TypeAttributes(cls);
    if (GetAttribute<bool>(attrs, fn_710000d120(), g_unk_7101d5bdd8 != 0))
        field->attrs.Add<bool>(fn_710000d120(), true);
    return field;
}
