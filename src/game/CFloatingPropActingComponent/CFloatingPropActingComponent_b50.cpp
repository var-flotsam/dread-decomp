// CFloatingPropActingComponent unit. fn_71007e664c: after the base update (fn_71010c424c), while
// the curve at +0x48 is running (+0x54 not 0) it is advanced by `dt` (fn_71000763c0); the value is
// kept at +0x98 and written into the property bag (+0x80) of the object the weak handle at +0x40
// names, under the unit's id (g_unk_717271f800).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTimedCurve.h"
#include "game/CComponent.h"
#include "game/CFloatingPropActingComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CFloatingPropActingComponent.h"
#include "types.h"
#include "../../game_s7/PropertyBagS7.h"

struct UnkParent;

struct UnkFloatingProp_b50 {
    u8 pad_0x0[0x40];
    WeakHandle* handle;  // 0x40
    UnkTimedCurve curve;    // 0x48
};

void fn_71007e664c(UnkFloatingProp_b50* self, f32 dt) {
    fn_71010c424c(reinterpret_cast<UnkParent*>(self));
    if (self->curve.delta != 0.0f) {
        f32 value = fn_71000763c0(dt, &self->curve);
        reinterpret_cast<CFloatingPropActingComponent*>(self)->water_movement = value;
        auto* target = reinterpret_cast<UnkAnimationComponent*>(self->handle ? self->handle->target : nullptr);
        fn_710033187c(reinterpret_cast<PropertyBag*>(target->field_0x80),
                      *reinterpret_cast<const base::global::CStrId*>(g_unk_717271f800), value);
    }
}
