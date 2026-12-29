// CAimComponent's unit (tools/tu_map.py unit 437): a reflected invoker (src/reflection/CAimComponent.cpp)
// that adds the string id argument (null without a type) to, or removes it from, the key list at +0x6e8
// by the flag argument, as fn_71003448d4 (src/game/CAimComponent/UnkAimKeyListToggle_b43.cpp) does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkAimKeyListOwner.h"
#include "game/UnkGuiRoot.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflValue;
using base::reflection::refl_ArgValue;
using base::reflection::refl_EmptyValue;

UnkReflValue CAimComponent_InvokeForceAimPressed(void* data, void* object, base::reflection::FunctionArguments* args) {
    auto* target = static_cast<UnkAimKeyListOwner*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    UnkReflValue* arg = args->values;
    bool on = *refl_ArgValue<bool>(&arg[0]);
    CStrId* key = arg[1].type ? const_cast<CStrId*>(refl_ArgValue<CStrId>(&arg[1])) : nullptr;
    UnkGuiKeyList* list = &target->list_0x6e8;
    if (on)
        fn_710002fd10(list, key);
    else
        fn_710002ffb4(list, key);
    return refl_EmptyValue();
}
