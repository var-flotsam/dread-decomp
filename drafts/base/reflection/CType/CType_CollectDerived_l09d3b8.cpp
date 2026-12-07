// base::reflection::CType's unit: collects the types derived from a type, then theirs in turn.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/reflection/CType.h"
#include "types.h"

using base::reflection::CType;

void fn_710009d3b8(const CType* type, base::global::CRntVector<const CType*>* out) {
    u32 n = type->m_derivedTypes.count;
    for (u32 i = 0; i < n; i++) {
        CType* const* derived = type->m_derivedTypes.data;
        out->PushBack(derived[i]);
    }
    n = type->m_derivedTypes.count;
    for (u32 i = 0; i < n; i++)
        fn_710009d3b8(type->m_derivedTypes.data[i], out);
}
