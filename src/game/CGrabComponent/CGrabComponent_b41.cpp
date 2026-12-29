// CGrabComponent unit (tools/tu_map.py, the name from reflection): a reflected getter of whether
// either of the component's two links (+0xc8, +0xd0) holds a target (its +0x10), as a reflected
// bool.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkGrabLink_b41a3 {
    u8 pad_0x0[0x10];
    void* target;
};

UnkReflValue CGrabComponent_InvokeGetter_bIsInGrab(void*, char* obj) {
    char* self = static_cast<char*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    UnkGrabLink_b41a3* a = *reinterpret_cast<UnkGrabLink_b41a3**>(self + 0xc8);
    bool held;
    if (a && a->target) {
        held = true;
    } else {
        UnkGrabLink_b41a3* b = *reinterpret_cast<UnkGrabLink_b41a3**>(self + 0xd0);
        held = b && b->target;
    }
    const base::reflection::CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &held, false);
    return r;
}
