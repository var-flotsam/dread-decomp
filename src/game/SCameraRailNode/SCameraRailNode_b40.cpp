// SCameraRailNode unit (tools/tu_map.py, the name from reflection): a reflected function that passes its u32 first
// argument and its second (null when it has no type) to fn_7100c038b8 on the object at 8 and returns the
// reflected object it gives, by reference, described by its dynamic class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

ReflectedObject* fn_7100c038b8(char* self, u32 index, void* arg);

static inline void* ArgPtr_b40a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_7100c07c58(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    char* target = static_cast<char*>(static_cast<const UnkReflTypedPtr*>(object)->ptr);
    u32 index = *base::reflection::refl_ArgValue<u32>(&a[0]);
    void* p1 = ArgPtr_b40a3(&a[1]);
    ReflectedObject* o = fn_7100c038b8(target, index, p1);
    const CType* type = reinterpret_cast<const CType*>(o->refl_GetDynamicClass());
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    fn_71000a18d4(&r, type, o, true);
    return r;
}
