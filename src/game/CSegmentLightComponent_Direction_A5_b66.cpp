// CSegmentLightComponent's unit: a reflected getter returning the unit direction of the vector at
// +0x30 of the light reached through the owner's +0x58 object (+0x138, +0x78), as a 3D vector value
// (divided by its length plus 0.0001). As fn_71008f4c34 (CSpotLightComponent_Length_b50.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "reflected/CSegmentLightComponent.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

UnkReflValue CSegmentLightComponent_InvokeGetter_vDir(void*, char* obj) {
    auto* target = static_cast<CSegmentLightComponent*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    char* a = reinterpret_cast<char*>(target->light);
    char* b = *reinterpret_cast<char**>(a + 0x138);
    const f32* v = reinterpret_cast<const f32*>(*reinterpret_cast<char**>(b + 0x78) + 0x30);
    f32 inv = 1.0f / (sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]) + 0.0001f);
    f32 x = v[0] * inv;
    f32 y = v[1] * inv;
    f32 z = v[2] * inv;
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
