// CSegmentLightComponent's unit (tools/tu_map.py): reflected colour setters of the light reached through the
// owner's +0x58 object (+0x138, +0x78), each component kept at 0 or more, and a setter forwarding a float
// argument to the +0x20 block of the +0x58 object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkSceneLight_0x140.h"
#include "game/UnkTU290.h"
#include "reflected/CSegmentLightComponent.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector4D;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::reflection::refl_ArgValue;
using base::reflection::refl_EmptyValue;

static inline f32 NonNegative_ovb0036(f32 v) {
    return v <= 0.0f ? 0.0f : v;
}

// Each component of `color` clamped to be non-negative, assigned to the colour `member` of the light.
static inline void SetLightColor_ovb0036(char* self, const CColor4F* color,
                                         CVector4D UnkSceneLightSource::*member) {
    auto* light = reinterpret_cast<UnkSceneLight_0x140*>(reinterpret_cast<CSegmentLightComponent*>(self)->light);
    UnkSceneLightSource* source = light->field_0x138->field_0x78;
    CColor4F c(NonNegative_ovb0036(color->r), NonNegative_ovb0036(color->g), NonNegative_ovb0036(color->b),
               NonNegative_ovb0036(color->a));
    Assign(source->*member, *reinterpret_cast<const CVector4D*>(&c));
}

void fn_71008f44f8(char* self, const CColor4F* color) {
    SetLightColor_ovb0036(self, color, &UnkSceneLightSource::field_0x4c);
}

void fn_71008f4570(char* self, const CColor4F* color) {
    SetLightColor_ovb0036(self, color, &UnkSceneLightSource::field_0x3c);
}

void fn_71008f45e8(char* self, const CColor4F* color) {
    SetLightColor_ovb0036(self, color, &UnkSceneLightSource::field_0x5c);
}

void fn_71008f4660(char* self, const CColor4F* color) {
    SetLightColor_ovb0036(self, color, &UnkSceneLightSource::field_0x6c);
}

UnkReflValue fn_71008f4ed0(void*, char* obj, UnkReflValue* const* args) {
    auto* target = static_cast<CSegmentLightComponent*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    f32 value = *refl_ArgValue<f32>(args[0]);
    fn_710020c9ac(&reinterpret_cast<UnkSceneLight_0x140*>(target->light)->field_0x20, value);
    return refl_EmptyValue();
}
