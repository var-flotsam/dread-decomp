// CAbilityEnergyWave's unit (the name from reflection): the reflected invoker of fn_71002fda50 (two bool
// arguments, read from the argument values; the first parameter is unused); returns the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "types.h"

using base::reflection::refl_ArgValue;
using base::reflection::UnkReflValue;


UnkReflValue fn_7100302eb0(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* values = args->values;
    CAbilityComponent* target =
        static_cast<CAbilityComponent*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    bool all = *refl_ArgValue<u8>(&values[0]);
    bool force_off = *refl_ArgValue<bool>(&values[1]);
    fn_71002fda50(target, all, force_off);
    return base::reflection::refl_EmptyValue();
}
