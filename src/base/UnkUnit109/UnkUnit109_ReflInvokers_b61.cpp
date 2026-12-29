// Unit 109 (tools/tu_map.py, no name hint): reflected functions' invokers. fn_710012580c passes its
// two arguments (a u32 and a bool) with the object at +8 to fn_7100124170 and returns the value
// it answers by reference, described by the type at g_unk_7108b6d8f0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;


void* fn_7100124170(void* self, u32 value, bool flag);

static inline void* ArgPtr_b61(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_710012580c(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    void* self = static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr;
    u32 value = *static_cast<const u32*>(ArgPtr_b61(&a[0]));
    bool flag = *static_cast<const bool*>(ArgPtr_b61(&a[1]));
    void* result = fn_7100124170(self, value, flag);
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    fn_71000a18d4(&r, &g_type_base_spatial_CPolygon2D, result, true);
    return r;
}
