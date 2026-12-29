// CPowerUpLifeComponent's unit: a reflected function's invoker, the shape of
// ../CUsableComponent/CUsableComponent_ReflInvokers_A6_b63.cpp (copy of fn_7100aa4108, slot 0x1f0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

static inline void* ArgPtr_A5p_b64(UnkReflValue* arg, const CType* type) {
    if (!type)
        return nullptr;
    if (arg->by_reference == 1 || type->m_size > 8)
        return arg->data;
    return arg;
}

template <u32 Slot>
static inline UnkReflValue InvokeInt2_A5p_b64(char* obj, UnkReflValue* const* args) {
    typedef s32 (*Fn)(void*, void*, void*);
    void* self = reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr;
    void** vtable = *reinterpret_cast<void***>(self);
    asm("" ::: "memory");  // the object and its vtable are read before the arguments
    UnkReflValue* a = args[0];
    const CType* first_type = a[0].type;
    // the function pointer is loaded from the vtable after the first argument's type, not before
    asm("" ::: "memory");
    Fn fn = reinterpret_cast<Fn>(vtable[Slot / 8]);
    void* first = ArgPtr_A5p_b64(&a[0], first_type);
    void* second = ArgPtr_A5p_b64(&a[1], a[1].type);
    s32 result = fn(self, first, second);
    const CType* int_type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, int_type, &result, false);
    return r;
}

UnkReflValue fn_71008e54f0(void*, char* obj, UnkReflValue* const* args) {
    return InvokeInt2_A5p_b64<0x1f0>(obj, args);
}
