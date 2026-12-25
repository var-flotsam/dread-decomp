// The CSamusAirMovementState::CParams unit: the air state's horizontal steering. It picks the speed the input
// asks for, lets a turn or a faster start through unless a push or a dash melee holds the player, and hands
// the resulting velocity to the movement.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::math::Vector3;

struct UnkAirState_l989278;
struct UnkMeleeComponent;
struct UnkMeleeComponent_l92b68c;

bool fn_710092b648(UnkMeleeComponent* self);
bool fn_710092b68c(UnkMeleeComponent_l92b68c* self);
// The velocity after the state's own limits.
struct UnkAirState_l98d034;
Vector3 fn_710098d034(UnkAirState_l98d034* self, const Vector3* move);

struct UnkAirOwner_l989c80 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0xd0];
    void* melee;  // 0x2f8
};
static_assert(__builtin_offsetof(UnkAirOwner_l989c80, melee) == 0x2f8, "layout");

struct UnkAirMovementVtable_l989c80;

struct UnkAirMovement_l989c80 {
    UnkAirMovementVtable_l989c80* vtable;
    u8 pad_0x8[0x28];
    UnkAirOwner_l989c80* owner;  // 0x30
    u8 pad_0x38[0x8];
    f32 facing;  // 0x40
    u8 pad_0x44[0x14];
    Vector3 input;  // 0x58
    u8 pad_0x64[0x18];
    f32 input_length;  // 0x7c
    u8 pad_0x80[0x79];
    bool field_0xf9;
    u8 pad_0xfa[0xde];
    Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x214c];
    f32 push_side;  // 0x2330
    f32 push_time;  // 0x2334

    // A push is on, and `speed` goes the same way.
    bool PushedAlong(f32 speed) const { return push_time > 0.0f && speed * push_side > 0.0f; }
    // A push is on, and `speed` goes against it.
    bool PushedAgainst(f32 speed) const { return push_time > 0.0f && speed * push_side < 0.0f; }
};
static_assert(__builtin_offsetof(UnkAirMovement_l989c80, velocity) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkAirMovement_l989c80, push_time) == 0x2334, "layout");

struct UnkAirMovementVtable_l989c80 {
    void* pad_0x0[0x3b0 / 8];
    bool (*vf_0x3b0)(UnkAirMovement_l989c80* self);
};

struct UnkAirState_l989c80 {
    u8 pad_0x0[0x30];
    UnkAirOwner_l989c80* owner;        // 0x30
    UnkAirMovement_l989c80* movement;  // 0x38
};

static inline bool IsFree(UnkAirMovement_l989c80* movement) {
    return fn_71009e75e8(reinterpret_cast<UnkFlagged*>(movement));
}

static inline bool IsMeleeing(void* melee) {
    return fn_710092b648(static_cast<UnkMeleeComponent*>(melee)) &&
           fn_710092b68c(static_cast<UnkMeleeComponent_l92b68c*>(melee));
}

inline bool GoesRight(f32 speed) {
    return speed > 0.0f;
}

inline bool GoesLeft(f32 speed) {
    return speed < 0.0f;
}

inline f32 Min(const f32& a, const f32& b) {
    return b < a ? b : a;
}

void fn_7100989c80(UnkAirState_l989278* state) {
    UnkAirState_l989c80* self = reinterpret_cast<UnkAirState_l989c80*>(state);
    if (self->movement->vtable->vf_0x3b0(self->movement))
        return;

    f32 facing = self->movement->facing;
    Vector3 input = self->movement->input;
    f32 input_length = self->movement->input_length;
    Vector3 velocity = self->movement->velocity;
    f32 speed = velocity.x;
    f32 max_speed = fn_71009e754c(reinterpret_cast<UnkMove_b152*>(self->movement));
    UnkAbility* booster = fn_7100df5928(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    bool boosting = booster ? fn_710033cf20(booster) : false;
    void* melee = self->movement->owner->melee;

    f32 target = 0.0f;
    if (!fn_7100df5630(g_unk_7101d47310) && !(IsMeleeing(melee) && self->movement->field_0xf9)) {
        bool free = IsFree(self->movement);
        if (boosting || free)
            target = max_speed * input.x;
        else if (fn_7100df5740(g_unk_7101d47310) && self->movement->PushedAgainst(self->movement->input.x))
            target = max_speed * input.x;
        else if (input_length > 0.0f)
            target = facing * max_speed;
    }

    bool pushed = self->movement->PushedAlong(target);
    bool turning = (speed <= 0.0f && target > 0.0f) || (target < 0.0f && velocity.x >= 0.0f);
    bool faster = IsFree(self->movement) || fabsf(velocity.x) < fabsf(target);
    bool dashing = fn_710117b348(self->owner->animation, fn_7100cf4438());
    if (!pushed && (turning || faster) && !dashing) {
        if ((GoesRight(target) && GoesLeft(velocity.x)) || (GoesLeft(target) && GoesRight(velocity.x))) {
            if (GoesRight(target))
                velocity.x = Min(max_speed, fabsf(velocity.x));
            else
                velocity.x = -Min(max_speed, fabsf(velocity.x));
        } else {
            velocity.x = target;
        }
    }
    velocity = fn_710098d034(reinterpret_cast<UnkAirState_l98d034*>(state), &velocity);
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(self->movement),
                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&velocity), true);
}
