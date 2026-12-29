// CBlackboard unit (tools/tu_map.py, the name from reflection): the reflected CreateSection(sKey)
// (game/CBlackboard.h): builds a section under the string-id argument as fn_71010472e0 does, without
// looking for an existing one first, adds it through vf_0x28 and returns it as a reflected
// CBlackboard::CSection pointer (fn_7101045d7c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflValue;

UnkReflValue fn_7101049fe0(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    auto* self = static_cast<CBlackboard*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    const CStrId* key;
    if (!a->type)
        key = nullptr;
    else if (a->by_reference == 1 || a->type->m_size > 8)
        key = static_cast<const CStrId*>(a->data);
    else
        key = reinterpret_cast<const CStrId*>(a);
    CBlackboard::CSection* section = static_cast<CBlackboard::CSection*>(AllocateObject(sizeof(CBlackboard::CSection), 0x15));
    new (&section->key) CStrId(*key);
    section->data.reserve = 200;
    section->blackboard = self;
    section->field_0x10 = nullptr;
    section->data.properties.values = nullptr;
    section->data.properties.ids = nullptr;
    section->data.properties.count = 0;
    section->data.properties.capacity = 0;
    section->data.properties.step = 10;
    section->data.properties.flags = 0x15;
    section->data.properties.allocator = GetDefaultAllocator();
    fn_7100093dd0(&section->data.properties, 200);
    section->data.flags = 0x15;
    section->data.field_0x38 = false;
    self->vf_0x28(*key, section);
    CBlackboard::CSection* result = section;
    const base::reflection::CType* type = fn_7101045d7c();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &result, false);
    return r;
}
