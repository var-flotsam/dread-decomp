// base::core::CBaseObject's unit (unit 29 of tools/tu_map.py): slot 3 of the object's virtual table
// (CBaseObject::ApplyDefaultValues), which constructors call directly right after construction. It runs
// fn_71000e7b5c over each of the object's class's 0xb0-byte field entries (its array at +0xe8), with the
// class and the object as the context: a field with a "DefaultValue" attribute is set from it, and a
// field of a class type is entered (src/base/reflection/UnkReflFieldWalk.cpp). The name is inferred
// from that. The callers name the object UnkNode.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkClassEntry.h"
#include "base/UnkClassEntryContext.h"
#include "base/core/CBaseObject.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkTU85.h"
#include "reflected/base/core/CBaseObject.h"
#include "types.h"

using base::reflection::CClass;

struct UnkNode;

void CBaseObject_ApplyDefaultValues(UnkNode* node) {
    auto* self = reinterpret_cast<base::core::CBaseObject*>(node);
    const CClass* cls = self->refl_GetDynamicClass();
    UnkClassEntryContext context;
    context.cls = self->refl_GetDynamicClass();
    context.object = node;
    const auto& entries = cls->m_fields;
    if (entries.count != 0) {
        base::reflection::CVariable* entry = entries.values;
        for (base::reflection::CVariable* end = entry + entries.count; entry != end; ++entry)
            fn_71000e7b5c(reinterpret_cast<UnkClassEntry*>(entry), &context);
    }
}
