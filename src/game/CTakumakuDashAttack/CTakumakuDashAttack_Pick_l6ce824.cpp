// CTakumakuDashAttack's unit (tools/tu_map.py, unit 1075): picks the id the dash plays from the owner's
// Takumaku AI component: by whether its target point lies behind the owner's facing when it has one,
// else by the target's life component, the AI's timer and its char class's two flags. The empty id
// when the owner is not a Takumaku.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CLifeComponent.h"
#include "game/CTakumakuAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAttackOwnerView.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkTakumakuCharClass_l6ce824 {
    u8 pad_0x0[0x644];
    u8 field_0x644;
    u8 field_0x645;
};

// An optional target point (unaligned inside the AI component).
struct __attribute__((packed)) UnkTakumakuTarget_l6ce824 {
    u8 set;
    u8 pad_0x1[2];
    f32 x, y, z;  // 0x3
};

// The Takumaku AI component (CTakumakuAIComponent).
struct UnkTakumakuAI_l6ce824 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x13d4 - 0x18];
    f32 field_0x13d4;
    u8 pad_0x13d8[0x14699 - 0x13d8];
    u8 target_set;  // 0x14699: the start of the target point
    u8 pad_0x1469a[0x14759 - 0x1469a];
    u8 field_0x14759;

    const UnkTakumakuTarget_l6ce824& Target() const {
        return *reinterpret_cast<const UnkTakumakuTarget_l6ce824*>(&target_set);
    }
};
static_assert(__builtin_offsetof(UnkTakumakuAI_l6ce824, field_0x14759) == 0x14759, "layout");

const CStrId* fn_71006d3e3c(UnkTakumakuAI_l6ce824* ai);
struct UnkTakumakuAI_ovb0135;
const CStrId* fn_71006d40d8(UnkTakumakuAI_l6ce824* ai);

template <const base::reflection::CClass* (*Getter)()>
static inline bool IsA(ReflectedObject* obj) {
    return fn_710009d50c(obj->refl_GetDynamicClass(), Getter());
}

inline base::math::CVector3D Position(const UnkActor* actor) {
    return base::math::CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

struct UnkTakumakuDashPick_l6ce824;

const CStrId* fn_71006ce824(UnkTakumakuDashPick_l6ce824* attack) {
    UnkAttackOwnerView* self = reinterpret_cast<UnkAttackOwnerView*>(attack);
    if (!self->owner)
        return &g_empty_str_id;
    UnkActor* target = fn_7100d7c990(self->owner);
    CLifeComponent* life = target ? target->field_0x1c0 : nullptr;
    if (!self->owner)
        return &g_empty_str_id;
    ReflectedObject* ai_obj = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (!ai_obj || !IsA<fn_71006d3ba8>(ai_obj))
        return &g_empty_str_id;
    UnkTakumakuAI_l6ce824* ai = reinterpret_cast<UnkTakumakuAI_l6ce824*>(ai_obj);
    ReflectedObject* cc_obj = ai->char_class;
    if (!cc_obj || !IsA<fn_71006d2174>(cc_obj))
        return &g_empty_str_id;
    UnkTakumakuCharClass_l6ce824* char_class = reinterpret_cast<UnkTakumakuCharClass_l6ce824*>(cc_obj);
    const UnkTakumakuTarget_l6ce824& point = ai->Target();
    if (point.set) {
        UnkActor* owner = self->owner;
        const base::math::Matrix44& placement = *reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38);
        const base::math::CVector3D position{placement.m[3], placement.m[7], placement.m[11]};
        const f32 dx = point.x - position.x;
        const f32 dy = point.y - position.y;
        const f32 dz = point.z - position.z;
        const base::math::Matrix44& m =
            fn_710002614c(&placement);
        const base::math::CVector3D forward{m.m[2], m.m[6], m.m[10]};
        if (!(dx * forward.x + dy * forward.y + dz * forward.z >= 0.0f))
            return fn_71006d40d8(ai);
    } else {
        if (life && fn_7101161088(life))
            return fn_71006d3e3c(ai);
        const f32 timer = ai->field_0x13d4;
        if (timer < 1.5f && timer > -0.001f && char_class->field_0x644)
            return fn_71006d3e3c(ai);
        if (char_class->field_0x645 && !ai->field_0x14759)
            return fn_71006d3e3c(ai);
    }
    return fn_71006d40cc(reinterpret_cast<UnkTakumakuAI_ovb0135*>(ai));
}
