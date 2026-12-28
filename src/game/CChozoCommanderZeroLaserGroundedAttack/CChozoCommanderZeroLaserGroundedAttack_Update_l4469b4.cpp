// CChozoCommanderZeroLaserGroundedAttack's unit (661): the attack's update. Notes when the player's power bomb goes
// off (+0x70), then runs the state at +0x58: turn to the target (0, 2), aim (1), charge (3) and fire (4), and ends
// with the ground attacks' update.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoCommanderBeamBurstAttack.h"
#include "game/CChozoCommanderZeroLaserAttack.h"
#include "game/CGunComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSwitchObject.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;

struct UnkStruct_710083e9d4;
struct UnkItem_710083e9d4;
struct UnkBurstStart_ovb0135;
struct UnkKiCounter_l42f13c;

void fn_710042bb44(UnkKiCounter_l42f13c* self, f32 dt);
extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_71726c8da8;

struct UnkLaserTunable_l4469b4 {
    u8 pad_0x0[0xfc];
    f32 aim_time;      // 0xfc
    f32 charge_time;   // 0x100
    f32 fire_time;     // 0x104
    f32 aim_rate_min;  // 0x108
    f32 aim_rate_max;  // 0x10c
};

struct UnkLaserAttack_l4469b4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    UnkLaserTunable_l4469b4* tunable;  // 0x50
    s32 state;                         // 0x58
    f32 timer;                         // 0x5c
    s32 shots;                         // 0x60
    base::math::Vector3 targetPos;     // 0x64
    s32 bomb_state;                    // 0x70: 0 none yet, 1 going off, 2 over
    u8 pad_0x74[0x4];
    u8 switches[0x8];  // 0x78
    u32 switch_count;  // 0x80
};
static_assert(__builtin_offsetof(UnkLaserAttack_l4469b4, switch_count) == 0x80, "layout");

struct UnkLaserGun_l4469b4 : base::reflection::ReflectedObject {
    bool vf_0x60() {
        return reinterpret_cast<bool (*)(UnkLaserGun_l4469b4*)>((*reinterpret_cast<void***>(this))[0x60 / 8])(this);
    }
};

struct UnkLaserPlayer_l4469b4 {
    u8 pad_0x0[0x2a8];
    UnkStruct_710083e9d4* guns;  // 0x2a8
};

struct UnkLaserPlayerLink_l4469b4 {
    u8 pad_0x0[0x10];
    UnkLaserPlayer_l4469b4* player;
};

struct UnkLaserTurnQuery_l4469b4 {
    void** vtable;
    CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    // Fills the query to turn the actor the way `dir` points.
    void Set(const CVector3D& dir) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x8 = dir;
        field_0x14 = 1;
    }
};

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline f32 Clamp01(f32 v) {
    return v <= 0.0f ? 0.0f : (!(v >= 1.0f) ? v : 1.0f);
}

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 rest = 1.0f - t;
    return to * t + from * rest;
}

// CLEANUP(steering): offset-form: the game manager's player link at +0x29a0, read at its offset
static inline UnkStruct_710083e9d4* PlayerGuns() {
    auto* link = *reinterpret_cast<UnkLaserPlayerLink_l4469b4**>(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x29a0);
    if (!link || !link->player)
        return nullptr;
    return link->player->guns;
}

// Moves `state` on when the player's power bomb goes off and when it is over.
static inline void TrackPowerBomb(UnkStruct_710083e9d4* guns, s32& state) {
    auto* gun = reinterpret_cast<UnkLaserGun_l4469b4*>(
        fn_710083e9d4(guns, reinterpret_cast<const u64*>(&GameManagerIdTable().field_0x4c8), false));
    if (gun && fn_710009d50c(gun->refl_GetDynamicClass(), fn_71008556fc()) && gun->vf_0x60()) {
        if (state == 0)
            state = 1;
    } else if (state == 1) {
        state = 2;
    }
}

// Turns the attack all the way to its target angle.
static inline void SnapToTarget(UnkLaserAttack_l4469b4* self) {
    f32 rate = self->tunable->aim_rate_max;
    fn_7100426de4(reinterpret_cast<UnkBurstStart_ovb0135*>(self), 1.0f, rate, rate, true);
}

// CLEANUP(steering): offset-form: PlayerGuns' read of the game manager's player link
void fn_71004469b4(UnkLaserAttack_l4469b4* self, f32 dt) {
    void* anim = self->owner->field_0x220;
    if (anim) {
        if (UnkStruct_710083e9d4* guns = PlayerGuns())
            TrackPowerBomb(guns, self->bomb_state);
        switch (self->state) {
        case 0: {
            UnkActor* target = fn_7100d7c990(self->owner);
            self->targetPos =
                target ? base::math::Vector3(target->field_0x44, target->field_0x54, target->field_0x64)
                       : self->targetPos;
            SnapToTarget(self);
            break;
        }
        case 1:
            if (self->timer < self->tunable->aim_time || self->bomb_state == 1) {
                self->timer += dt;
                f32 rate = Lerp(self->tunable->aim_rate_min, self->tunable->aim_rate_max,
                                Clamp01(self->timer / self->tunable->aim_time));
                UnkActor* target = fn_7100d7c990(self->owner);
                self->targetPos =
                    target ? base::math::Vector3(target->field_0x44, target->field_0x54, target->field_0x64)
                           : self->targetPos;
                fn_7100426de4(reinterpret_cast<UnkBurstStart_ovb0135*>(self), dt, rate, rate, false);
            } else {
                self->timer = 0.0f;
                f32 dir = self->targetPos.x >= self->owner->field_0x44 ? 1.0f : -1.0f;
                const base::math::Matrix44& place =
                    fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
                base::math::Vector3 forward(place.m[2], place.m[6], place.m[10]);
                if (Sign(forward.x) == Sign(dir)) {
                    self->state = 3;
                    UnkSendAction(anim, 0xf261f65c993c5792ull, 0xf4061ff25a2163d6ull, 1,
                                  base::global::timeline::AllLayers().bits);
                } else {
                    self->state = 2;
                    if (void* navigation = self->owner->field_0x298) {
                        UnkLaserTurnQuery_l4469b4 query;
                        CVector3D way;
                        way.x = dir;
                        way.y = 0.0f;
                        way.z = 0.0f;
                        query.Set(way);
                        fn_71006f4b0c(navigation, &query, 0);
                    }
                    UnkSendAction(anim, 0xb5ce19a18ce52788ull, 0xf4061ff25a2163d6ull, 1,
                                  base::global::timeline::AllLayers().bits);
                    SnapToTarget(self);
                }
            }
            break;
        case 2: {
            UnkActor* target = fn_7100d7c990(self->owner);
            self->targetPos =
                target ? base::math::Vector3(target->field_0x44, target->field_0x54, target->field_0x64)
                       : self->targetPos;
            SnapToTarget(self);
            break;
        }
        case 3:
            if (self->bomb_state == 1) {
                self->timer = self->tunable->charge_time * 0.5f;
            } else if (self->timer < self->tunable->charge_time) {
                if (self->timer > self->tunable->charge_time * 0.5f)
                    fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0x3e52c28f7c89b5bdull, false);
                self->timer += dt;
            } else {
                self->state = 4;
                self->timer = 0.0f;
                UnkSendAction(anim, 0xfd53502b1752e663ull, 0xf4061ff25a2163d6ull, 0,
                              base::global::timeline::AllLayers().bits);
                fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0x705923660309e254ull, false);
            }
            break;
        case 4:
            self->timer += dt;
            if (self->timer >= self->tunable->fire_time) {
                self->timer = 0.0f;
                if (UnkCollisionContainer* collision = self->owner->field_0x2a0) {
                    if (fn_71008640a4(collision, &g_unk_71726c8da8))
                        fn_7100863a8c(collision, &g_unk_71726c8da8);
                }
                if (self->owner->field_0x280) {
                    for (u32 i = 0; i < self->switch_count; ++i) {
                        if (void* entry = *fn_7100443d5c(self->switches, i))
                            fn_7100146e60(static_cast<UnkSwitchObject*>(entry), false);
                    }
                    self->switch_count = 0;
                }
                self->shots--;
                self->state = 5;
                if (self->shots > 0) {
                    self->bomb_state = 0;
                    UnkSendAction(anim, 0x1d2e1272ac97bb00ull, 0xf4061ff25a2163d6ull, 1,
                                  base::global::timeline::AllLayers().bits);
                } else {
                    UnkSendAction(anim, 0xa0e3adfc96c07db9ull, 0xf4061ff25a2163d6ull, 1,
                                  base::global::timeline::AllLayers().bits);
                }
            }
            break;
        }
    }
    fn_710042bb44(reinterpret_cast<UnkKiCounter_l42f13c*>(self), dt);
}
