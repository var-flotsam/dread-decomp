// CCutsceneComponent's unit: a reflected function's invoker (set up in src/reflection/function_inits_01.cpp)
// that passes its argument to fn_7101068f7c on the object at +0x200 of the target (when there is one)
// and answers the empty status {0, 0, 2, 1}, as fn_71002609ac
// (src/base/reflection/UnkUnit346/UnkUnit346_ReflSetFlag_b60.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkCutsceneTarget_A5_b65 {
    u8 pad_0x0[0x200];
    void* field_0x200;
};

void fn_7101068f7c(void* object, void* arg);

static inline void* ArgPtr_A5_b65(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_71007ad7a0(void*, char* obj, UnkReflValue* const* args) {
    UnkCutsceneTarget_A5_b65* target =
        static_cast<UnkCutsceneTarget_A5_b65*>(reinterpret_cast<UnkReflTypedPtr*>(obj)->ptr);
    void* arg = ArgPtr_A5_b65(args[0]);
    if (target->field_0x200)
        fn_7101068f7c(target->field_0x200, arg);
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
