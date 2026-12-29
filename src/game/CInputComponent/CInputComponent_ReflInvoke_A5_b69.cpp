// CInputComponent's unit (tools/tu_map.py unit 1326): a reflected function's invoker (fn_710087412c) for the input
// request of src/game/CInputComponent/CInputComponent.cpp (fn_7100872460, inlined): arguments `enable`, `reset`
// and a pointer, with the object at +8; answers the empty status {0, 0, 2, 1}.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CInputComponent.h"
#include "game/UnkInputComponent.h"
#include "game/UnkTU1325.h"
#include "types.h"

using base::reflection::UnkReflValue;

static inline void* ArgPtr_A5_b69(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

static inline void* ArgPtrOrNull_A5_b69(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    return ArgPtr_A5_b69(arg);
}

static inline void Request_A5_b69(UnkInputComponent* self, bool enable, bool reset,
                                  void* arg) {
    if (reset)
        fn_7100872268(self);
    if (enable)
        fn_710086f870(self->field_0xad0, arg);
    else
        fn_7100870150(self->field_0xad0, arg);
}

UnkReflValue CInputComponent_InvokeIgnoreInput(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    UnkInputComponent* self =
        static_cast<UnkInputComponent*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    bool enable = *static_cast<const bool*>(ArgPtr_A5_b69(&a[0]));
    bool reset = *static_cast<const bool*>(ArgPtr_A5_b69(&a[1]));
    Request_A5_b69(self, enable, reset, ArgPtrOrNull_A5_b69(&a[2]));
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
