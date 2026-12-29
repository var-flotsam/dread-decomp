// CPickableItemComponent's unit (1493): reflected functions' invokers that pass their two arguments (as
// pointers) to a virtual of the object at +8 (slots 0x198 and 0x1a0) and return the int it answers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

static inline void* ArgPtr_A6_b63(UnkReflValue* arg, const CType* type) {
    if (!type)
        return nullptr;
    if (arg->by_reference == 1 || type->m_size > 8)
        return arg->data;
    return arg;
}

template <u32 Slot>
static inline UnkReflValue InvokeInt2_A6_b63(char* obj, UnkReflValue* const* args) {
    typedef s32 (*Fn)(void*, void*, void*);
    void* self = reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr;
    void** vtable = *reinterpret_cast<void***>(self);
    asm("" ::: "memory");  // the object and its vtable are read before the arguments
    UnkReflValue* a = args[0];
    const CType* first_type = a[0].type;
    // the function pointer is loaded from the vtable after the first argument's type, not before
    asm("" ::: "memory");
    Fn fn = reinterpret_cast<Fn>(vtable[Slot / 8]);
    void* first = ArgPtr_A6_b63(&a[0], first_type);
    void* second = ArgPtr_A6_b63(&a[1], a[1].type);
    s32 result = fn(self, first, second);
    const CType* int_type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, int_type, &result, false);
    return r;
}

UnkReflValue fn_71009d413c(void*, char* obj, UnkReflValue* const* args) {
    return InvokeInt2_A6_b63<0x198>(obj, args);
}

UnkReflValue fn_71009d4204(void*, char* obj, UnkReflValue* const* args) {
    return InvokeInt2_A6_b63<0x1a0>(obj, args);
}
