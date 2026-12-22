// CMorphBallMovement's unit (hint only): while the ball rolls at half the mode's speed limit or more, plays
// the boost effect and turns it with the velocity; otherwise stops it. Names and layouts are placeholders.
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
struct UnkMovement_l9482b0;
struct UnkMorphBall_9970;
struct UnkMorphBall_l946d58;

void fn_7100948e50(UnkMorphBall_l946d58* self);
void fn_71009482b0(UnkMovement_l9482b0* self);
void fn_7100949970(UnkMorphBall_9970* self);

struct UnkMorphBallTunable_l946d58 {
    u8 pad_0x0[0x34];
    f32 speed_booster_scale;  // 0x34
};

struct UnkMorphBallOwner_l946d58 {
    u8 pad_0x0[0x280];
    UnkRinkaControl_ruc* effects;  // 0x280
};

struct UnkMorphBallLinkHolder_l946d58 {
    u8 pad_0x0[0x10];
    void* link;  // 0x10
};

struct UnkMorphBallId_l946d58 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkMorphBallBoost_l946d58 {
    bool field_0x0;
    u8 pad_0x1[0x3];
    f32 time;  // 0x4
    u8 pad_0x8[0x28 - 0x8];
    UnkMorphBallId_l946d58* effect;  // 0x28
    u8 pad_0x30[0x68 - 0x30];
    UnkFxObject_ovb0041* fx;  // 0x68
    bool playing;  // 0x70
};

struct UnkMorphBall_l946d58 {
    u8 pad_0x0[0x30];
    UnkMorphBallOwner_l946d58* owner;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool field_0xf9;
    u8 pad_0xfa[0x128 - 0xfa];
    UnkMorphBallLinkHolder_l946d58* holder;  // 0x128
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
    base::math::CVector2D start;  // 0x2440
    base::math::CVector2D end;    // 0x2448
    u8 pad_0x2450[0x2538 - 0x2450];
    UnkMorphBallBoost_l946d58 boost;  // 0x2538
};

static inline f32 ModeSpeedLimit(UnkMorphBall_l946d58* self) {
    f32 limit;
    switch (self->mode) {
    case 1:
        limit = self->limit_mode1;
        break;
    case 2:
    case 4:
    case 5:
        limit = self->limit_mode2;
        break;
    case 3:
        limit = self->limit_mode3;
        break;
    default:
        limit = 0.0f;
        break;
    }
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0xc8 != 0 || manager->field_0x10c) {
        UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
        if (slomo->enabled && !slomo->paused)
            limit *= fn_71010d6858();
    }
    return limit;
}

static inline f32 BoosterSpeedLimit(f32 limit) {
    UnkAbility* ability = fn_7100df5928(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    if (ability && fn_710033cf20(ability)) {
        const auto* tunable = reinterpret_cast<const UnkMorphBallTunable_l946d58*>(&g_unk_71726b0fc0);
        limit *= tunable->speed_booster_scale;
    }
    return limit;
}

static inline bool IsRollingFast(UnkMorphBall_l946d58* self) {
    if (!self->holder || !self->holder->link)
        return false;
    const base::math::CVector3D& v = self->velocity;
    f32 speed = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    f32 limit = ModeSpeedLimit(self);
    return fabsf(speed) >= BoosterSpeedLimit(limit) * 0.5f;
}

static inline base::math::CVector2D Project(const base::math::CVector3D& v) {
    base::math::CVector2D out;
    fn_710007b430(&out, &v);
    return out;
}

static inline f32 Dot(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return a.x * b.x + a.y * b.y;
}

void fn_7100946d58(UnkMorphBall_l946d58* self, f32 dt) {
    UnkMorphBallBoost_l946d58& boost = self->boost;
    boost.time += dt;
    fn_7100948e50(self);
    fn_71009482b0(reinterpret_cast<UnkMovement_l9482b0*>(self));

    if (self->field_0xf9 || !IsRollingFast(self)) {
        if (boost.playing) {
            if (boost.fx)
                fn_710114ffb8(self->owner->effects,
                              boost.effect->hash, false, false);
            boost.playing = false;
        }
    } else {
        if (!boost.playing) {
            fn_7100949970(reinterpret_cast<UnkMorphBall_9970*>(self));
            boost.playing = true;
        }
        base::math::CVector2D along = {self->end.x - self->start.x, self->end.y - self->start.y};
        f32 dot = Dot(along, Project(self->velocity));
        if (boost.fx) {
            fn_7100146d84(boost.fx, &self->position);
            base::math::Vector3 angle(dot < 0.0f ? 3.14159274f : 0.0f, 0.0f,
                                      atan2f(self->velocity.y, self->velocity.x));
            fn_7100146d98(boost.fx, &angle);
        }
    }

    if (!boost.field_0x0 && self->mode != 1)
        fn_710093efdc(reinterpret_cast<UnkMorphBall_eb64*>(self), 1, 0, 1);
}
