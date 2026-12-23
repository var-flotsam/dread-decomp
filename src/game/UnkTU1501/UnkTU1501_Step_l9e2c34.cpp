// Unit 1501 (CSamusMovement): one movement step. Runs the base motion, applies the morph-ball displacement,
// clamps the vertical speed to the definition's range, moves the body and runs the timed push.
// Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityLayout.h"
#include "game/CCharacterMovement.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassAllowConvertFromMorphBallDisplacementTrack.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkMovement3_ovb0048;
struct UnkAimComponent_352240;
struct UnkAimOutput;
struct UnkMovement_l9e307c;
struct UnkMove_b152;
struct UnkMovement_l9e3320;
struct UnkVelocity_l9e3320;
struct UnkSamusMovement_l9e4204;
struct UnkMovement_l0d8fcc;
struct UnkPose_l0d8fcc;
struct UnkMorphBallMovement_293c;
struct UnkMorphBallStep_293c;

void fn_7100976344(char* p0);
void fn_7100352240(UnkAimComponent_352240* self, UnkAimOutput* out);
void fn_71009e307c(UnkMovement_l9e307c* self, const f32* amount);
void ApplySamusForwardBackwardScaleOrReset(UnkMove_b152* self, f32* values);
void fn_71009e3320(UnkMovement_l9e3320* self, UnkVelocity_l9e3320* velocity);
void fn_71009e4204(UnkSamusMovement_l9e4204* self);
void fn_71010d8fcc(UnkMovement_l0d8fcc* self, UnkPose_l0d8fcc* pose);
void fn_71010daf1c(UnkMorphBallMovement_293c* self, f32 dt, UnkMorphBallStep_293c* step, bool flag);
void fn_71010db084(void* unused, void* arg);
void fn_71010db138(UnkMorphBallMovement_293c* self, UnkMorphBallStep_293c* step, f32 dt);
void fn_7100301750(CAbilityComponent* self, void* arg);
extern base::reflection::UnkTunable g_tunable_player_movement;

// The slow motion bytes of the game manager (+0xc4).
struct UnkSlomoFlags {
    bool enabled;  // 0xc4
    u8 unk_0xc5;
    bool paused;  // 0xc6
};

// The slow motion tunable: its time scale.
struct UnkSlomoTunable_l9e2c34 {
    u8 pad_0x0[0x2c];
    f32 scale;  // 0x2c
};

struct UnkStaticZero_71726b5354 {
    u32 value;
    UnkStaticZero_71726b5354() : value(0) {}
};

inline const UnkStaticZero_71726b5354& UnkGetStaticZero_71726b5354() {
    static UnkStaticZero_71726b5354 s_value;
    return s_value;
}

// What reacts to the movement (+0x2d08).
struct UnkReaction_l9e2c34;
struct UnkReactionVtable_l9e2c34 {
    void* slots_0x0[0xa0 / 8];
    bool (*vf_0xa0)(UnkReaction_l9e2c34* self);
    void* slots_0xa8[2];
    void (*vf_0xb8)(UnkReaction_l9e2c34* self, void* body);
};
struct UnkReaction_l9e2c34 {
    UnkReactionVtable_l9e2c34* vtable;
};

// The character class component of the owner.
struct UnkCharClass_l9e2c34 {
    u8 pad_0x0[0x144];
    f32 field_0x144;
};

struct UnkOwner_l9e2c34 {
    u8 pad_0x0[0x28];
    ReflectedObject* char_class;  // 0x28
    u8 pad_0x30[0x220 - 0x30];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkAimComponent_352240* aim;  // 0x2b0
    u8 pad_0x2b8[0x2e0 - 0x2b8];
    CAbilityComponent* abilities;  // 0x2e0
};

// The moving body (+0x280): its transform, a step along x, and the transform it is placed at.
struct UnkBody_l9e2c34 {
    u32 field_0x0;
    Transform xform;   // 0x4
    f32 step_x;       // 0x60
    u8 pad_0x64[8];
    u8 field_0x6c[0xc];
    u8 field_0x78[0x40];
    Transform placed;  // 0xb8
};
static_assert(__builtin_offsetof(UnkBody_l9e2c34, step_x) == 0x60, "layout");
static_assert(__builtin_offsetof(UnkBody_l9e2c34, placed) == 0xb8, "layout");

struct UnkTunables_l9e2c34 {
    u8 pad_0x0[0xb4];
    f32 min_speed;  // 0xb4
    f32 max_speed;  // 0xb8
};

// The sign of a value: 1, 0 or -1.
inline f32 Sign_l9e2c34(f32 value) {
    return (value > 0.0f) - (value < 0.0f);
}

// Whether a speed goes the way of a direction (1 or -1; 0 is no direction).
inline bool GoesAlong_l9e2c34(f32 speed, f32 direction) {
    f32 sign = Sign_l9e2c34(speed);
    return direction != 0.0f && direction == sign;
}

struct UnkSamusMovement_l9e2c34;
struct UnkSamusMovementVtable_l9e2c34 {
    void* slots_0x0[0x178 / 8];
    bool (*vf_0x178)(UnkSamusMovement_l9e2c34* self);
    void* slots_0x180[2];
    void (*vf_0x190)(UnkSamusMovement_l9e2c34* self, base::math::Vector3* position);
    void* slots_0x198[(0x208 - 0x198) / 8];
    void (*vf_0x208)(UnkSamusMovement_l9e2c34* self, base::math::Vector3* motion);
    void* slots_0x210[(0x2f8 - 0x210) / 8];
    void (*vf_0x2f8)(UnkSamusMovement_l9e2c34* self, UnkBody_l9e2c34* body, f32 dt);
};

struct UnkSamusMovement_l9e2c34 {
    UnkSamusMovementVtable_l9e2c34* vtable;
    u8 pad_0x8[0x28];
    UnkOwner_l9e2c34* owner;  // 0x30
    u8 pad_0x38[0x1d8 - 0x38];
    base::math::Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x208 - 0x1e4];
    u8 field_0x208[0x280 - 0x208];
    UnkBody_l9e2c34 body;  // 0x280
    u8 pad_0x3a8_[0x3a8 - 0x280 - sizeof(UnkBody_l9e2c34)];
    bool on_wall;  // 0x3a8
    u8 pad_0x3a9[0x2390 - 0x3a9];
    WeakHandle* link;        // 0x2390
    WeakHandle* second_link;  // 0x2398
    u8 pad_0x23a0[0x23cc - 0x23a0];
    u32 field_0x23cc;
    u8 pad_0x23d0[0x2d08 - 0x23d0];
    UnkReaction_l9e2c34* reaction;  // 0x2d08
    u8 pad_0x2d10[0x51b0 - 0x2d10];
    bool field_0x51b0;
    u8 pad_0x51b1[0x5390 - 0x51b1];
    f32 displacement;       // 0x5390
    f32 displaced;          // 0x5394
    u8 pad_0x5398[0x5450 - 0x5398];
    f32 push_time;  // 0x5450
    f32 push_dir;   // 0x5454
    UnkTunables_l9e2c34* tunables;  // 0x5458

    // While the push timer runs and she still moves the way she was pushed (and is not on a wall),
    // keeps her moving back from it; otherwise, or once it runs out, the push ends.
    void UpdatePush(f32 dt) {
        if (!(push_time > 0.0f))
            return;
        if (GoesAlong_l9e2c34(velocity.x, push_dir) && !on_wall) {
            f32 time = push_time - dt;
            velocity.x = push_dir * -100.0f;
            push_time = time;
            if (!(time <= 0.0f))
                return;
        }
        push_time = 0.0f;
        push_dir = 0.0f;
    }
};
static_assert(__builtin_offsetof(UnkSamusMovement_l9e2c34, on_wall) == 0x3a8, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e2c34, link) == 0x2390, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e2c34, reaction) == 0x2d08, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e2c34, displacement) == 0x5390, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9e2c34, tunables) == 0x5458, "layout");

void fn_71009e35a4(UnkSamusMovement_l9e2c34* self, UnkBody_l9e2c34* body);

// The owner's character class component (null when the component at +0x28 is of another class).
static inline UnkCharClass_l9e2c34* CharClass(UnkOwner_l9e2c34* owner) {
    ReflectedObject* component = owner->char_class;
    if (fn_710009d50c(component->refl_GetDynamicClass(), fn_71011abbd4()))
        return reinterpret_cast<UnkCharClass_l9e2c34*>(component);
    return nullptr;
}

void fn_71009e2c34(UnkSamusMovement_l9e2c34* self, f32 dt) {
    auto* movement = reinterpret_cast<UnkMorphBallMovement_293c*>(self);
    auto* step = reinterpret_cast<UnkMorphBallStep_293c*>(&self->body);

    fn_7100976344(reinterpret_cast<char*>(self));
    bool allowed = self->reaction ? self->reaction->vtable->vf_0xa0(self->reaction) : true;

    base::math::Vector3 motion(0.0f, 0.0f, 0.0f);
    fn_71010d1e88(reinterpret_cast<UnkMovement3_ovb0048*>(self), &self->body.placed, &self->body.step_x, dt,
                  self->body.field_0x6c, self->body.field_0x78, &motion);
    self->vtable->vf_0x208(self, &motion);

    if (self->displacement != 0.0f) {
        UnkAnimationComponent* animation = self->owner->animation;
        if (animation && fn_710117b348(animation, CCharClassAllowConvertFromMorphBallDisplacementTrack::refl_GetClass())) {
            f32 total = self->displacement;
            f32 amount = total * 0.2f;
            self->displaced += amount;
            if (__builtin_fabsf(self->displaced) >= __builtin_fabsf(total)) {
                amount -= self->displaced - total;
                self->displacement = 0.0f;
                self->displaced = 0.0f;
            }
            self->body.step_x = amount + self->body.step_x;
        } else {
            self->displacement = 0.0f;
            self->displaced = 0.0f;
        }
    }
    if (self->reaction)
        self->reaction->vtable->vf_0xb8(self->reaction, &self->body);
    if (CAbilityComponent* abilities = self->owner->abilities)
        fn_7100301750(abilities, &self->body);
    if (UnkAimComponent_352240* aim = self->owner->aim)
        fn_7100352240(aim, reinterpret_cast<UnkAimOutput*>(&self->body));
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation || !fn_710117b348(animation, fn_7100d029c8()))
        fn_71010daf1c(movement, dt, step, true);
    fn_71009e307c(reinterpret_cast<UnkMovement_l9e307c*>(self), reinterpret_cast<const f32*>(&self->body));
    ApplySamusForwardBackwardScaleOrReset(reinterpret_cast<UnkMove_b152*>(self), reinterpret_cast<f32*>(&self->body));
    fn_71009e3320(reinterpret_cast<UnkMovement_l9e3320*>(self), reinterpret_cast<UnkVelocity_l9e3320*>(&self->body));

    f32 min_speed = self->tunables->min_speed;
    f32 max_speed = self->tunables->max_speed;
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0xc8 != 0 || manager->field_0x10c) {
        UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
        if (slomo->enabled && !slomo->paused &&
            reinterpret_cast<UnkPlayer*>(self->owner) == fn_7100dec788(manager)) {
            f32 scale = reinterpret_cast<UnkSlomoTunable_l9e2c34*>(&g_tunable_player_movement)->scale;
            min_speed *= scale;
            max_speed *= scale;
        }
    }
    base::math::Vector3& velocity = self->velocity;
    f32 fall = velocity.y;
    velocity.y = fall <= min_speed ? min_speed : (fall >= max_speed ? max_speed : fall);

    fn_71009e35a4(self, &self->body);
    fn_71010db084(self, &self->body);
    fn_71010db138(movement, step, dt);
    fn_7100978c24(reinterpret_cast<UnkMoveBody_l9698f8*>(&self->body), &velocity, self->field_0x208,
                  CharClass(self->owner)->field_0x144);
    fn_71009e4204(reinterpret_cast<UnkSamusMovement_l9e4204*>(self));

    if (self->link && self->link->target) {
        ResetRef(&self->link);
        ResetRef(&self->second_link);
        self->field_0x23cc = UnkGetStaticZero_71726b5354().value;
    }
    self->field_0x51b0 = false;

    if (allowed && !self->vtable->vf_0x178(self)) {
        self->UpdatePush(dt);
        self->vtable->vf_0x2f8(self, &self->body, dt);
    }
    fn_71010d8fcc(reinterpret_cast<UnkMovement_l0d8fcc*>(self), reinterpret_cast<UnkPose_l0d8fcc*>(&self->body));

    base::math::Vector3 position = self->body.placed.GetTranslation();
    self->vtable->vf_0x190(self, &position);
    self->body.placed.SetTranslation(position);
}
