// Unit 1529 (CEmmySpawnPointComponent hint): the invoker of a reflected function that appends a string id,
// read from its argument, to the component's names, and returns an empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkCloneRecords.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/CTypedValue.h"
#include "base/reflection/ReflectedAttributes.h"
#include "types.h"

using base::reflection::CTypedValue;

struct UnkNamesOwner_la199a0 {
    u8 pad_0x0[0x3b8];
    base::UnkStrIdVec names;
};

struct UnkNamesHolder_la199a0 {
    u8 pad_0x0[8];
    UnkNamesOwner_la199a0* owner;
};

// The id is held in place when its type fits in 8 bytes, unless the value is held by reference.
static const base::global::CStrId* GetId(const CTypedValue* value) {
    if (!value->type)
        return nullptr;
    if (value->by_reference == 1 || value->type->m_size >= 9)
        return static_cast<const base::global::CStrId*>(value->data);
    return reinterpret_cast<const base::global::CStrId*>(value);
}

CTypedValue fn_7100a199a0(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkNamesOwner_la199a0* owner = static_cast<UnkNamesHolder_la199a0*>(object)->owner;
    const CTypedValue* value = args->values;
    owner->names.PushBack(*GetId(value));
    CTypedValue result;
    result.data = nullptr;
    result.type = nullptr;
    result.alloc_flags = 2;
    result.by_reference = 1;
    return result;
}
