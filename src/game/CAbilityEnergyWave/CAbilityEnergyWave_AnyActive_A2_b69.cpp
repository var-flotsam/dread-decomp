// CAbilityEnergyWave's unit (the name from reflection): a reflected getter (the first parameter is unused) that
// answers, as a bool value, whether any ability of the object's list (+0x40, count +0x48) has a state (CAbility's,
// state 7 deferring to the ability at +0x20) of 2 or more.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityLayout.h"
#include "types.h"

using base::reflection::UnkReflValue;

// Whether any ability's state is 2 or more.
static inline bool AnyActive(const CAbilityComponent* self) {
    for (CAbility** it = self->begin(); it != self->end(); ++it)
        if ((u32)(*it)->State() >= 2)
            return true;
    return false;
}

UnkReflValue fn_7100302aa4(void*, char* obj) {
    CAbilityComponent* owner =
        static_cast<CAbilityComponent*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    bool value = AnyActive(owner);
    const base::reflection::CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}
