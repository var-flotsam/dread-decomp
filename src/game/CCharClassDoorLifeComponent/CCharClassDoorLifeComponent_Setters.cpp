// In the CCharClassDoorLifeComponent unit: two reflected setters of a colour (base::math::CVector4D),
// at +0x130 (fn_71008b309c) and +0x140 (fn_71008b3184) of the object, assigned through the vector's
// out-of-line assignment fn_710007b518. They return the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "reflected/CCharClassDoorLifeComponent.h"
#include "types.h"

using base::math::CVector4D;
using base::math::UnkVector4D;
using base::reflection::UnkReflValue;

namespace {
template <CVector4D CCharClassDoorLifeComponent::*Member>
inline UnkReflValue SetVector(char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    auto* target =
        static_cast<CCharClassDoorLifeComponent*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    UnkVector4D v(*base::reflection::refl_ArgValue<UnkVector4D>(arg));
    Assign(target->*Member, v);
    return base::reflection::refl_EmptyValue();
}
}  // namespace

UnkReflValue fn_71008b309c(void*, char* obj, UnkReflValue* const* args) {
    return SetVector<&CCharClassDoorLifeComponent::vDefaultLightColor>(obj, args);
}
UnkReflValue fn_71008b3184(void*, char* obj, UnkReflValue* const* args) {
    return SetVector<&CCharClassDoorLifeComponent::vBlockLightColor>(obj, args);
}
