// base::reflection::CType's unit: appends the types derived directly from a type, then those of each
// of them in turn.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/CType.h"
#include "types.h"

using base::reflection::CType;

void fn_710009d3b8(const CType* type, base::global::CRntVector<CType*>* out) {
    s32 n = type->m_derivedTypes.count;
    for (s32 i = 0; i < n; i++)
        out->PushBack(type->m_derivedTypes.data[i]);
    if (type->m_derivedTypes.count != 0) {
        for (const CType* derived : type->m_derivedTypes)
            fn_710009d3b8(derived, out);
    }
}
