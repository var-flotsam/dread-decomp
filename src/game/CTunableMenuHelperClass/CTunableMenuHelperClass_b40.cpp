// CTunableMenuHelperClass unit (tools/tu_map.py, the name from reflection): a reflected function
// that passes its first two arguments (null when an argument has no type) to fn_7100addddc on the
// object at 8 and returns the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

void CTunableMenuHelperClass_SetIdPairAndFlag(char* self, void* a, void* b);

static inline void* ArgPtr_b40a3(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue CTunableMenuHelperClass_InvokeSetInfo(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    char* target = static_cast<char*>(static_cast<const UnkReflTypedPtr*>(object)->ptr);
    void* p0 = ArgPtr_b40a3(&a[0]);
    void* p1 = ArgPtr_b40a3(&a[1]);
    CTunableMenuHelperClass_SetIdPairAndFlag(target, p0, p1);
    return base::reflection::refl_EmptyValue();
}
