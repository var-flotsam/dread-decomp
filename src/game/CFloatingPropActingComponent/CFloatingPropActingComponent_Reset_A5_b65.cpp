// CFloatingPropActingComponent's unit: writes 0 under the unit's id into the property bag of the
// object the weak handle at +0x40 names (as fn_71007e664c in CFloatingPropActingComponent_b50.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CFloatingPropActingComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"
#include "../../game_s7/PropertyBagS7.h"

struct UnkFloatingProp_A5_b65 {
    u8 pad_0x0[0x40];
    WeakHandle* handle;
};

void fn_71007e662c(UnkFloatingProp_A5_b65* self) {
    auto* target = reinterpret_cast<UnkAnimationComponent*>(self->handle ? self->handle->target : nullptr);
    fn_710033187c(reinterpret_cast<PropertyBag*>(target->field_0x80),
                  *reinterpret_cast<const base::global::CStrId*>(g_unk_717271f800), 0.0f);
}
