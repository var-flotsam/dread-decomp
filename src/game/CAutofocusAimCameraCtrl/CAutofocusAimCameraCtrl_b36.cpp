// Functions in the CAutofocusAimCameraCtrl unit (tools/tu_map.py).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "reflected/CAutofocusAimCameraCtrl/CTunableAutofocusAimCameraCtrl.h"
#include "types.h"

using base::reflection::UnkReflValue;
using base::reflection::refl_ArgValue;
using base::reflection::refl_EmptyValue;

// A property setter: writes the f32 argument at +0x70, clamped to [0, 90] (NaN passes the lower bound).
UnkReflValue fn_7100723730(void* data, void* object, base::reflection::FunctionArguments* args) {
    auto* target = static_cast<CAutofocusAimCameraCtrl::CTunableAutofocusAimCameraCtrl*>(
        static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    f32 v = *refl_ArgValue<f32>(args->values);
    f32 clamped = v >= 90.0f ? 90.0f : v;
    f32 r = 0.0f;
    if (!(v <= 0.0f))
        r = clamped;
    target->field_0x70 = r;
    return refl_EmptyValue();
}
