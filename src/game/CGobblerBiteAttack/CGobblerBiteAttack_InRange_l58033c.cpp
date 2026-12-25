// CGobblerBiteAttack's unit: whether the actor's target (fn_7100d7c990) is within bite range on x,
// the range being the CCharClassGobblerAIComponent's +0x618 (400 without one), unless both stand at
// the origin.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkGobblerCharClass_l58033c : ReflectedObject {
    u8 pad_0x8[0x610];
    f32 field_0x618;  // bite range
};

struct UnkGobblerAI_l58033c : ReflectedObject {
    u8 pad_0x8[0x8];
    UnkGobblerCharClass_l58033c* charClass;  // +0x10
};

struct UnkGobblerBiteAttack_b46a1 {
    void* vtable;
    UnkActor* owner;
};

// Whether `a` lies within 0.001 of `b` on every axis.
inline bool IsNear_l58033c(const CVector3D& a, const CVector3D& b) {
    return a.x - 0.001f <= b.x && a.x + 0.001f >= b.x && a.y - 0.001f <= b.y && a.y + 0.001f >= b.y &&
           a.z - 0.001f <= b.z && a.z + 0.001f >= b.z;
}

bool fn_710058033c(UnkGobblerBiteAttack_b46a1* self) {
    UnkActor* actor = self->owner;
    CVector3D pos{actor->field_0x44, actor->field_0x54, actor->field_0x64};
    UnkActor* target = fn_7100d7c990(actor);
    CVector3D target_pos{target->field_0x44, target->field_0x54, target->field_0x64};

    f32 range = 400.0f;
    if (self->owner) {
        UnkGobblerAI_l58033c* ai = static_cast<UnkGobblerAI_l58033c*>(self->owner->field_0x240);
        if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100581a4c())) {
            UnkGobblerCharClass_l58033c* charClass = ai->charClass;
            if (charClass && fn_710009d50c(charClass->refl_GetDynamicClass(), fn_71005807ec()))
                range = charClass->field_0x618;
        }
    }

    if (IsNear_l58033c(pos, g_unk_710164779c) && IsNear_l58033c(target_pos, g_unk_710164779c))
        return false;
    return __builtin_fabsf(pos.x - target_pos.x) <= range;
}
