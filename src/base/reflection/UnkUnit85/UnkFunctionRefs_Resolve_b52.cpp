// Unit 85 of tools/tu_map.py: resolves a member field's two accessors (CVariable::getter and ::setter) that still
// hold a function's index (the u64 type, fn_7100010e58) into a pointer to that function of the class
// (CClass::m_functions; null for index -1), re-typed as `const CFunction*` (fn_710009ba1c): the old value
// destroyed, the new one copy-constructed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::InlineValue;

const CType* fn_710009ba1c();  // the type getter of `const CFunction*`

static inline void Resolve(InlineValue* slot, CClass* cls) {
    if (slot->type != fn_7100010e58())
        return;
    s64 index = slot->storage;
    base::reflection::CFunction* fn = index != -1 ? &cls->m_functions.values[(u32)index] : nullptr;
    const CType* type = fn_710009ba1c();
    if (slot->type) {
        slot->type->m_destroy(slot);
        slot->type = nullptr;
    }
    if (type->m_copyConstruct) {
        // The constructor is reloaded after this store.
        slot->type = type;
        type->m_copyConstruct(slot, &fn);
    }
}

void fn_71000e7e54(CVariable* self, CClass* cls) {
    Resolve(&self->getter, cls);
    Resolve(&self->setter, cls);
}
