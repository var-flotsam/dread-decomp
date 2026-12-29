// In the CCharClassAIComponent unit: a reflected setter of the float at +0x23c of the object,
// clamped from below at 0 (a NaN is kept). It returns the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "reflected/CCharClassAIComponent.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

UnkReflValue fn_7100416508(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* arg = args[0];
    auto* target = static_cast<CCharClassAIComponent*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    f32 value = *base::reflection::refl_ArgValue<f32>(arg);
    target->fVisitedNavMeshEdgesDistance = value < 0.0f ? 0.0f : value;
    return base::reflection::refl_EmptyValue();
}
