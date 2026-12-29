// CSegmentLightComponent's unit: a reflected setter for the length of the vector at +0x30 of the light reached
// through the owner's +0x58 object (+0x138, +0x78): the unit direction (divided by its length plus 0.0001, as the
// getter fn_71008f49e4 in CSegmentLightComponent_Direction_A5_b66.cpp) times the argument; it marks the light dirty
// (+0x1b8) and updates the +0x138 object (fn_71001bdc3c). Answers the empty status {0, 0, 2, 1}.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkSceneLight_0x140.h"
#include "game/UnkTU251.h"
#include "reflected/CSegmentLightComponent.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

static inline void* ArgPtr_A5_b67(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_71008f4cb8(void*, char* obj, UnkReflValue* const* args) {
    auto* target = static_cast<CSegmentLightComponent*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    f32 length = *static_cast<const f32*>(ArgPtr_A5_b67(&args[0][0]));
    auto* light = reinterpret_cast<UnkSceneLight_0x140*>(target->light);
    const base::math::Vector3& v = light->field_0x138->field_0x78->field_0x30;
    f32 inv = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    f32 x = v.x * inv;
    f32 y = v.y * inv;
    f32 z = v.z * inv;
    UnkSceneLightHolder* holder = light->field_0x138;
    UnkSceneLightSource* source = holder->field_0x78;
    source->field_0x30.x = length * x;
    source->field_0x30.y = length * y;
    source->field_0x30.z = length * z;
    source->field_0x1b8 = true;
    fn_71001bdc3c(holder);
    return base::reflection::refl_EmptyValue();
}
