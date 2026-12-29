// CAIComponent unit (tools/tu_map.py, the name from reflection): a reflected function that passes its first two
// arguments (null when an argument has no type; inline, or behind a pointer for values over 8 bytes or
// kind 1) to fn_710110a82c on the object at 8 and returns the int 0 as a reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::reflection::UnkReflValue;


static inline void* ArgPtr_b40a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_7101115b5c(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    char* target = static_cast<char*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    void* p0 = ArgPtr_b40a3(&a[0]);
    void* p1 = ArgPtr_b40a3(&a[1]);
    fn_710110a82c(target, p0, p1);
    s32 v = 0;
    const base::reflection::CType* type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &v, false);
    return r;
}
