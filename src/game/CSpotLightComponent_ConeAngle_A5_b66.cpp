// CSpotLightComponent's unit: a reflected setter for the cone angle (degrees, kept within (0, 180])
// of the light reached through the owner's +0x58 object (+0x138, +0x78): stores it at +0x84 and the
// cosine of its half (in radians) at +0x8c. Answers the empty status {0, 0, 2, 1}.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkSceneLight_0x140.h"
#include "reflected/CSpotLightComponent.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

static inline void* ArgPtr_A5_b66(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_71008f9e20(void*, char* obj, UnkReflValue* const* args) {
    auto* target = static_cast<CSpotLightComponent*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    f32 value = *static_cast<const f32*>(ArgPtr_A5_b66(&args[0][0]));
    auto* light = reinterpret_cast<UnkSceneLight_0x140*>(target->light);
    UnkSceneLightSource* source = light->field_0x138->field_0x78;
    f32 angle = value <= 0.0f ? 0.0f : (value > 180.0f ? 180.0f : value);
    source->field_0x84 = angle;
    source->field_0x8c = cosf((f32)((angle * 0.5f) * 3.141592653589793 / 180.0));
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}

// The same for the second cone (+0x88, cosine at +0x90), which also flags the light dirty (+0x1b8).
UnkReflValue fn_71008f9f50(void*, char* obj, UnkReflValue* const* args) {
    auto* target = static_cast<CSpotLightComponent*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    f32 value = *static_cast<const f32*>(ArgPtr_A5_b66(&args[0][0]));
    auto* light = reinterpret_cast<UnkSceneLight_0x140*>(target->light);
    UnkSceneLightSource* source = light->field_0x138->field_0x78;
    f32 angle = value <= 0.0f ? 0.0f : (value > 180.0f ? 180.0f : value);
    source->field_0x88 = angle;
    source->field_0x90 = cosf((f32)((angle * 0.5f) * 3.141592653589793 / 180.0));
    source->field_0x1b8 = true;
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
