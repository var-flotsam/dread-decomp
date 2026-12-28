// CMorphBallMovement's unit: while the ball rolls at half its speed limit or faster, plays the boost effect at
// its position, turned with the velocity; otherwise stops it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CFXComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSlomoFlags.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "types.h"

struct UnkPlayer;
struct UnkSpeedBall_l946804;
struct UnkBallSelf_l94848c;
struct UnkMorphBall_9970;

void fn_7100948e50(UnkSpeedBall_l946804* self);
void fn_71009482b0(UnkBallSelf_l94848c* self);
void fn_7100949970(UnkMorphBall_9970* self);

struct UnkBoostTunable_l946d58 {
    u8 pad_0x0[0x34];
    f32 speed_booster_scale;  // 0x34
};

struct UnkFxName_l946d58 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkFxOwner_l946d58 {
    u8 pad_0x0[0x280];
    UnkRinkaControl_ruc* effects;  // 0x280
};

struct UnkBody_l946d58 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkBoostBall_l946d58 {
    u8 pad_0x0[0x30];
    UnkFxOwner_l946d58* owner;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool field_0xf9;
    u8 pad_0xfa[0x128 - 0xfa];
    UnkBody_l946d58* body;  // 0x128
    u8 pad_0x130[0x13c - 0x130];
    base::math::Vector3 position;  // 0x13c
    u8 pad_0x148[0x1d8 - 0x148];
    base::math::CVector3D velocity;  // 0x1d8
    u8 pad_0x1e4[0x2288 - 0x1e4];
    s32 mode;         // 0x2288
    f32 limit_mode1;  // 0x228c
    f32 limit_mode2;  // 0x2290
    f32 limit_mode3;  // 0x2294
    u8 pad_0x2298[0x2440 - 0x2298];
    base::math::CVector2D from;  // 0x2440
    base::math::CVector2D to;    // 0x2448
    u8 pad_0x2450[0x2538 - 0x2450];
    bool field_0x2538;
    f32 time;  // 0x253c
    u8 pad_0x2540[0x2560 - 0x2540];
    UnkFxName_l946d58* fx_name;  // 0x2560
    u8 pad_0x2568[0x25a0 - 0x2568];
    UnkFxObject_ovb0041* fx;  // 0x25a0
    bool showing;             // 0x25a8
};
static_assert(__builtin_offsetof(UnkBoostBall_l946d58, mode) == 0x2288, "layout");
static_assert(__builtin_offsetof(UnkBoostBall_l946d58, field_0x2538) == 0x2538, "layout");
static_assert(__builtin_offsetof(UnkBoostBall_l946d58, showing) == 0x25a8, "layout");

static inline base::math::CVector2D Project(const base::math::CVector3D& v) {
    base::math::CVector2D out;
    fn_710007b430(&out, &v);
    return out;
}

static inline f32 Dot(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return a.x * b.x + a.y * b.y;
}

static inline void SetAngle(UnkFxObject_ovb0041* fx, const base::math::Vector3& angle) {
    fn_7100146d98(fx, &angle);
}

static inline f32 SpeedLimit(const UnkBoostBall_l946d58* self) {
    switch (self->mode) {
    case 1:
        return self->limit_mode1;
    case 2:
    case 4:
    case 5:
        return self->limit_mode2;
    case 3:
        return self->limit_mode3;
    default:
        return 0.0f;
    }
}

static inline bool ShowBoostFx(UnkBoostBall_l946d58* self) {
    if (self->field_0xf9 || !self->body || !self->body->field_0x10)
        return false;

    f32 speed = sqrtf(self->velocity.x * self->velocity.x + self->velocity.y * self->velocity.y +
                      self->velocity.z * self->velocity.z);
    f32 limit = SpeedLimit(self);
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0xc8 != 0 || manager->field_0x10c) {
        UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
        if (slomo->enabled && !slomo->paused)
            limit *= fn_71010d6858();
    }
    speed = fabsf(speed);
    UnkAbility* ability = fn_7100df5928(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    if (ability && fn_710033cf20(ability)) {
        const auto* tunable = reinterpret_cast<const UnkBoostTunable_l946d58*>(&g_tunable_ability_speed_booster);
        limit *= tunable->speed_booster_scale;
    }
    if (!(speed >= limit * 0.5f))
        return false;

    if (!self->showing) {
        fn_7100949970(reinterpret_cast<UnkMorphBall_9970*>(self));
        self->showing = true;
    }

    base::math::CVector2D along;
    along.x = self->to.x - self->from.x;
    along.y = self->to.y - self->from.y;
    f32 dot = Dot(along, Project(self->velocity));
    if (self->fx) {
        fn_7100146d84(self->fx, &self->position);
        f32 roll = atan2f(self->velocity.y, self->velocity.x);
        SetAngle(self->fx, base::math::Vector3(dot < 0.0f ? 3.1415927f : 0.0f, 0.0f, roll));
    }
    return true;
}

static inline void HideBoostFx(UnkBoostBall_l946d58* self) {
    if (self->showing) {
        if (self->fx)
            fn_710114ffb8(self->owner->effects, self->fx_name->hash, false, false);
        self->showing = false;
    }
}

void fn_7100946d58(UnkBoostBall_l946d58* self, f32 dt) {
    self->time += dt;
    fn_7100948e50(reinterpret_cast<UnkSpeedBall_l946804*>(self));
    fn_71009482b0(reinterpret_cast<UnkBallSelf_l94848c*>(self));
    if (!ShowBoostFx(self))
        HideBoostFx(self);
    if (!self->field_0x2538 && self->mode != 1)
        fn_710093efdc(reinterpret_cast<UnkMorphBall_eb64*>(self), 1, 0, 1);
}
