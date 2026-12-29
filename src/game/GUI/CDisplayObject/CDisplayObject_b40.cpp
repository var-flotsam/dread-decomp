// GUI::CDisplayObject unit (tools/tu_map.py, the name from reflection): a reflected function that
// passes its float and bool arguments to the virtual at 0x70 of the object at 8 and returns the empty
// value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

UnkReflValue CDisplayObject_InvokeSetSortKeyOverride(void*, char* obj, UnkReflValue* const* args) {
    char* target = static_cast<char*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    void** vtable = *reinterpret_cast<void***>(target);
    auto fn = reinterpret_cast<void (*)(char*, f32, bool)>(vtable[0x70 / 8]);
    UnkReflValue* a = args[0];
    fn(target, *base::reflection::refl_ArgValue<f32>(&a[0]), *base::reflection::refl_ArgValue<bool>(&a[1]));
    return base::reflection::refl_EmptyValue();
}
