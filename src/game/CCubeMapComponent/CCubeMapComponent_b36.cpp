// Functions in the CCubeMapComponent unit (tools/tu_map.py).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU273.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::refl_ArgValue;
using base::reflection::refl_EmptyValue;

struct UnkCubeMapArg;

struct UnkCubeMapTarget {
    u8 pad_0x0[0x50];
    char* field_0x50;
    u8 pad_0x58[0x8];
    char* field_0x60;
};

// A property setter: passes the argument (null when it has no type) to the members at +0x18 of
// both objects at +0x50 and +0x60.
UnkReflValue fn_71007a0804(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    UnkCubeMapTarget* target = static_cast<UnkCubeMapTarget*>(reinterpret_cast<UnkReflTypedPtr*>(obj)->ptr);
    const UnkCubeMapArg* value = arg->type ? refl_ArgValue<UnkCubeMapArg>(arg) : nullptr;
    fn_71001f3964(target->field_0x50 + 0x18, value);
    fn_71001f3964(target->field_0x60 + 0x18, value);
    return refl_EmptyValue();
}

// A property setter: passes the flag argument to the members at +0x18 of both objects at +0x50 and
// +0x60.
UnkReflValue fn_71007a0c2c(void*, char* obj, UnkReflValue* const* args) {
    UnkCubeMapTarget* target = static_cast<UnkCubeMapTarget*>(reinterpret_cast<UnkReflTypedPtr*>(obj)->ptr);
    bool value = *refl_ArgValue<bool>(args[0]);
    fn_71001f3e88(target->field_0x50 + 0x18, value);
    fn_71001f3e88(target->field_0x60 + 0x18, value);
    return refl_EmptyValue();
}
