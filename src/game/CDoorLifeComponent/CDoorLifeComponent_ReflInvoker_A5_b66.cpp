// CDoorLifeComponent's unit: the reflected invoker of the open/close setter (as fn_71008d51e4,
// CDoorLifeComponent_Set_A5_b65.cpp): two bool arguments, the empty status {0, 0, 2, 1} as in
// CEmmyValveComponent_ReflInvoker_A5_b65.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU1376.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkDoorLife_b44a2;

static inline void* ArgPtr_A5_b66(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_71008dc890(void*, char* obj, UnkReflValue* const* args) {
    UnkDoorLife_b44a2* target = static_cast<UnkDoorLife_b44a2*>(reinterpret_cast<UnkReflTypedPtr*>(obj)->ptr);
    UnkReflValue* values = args[0];
    bool open = *static_cast<bool*>(ArgPtr_A5_b66(&values[0]));
    u8 quiet = *static_cast<u8*>(ArgPtr_A5_b66(&values[1]));  // read as a byte, not a bool
    if (open)
        OpenDoorUnlessOpen(target);
    else
        fn_71008d498c(target, !quiet, 1, 1);
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
