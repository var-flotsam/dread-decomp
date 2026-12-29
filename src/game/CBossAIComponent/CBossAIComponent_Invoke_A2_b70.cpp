// CBossAIComponent's unit (the name from reflection): the reflected invoker of fn_71003ae428 with a constant
// true and two bool arguments read from the argument values; returns the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBossAIComponent.h"
#include "types.h"

using base::reflection::refl_ArgValue;
using base::reflection::UnkReflValue;

struct UnkStruct_71003ae428;

UnkReflValue CBossAIComponent_InvokeSetBossCamera(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* values = args->values;
    auto* target = static_cast<UnkStruct_71003ae428*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    bool a = *refl_ArgValue<u8>(&values[0]);
    bool b = *refl_ArgValue<bool>(&values[1]);
    fn_71003ae428(target, true, a, b);
    return base::reflection::refl_EmptyValue();
}
