// Unit 72 (base::reflection::CClass): a class descriptor's set-up after construction: the type's own
// step (fn_710009ce10), the parent's part (fn_7100096884, only with a parent), the attribute and
// member-field functions (CType+0x70, CClass+0xe0), the two arrays shrunk to fit, then every
// 0xb0-byte record of the array at +0xe8 has its function references resolved against the class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::CType;

struct UnkKeyedB0Array_b51;   // src/base/reflection/CClass/UnkKeyedB0_ShrinkToFit_b51.cpp
void fn_7100096b54(UnkKeyedB0Array_b51* self);
// Resolves a field's accessor indices (src/base/reflection/UnkUnit85/UnkFunctionRefs_Resolve_b52.cpp).
void fn_71000e7e54(base::reflection::CVariable* self, CClass* cls);
void fn_710009ce10(CClass* self);
void fn_7100096884(CClass* self, const CType* parent);
void fn_7100096c80(base::global::CRntSmallDictionary<base::global::CStrId, base::reflection::CFunction>* array);

void fn_71000967ec(CClass* self) {
    fn_710009ce10(self);
    if (const CType* parent = self->m_parent)
        fn_7100096884(self, parent);
    if (self->m_addAttributes)
        self->m_addAttributes(self);
    if (self->m_addFields)
        self->m_addFields(self);
    fn_7100096b54(reinterpret_cast<UnkKeyedB0Array_b51*>(&self->m_fields));
    fn_7100096c80(&self->m_functions);
    base::reflection::CVariable* it = self->m_fields.values;
    for (base::reflection::CVariable* end = it + self->m_fields.count; it != end; ++it)
        fn_71000e7e54(it, self);
}
