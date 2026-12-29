// CCharClassBaseTriggerComponent's and CTriggerComponent's units: one reflected invoker each with the same code.
// It stores in its second argument (a value: in place when it already holds a compatible type, else reset and
// rebuilt) whether a string id of the object at +8 is set (+0x9b0 and +0x1e8), and returns the int 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

static inline void* ArgPtr_A6t_b63(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

template <u32 Offset>
static inline UnkReflValue HasStrId_A6t_b63(char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    char* self = static_cast<char*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    UnkReflValue* out = static_cast<UnkReflValue*>(ArgPtr_A6t_b63(&a[1]));
    bool value = *reinterpret_cast<base::global::StringPoolEntry**>(self + Offset) != &g_string_pool->empty;
    const CType* t = base::reflection::ValueType<bool>();
    const CType* cur = out->type;
    if (cur && out->by_reference == 0 &&
        (cur == t ? t->m_copyAssign != nullptr
                  : fn_710009d52c(t, cur))) {
        fn_71000a1cc8(out, t, &value);
    } else {
        fn_71000a1c60(out);
        fn_71000a18d4(out, t, &value, false);
    }
    s32 result = 1;
    const CType* int_type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, int_type, &result, false);
    return r;
}

UnkReflValue fn_7100a4942c(void*, char* obj, UnkReflValue* const* args) {
    return HasStrId_A6t_b63<0x9b0>(obj, args);
}

UnkReflValue fn_7100a6452c(void*, char* obj, UnkReflValue* const* args) {
    return HasStrId_A6t_b63<0x1e8>(obj, args);
}
