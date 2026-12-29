// CSegmentLightComponent's unit: a reflected getter returning the unit direction of the vector at
// +0x30 of the light reached through the owner's +0x58 object (+0x138, +0x78), as a 3D vector value
// (divided by its length plus 0.0001). As fn_71008f4c34 (CSpotLightComponent_Length_b50.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkSceneLight_0x140.h"
#include "reflected/CSegmentLightComponent.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

UnkReflValue CSegmentLightComponent_InvokeGetter_vDir(void*, char* obj) {
    auto* target = static_cast<CSegmentLightComponent*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    auto* light = reinterpret_cast<UnkSceneLight_0x140*>(target->light);
    const base::math::Vector3& v = light->field_0x138->field_0x78->field_0x30;
    f32 inv = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    f32 x = v.x * inv;
    f32 y = v.y * inv;
    f32 z = v.z * inv;
    CVector3D value;
    value.x = x;
    value.y = y;
    value.z = z;
    const base::reflection::CType* type = base::reflection::ValueType<CVector3D>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}
