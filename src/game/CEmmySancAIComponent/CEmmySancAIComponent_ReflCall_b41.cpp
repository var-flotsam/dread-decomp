// CEmmySancAIComponent unit (tools/tu_map.py, the name from reflection): a reflected function, the same
// code as fn_7100adec94 (CTunableMenuHelperClass), that passes its first two arguments (null when an
// argument has no type) to fn_71004ffc38 on the object at 8 and returns the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

void fn_71004ffc38(char* self, void* a, void* b);

static inline void* ArgPtr_b41a1(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue CEmmySancAIComponent_InvokeStartSancShutterPerceptionModifier(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    char* target = static_cast<char*>(reinterpret_cast<UnkReflTypedPtr*>(obj)->ptr);
    void* p0 = ArgPtr_b41a1(&a[0]);
    void* p1 = ArgPtr_b41a1(&a[1]);
    fn_71004ffc38(target, p0, p1);
    return base::reflection::refl_EmptyValue();
}
