// CCharClassBaseTriggerComponent unit (tools/tu_map.py, the name from reflection): a reflected function
// that passes its bool first argument and its second (null when it has no type) to fn_7100030128 on the
// member at +0xa10 of the object at 8 and returns the empty value; a copy of fn_7100f0f428
// (src/game/CPlayerInfo/CPlayerInfo_b40.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU39.h"
#include "reflected/CBaseTriggerComponent.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

static inline void* ArgPtr_b43a2(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue CBaseTriggerComponent_InvokeDisableLogic(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    auto* target = static_cast<CBaseTriggerComponent*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    bool flag = *base::reflection::refl_ArgValue<bool>(&a[0]);
    void* p1 = ArgPtr_b43a2(&a[1]);
    fn_7100030128(reinterpret_cast<char*>(&target->disable_holds), flag, p1);
    return base::reflection::refl_EmptyValue();
}
