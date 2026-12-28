// CCharClassPersistenceComponent's unit (tools/tu_map.py): reflected setters (the invokers of
// fn_71009c932c and its neighbours in src/reflection/function_inits_02.cpp) that copy a
// CGameBBPropID from the first argument into the object at +0x60, +0x70 or +0x80, and return
// an empty value (refl_SetFieldValue's shape, with CStrId's copy-assignment).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGameBlackboard.h"
#include "reflected/CCharClassPersistenceComponent.h"

template <CGameBBPropID CCharClassPersistenceComponent::*Member>
base::reflection::UnkReflValue SetFieldStrIdPair_b59(void*, char* obj, base::reflection::UnkReflValue* const* args) {
    auto* target =
        static_cast<CCharClassPersistenceComponent*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    base::reflection::UnkReflValue* arg = args[0];
    const CGameBBPropID* value = base::reflection::refl_ArgValue<CGameBBPropID>(arg);
    target->*Member = *value;
    return base::reflection::refl_EmptyValue();
}

base::reflection::UnkReflValue fn_71009c9c14(void* self, char* obj, base::reflection::UnkReflValue* const* args) {
    return SetFieldStrIdPair_b59<&CCharClassPersistenceComponent::sBoolProperty>(self, obj, args);
}

base::reflection::UnkReflValue fn_71009c9d00(void* self, char* obj, base::reflection::UnkReflValue* const* args) {
    return SetFieldStrIdPair_b59<&CCharClassPersistenceComponent::sIntProperty>(self, obj, args);
}

base::reflection::UnkReflValue fn_71009c9dec(void* self, char* obj, base::reflection::UnkReflValue* const* args) {
    return SetFieldStrIdPair_b59<&CCharClassPersistenceComponent::sFloatProperty>(self, obj, args);
}
