// base::reflection::CCollectionType's unit (tools/tu_map.py): the types a collection type refers to (vtable slot 0x30): the base's (fn_710009d020), then the key and element types.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/CType.h"
#include "types.h"

using base::reflection::CCollectionType;
using base::reflection::CType;

using UnkRefsFn_ovb0137 = void (*)(const CType*, base::global::CRntVector<const CType*>*, bool);

void fn_7100098944(const CCollectionType* self, base::global::CRntVector<const CType*>* out, bool flag) {
    reinterpret_cast<UnkRefsFn_ovb0137>(&CType_AppendParentType)(self, out, flag);
    const CType* key = self->m_key;
    out->PushBack(key);
    const CType* element = self->m_element;
    out->PushBack(element);
}
