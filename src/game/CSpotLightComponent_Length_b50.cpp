// CSpotLightComponent unit (tools/tu_map.py, the name from reflection): a reflected getter returning the
// length of the vector at +0x30 of the light reached through the owner's +0x58 object (+0x138, +0x78)
// as a float value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkSceneLight_0x140.h"
#include "reflected/CSegmentLightComponent.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

UnkReflValue CSegmentLightComponent_InvokeGetter_fSegmentLength(void*, char* obj) {
    auto* target = static_cast<CSegmentLightComponent*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    auto* light = reinterpret_cast<UnkSceneLight_0x140*>(target->light);
    const base::math::Vector3& v = light->field_0x138->field_0x78->field_0x30;
    f32 value = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    const base::reflection::CType* type = base::reflection::ValueType<f32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}
