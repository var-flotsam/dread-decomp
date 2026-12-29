// CCharClassEmmyValveComponent's unit (CEmmyValveComponent): a reflected function's invoker that passes
// its two bool arguments to fn_71007b3db8 (CEmmyValveComponent_Request_A5_b64.cpp) and answers the empty
// status {0, 0, 2, 1}, as fn_71002609ac (src/base/reflection/UnkUnit346/UnkUnit346_ReflSetFlag_b60.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkEmmyValve_A5_b64;
void fn_71007b3db8(UnkEmmyValve_A5_b64* self, bool open, bool set);

static inline void* ArgPtr_A5_b65(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue CEmmyValveComponent_InvokeSetState(void*, char* obj, UnkReflValue* const* args) {
    auto* target = static_cast<UnkEmmyValve_A5_b64*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    UnkReflValue* values = args[0];
    bool open = *static_cast<bool*>(ArgPtr_A5_b65(&values[0]));
    bool set = *static_cast<bool*>(ArgPtr_A5_b65(&values[1]));
    fn_71007b3db8(target, open, set);
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
