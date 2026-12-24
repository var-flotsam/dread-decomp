// CTakumakuDashAttack's unit: how long the dash attack still takes, from the charge countdown (or the
// character class's minimum charge time), the start animation and the dash animation's remaining part.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkTakumakuCharClass_l6cfea0 {
    u8 pad_0x0[0x640];
    f32 fMinChargeTime;  // 0x640
};

struct UnkTakumakuAI_l6cfea0 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
};

struct UnkTakumakuDash_l6cfea0 {
    void** vtable;
    UnkActor* actor;  // 0x8
    u8 pad_0x10[0x20];
    UnkTakumakuAI_l6cfea0* ai;  // 0x30
    u8 pad_0x38[0x28];
    f32 countdown;  // 0x60
};

// An animation entry of the character class.
struct UnkTakumakuAnim_l6cfea0 {
    u8 pad_0x0[0x28];
    f32 duration;  // 0x28
};

const CStrId* fn_71006d3e54(UnkTakumakuAI_l6cfea0* ai);
f32 fn_71006d3e60(UnkTakumakuAI_l6cfea0* ai);
const CStrId* fn_71006d3e70(UnkTakumakuAI_l6cfea0* ai);
f32 fn_71006d3e7c(UnkTakumakuAI_l6cfea0* ai);

template <const base::reflection::CClass* (*Getter)()>
static inline bool IsA(ReflectedObject* obj) {
    return fn_710009d50c(obj->refl_GetDynamicClass(), Getter());
}

static inline UnkTakumakuAnim_l6cfea0* FindAnim(void* animation, const CStrId* id) {
    return static_cast<UnkTakumakuAnim_l6cfea0*>(fn_7101176d34(
        static_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(id->data->string.key)));
}

f32 fn_71006cfea0(UnkTakumakuDash_l6cfea0* self, f32 time) {
    UnkTakumakuCharClass_l6cfea0* char_class = nullptr;
    if (self->ai && self->ai->char_class) {
        ReflectedObject* obj = self->ai->char_class;
        if (IsA<fn_71006d2174>(obj))
            char_class = reinterpret_cast<UnkTakumakuCharClass_l6cfea0*>(obj);
    }

    void* animation = self->actor ? self->actor->field_0x220 : nullptr;
    void* track = animation ? fn_7101177d2c(static_cast<UnkAnimationComponent*>(animation), 0xf4061ff25a2163d6)
                            : nullptr;
    UnkActor* target = self->actor ? fn_7100d7c990(self->actor) : nullptr;
    bool has_life = target ? target->field_0x1c0 != nullptr : false;
    bool has_movement = target ? target->field_0x200 != nullptr : false;

    f32 total = 0.0f;
    if (track && char_class && self->ai && has_life && has_movement) {
        if (self->countdown > 0.001f)
            total += self->countdown;
        else if (self->countdown < -0.001f)
            total += char_class->fMinChargeTime;

        if (UnkTakumakuAnim_l6cfea0* start = FindAnim(animation, fn_71006d3e54(self->ai))) {
            time -= fn_71006d3e60(self->ai);
            total += start->duration;
        }
        if (time > 0.0f) {
            if (UnkTakumakuAnim_l6cfea0* dash = FindAnim(animation, fn_71006d3e70(self->ai)))
                total += time / (fn_71006d3e7c(self->ai) / dash->duration);
        }
    }
    return total;
}
