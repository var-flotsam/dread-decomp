// CTakumakuDashAttack's unit: how long the dash attack still takes, from the charge countdown (or the
// character class's minimum charge time), the start animation and the dash animation's remaining part.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

struct UnkTakumakuAI_ovb0135;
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

    UnkTakumakuAI_ovb0135* AI() const { return reinterpret_cast<UnkTakumakuAI_ovb0135*>(ai); }
};

// An animation entry of the character class.
struct UnkTakumakuAnim_l6cfea0 {
    u8 pad_0x0[0x28];
    f32 duration;  // 0x28
};

const CStrId* fn_71006d3e54(UnkTakumakuAI_ovb0135* ai);
f32 fn_71006d3e60(UnkTakumakuAI_ovb0135* ai);
const CStrId* fn_71006d3e70(UnkTakumakuAI_ovb0135* ai);
f32 fn_71006d3e7c(UnkTakumakuAI_ovb0135* ai);

// The AI's character class, when it is this enemy's.
static inline UnkTakumakuCharClass_l6cfea0* CharClass(UnkTakumakuAI_l6cfea0* ai) {
    ReflectedObject* object = ai ? ai->char_class : nullptr;
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71006d2174())
               ? reinterpret_cast<UnkTakumakuCharClass_l6cfea0*>(object)
               : nullptr;
}

static inline UnkTakumakuAnim_l6cfea0* FindAnim(void* animation, const CStrId* id) {
    return static_cast<UnkTakumakuAnim_l6cfea0*>(fn_7101176d34(
        static_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(id->data->string.key)));
}

f32 fn_71006cfea0(UnkTakumakuDash_l6cfea0* self, f32 time) {
    UnkTakumakuCharClass_l6cfea0* char_class = CharClass(self->ai);
    void* animation = self->actor ? self->actor->field_0x220 : nullptr;
    void* track = animation ? fn_7101177d2c(static_cast<UnkAnimationComponent*>(animation), 0xf4061ff25a2163d6)
                            : nullptr;
    UnkActor* target = self->actor ? fn_7100d7c990(self->actor) : nullptr;
    UnkPlayerMovementCache* movement = target ? target->field_0x200 : nullptr;
    CLifeComponent* life = target ? target->field_0x1c0 : nullptr;
    UnkTakumakuAI_l6cfea0* ai = self->ai;

    f32 total = 0.0f;
    if (char_class && ai && track && movement && life) {
        if (self->countdown > 0.001f)
            total += self->countdown;
        else if (self->countdown < -0.001f)
            total += char_class->fMinChargeTime;

        if (UnkTakumakuAnim_l6cfea0* start = FindAnim(animation, fn_71006d3e54(self->AI()))) {
            time -= fn_71006d3e60(self->AI());
            total += start->duration;
        }
        if (time > 0.0f) {
            if (UnkTakumakuAnim_l6cfea0* dash = FindAnim(animation, fn_71006d3e70(self->AI())))
                total += time / (fn_71006d3e7c(self->AI()) / dash->duration);
        }
    }
    return total;
}
