// CMorphBallMovement's unit: puts the ball into another mode. Stops the rolling sound, sets the mode's
// flags, timers, direction and speed, hands over the collision the mode moves with, stops the effects of
// the mode before and starts the sound of mode 3; then looks for the ground again where the mode needs it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CCharacterMovement.h"
#include "game/CFXComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2523.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CCollider.h"
#include "game/sound/UnkSoundDesc.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::Vector3;
using base::snd::SoundHandle;

struct UnkMorphBall_aab8;
struct UnkMorphBall_eb64;
struct UnkMorphBall_fd88;
struct UnkMorphBall_l93f98c;

base::math::Vector3 fn_710094aab8(UnkMorphBall_aab8* self, base::math::Vector3 dir);
void fn_710093ed64(UnkMorphBall_eb64* self);
void fn_710093fab8(UnkMorphBall_l93f98c* self, f32 dt, bool rolling);
void fn_710093fd88(UnkMorphBall_fd88* self, const u32* a, const u32* b, f32 speed);

// The sound's path, built by the unit's static initialiser.
static CFilePathStrId g_unk_7172739498;

// Statics of this TU that aren't reconstructed: padding that puts the sound description and its guard at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
alignas(8) char unk_statics_7[0x10];
alignas(8) char unk_statics_8[0x58];
alignas(8) char unk_statics_9[0x58];
alignas(8) char unk_statics_10[0x58];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten statics between the sound's path, the description's guard and the description
void refl_UnkStaticsUse_710093efdc(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = unk_statics_8;
    out[9] = unk_statics_9;
    out[10] = unk_statics_10;
    out[11] = &unk_statics_anchor;
}

// A counted reference to a weak handle, released through the handle's virtual 0x10.
struct UnkHitRef_l93efdc {
    WeakHandle* ptr;

    UnkHitRef_l93efdc() : ptr(nullptr) {}
    ~UnkHitRef_l93efdc() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    bool IsAlive() const { return ptr && ptr->target; }
};

// The collision hit (0x48 bytes).
struct UnkHit_l93efdc {
    UnkHitRef_l93efdc object;
    UnkHitRef_l93efdc field_0x8;
    s32 id;
    Vector3 point;
    Vector3 direction;  // 0x20
    Vector3 normal;     // 0x2c
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

    UnkHit_l93efdc()
        : id(-1), point(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          field_0x3c(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l93efdc) == 0x48, "layout");

struct UnkBallOwner_l93efdc {
    u8 pad_0x0[0x280];
    UnkWorld* world;  // 0x280
    u8 pad_0x288[0x2a0 - 0x288];
    UnkCollisionContainer* collisions;  // 0x2a0
};

struct UnkEffectDef_l93efdc {
    u8 pad_0x0[0x30];
    u64 name_hash;  // 0x30
};

struct UnkBallMode_l93efdc {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkBallOwner_l93efdc* owner;  // 0x30
    u8 pad_0x38[0x58 - 0x38];
    u32 field_0x58[3];
    u8 pad_0x64[0xf9 - 0x64];
    bool airborne;  // 0xf9
    u8 pad_0xfa[0x128 - 0xfa];
    UnkHit_l93efdc contact;  // 0x128
    u8 pad_0x170[0x1d8 - 0x170];
    Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x200 - 0x1e4];
    f32 air_time;  // 0x200
    u8 pad_0x204[0x3a8 - 0x204];
    bool grounded;  // 0x3a8
    u8 pad_0x3a9[0x6e8 - 0x3a9];
    Vector3 field_0x6e8;
    u8 pad_0x6f4[0x6f8 - 0x6f4];
    f32 field_0x6f8;
    u8 pad_0x6fc[0x2288 - 0x6fc];
    u32 mode;  // 0x2288
    u8 pad_0x228c[0x22ac - 0x228c];
    f32 max_air_time;  // 0x22ac
    u8 pad_0x22b0[0x2310 - 0x22b0];
    base::math::CVector4D direction;  // 0x2310
    u8 pad_0x2320[0x2340 - 0x2320];
    SoundHandle sound;  // 0x2340
    u8 pad_0x2350[0x23d4 - 0x2350];
    bool field_0x23d4;
    bool field_0x23d5;
    u8 pad_0x23d6[0x2489 - 0x23d6];
    bool landed;  // 0x2489
    u8 pad_0x248a[0x248c - 0x248a];
    Vector3 field_0x248c;
    u8 pad_0x2498[0x249c - 0x2498];
    f32 field_0x249c;
    u8 pad_0x24a0[0x2520 - 0x24a0];
    f32 field_0x2520;
    u8 pad_0x2524[0x2538 - 0x2524];
    bool rolling;  // 0x2538
    u8 pad_0x2539[0x2540 - 0x2539];
    bool field_0x2540;
    bool field_0x2541;
    u8 pad_0x2542[2];
    f32 field_0x2544;
    u8 pad_0x2548[0x254c - 0x2548];
    bool field_0x254c;
    u8 pad_0x254d[0x2550 - 0x254d];
    Vector3 field_0x2550;
    u8 pad_0x255c[4];
    UnkEffectDef_l93efdc* boost_def;  // 0x2560
    u8 pad_0x2568[0x2588 - 0x2568];
    UnkEffectDef_l93efdc* climb_def;  // 0x2588
    u8 pad_0x2590[0x25a0 - 0x2590];
    void* boost_effect;  // 0x25a0
    bool boost_on;       // 0x25a8
    u8 pad_0x25a9[7];
    UnkSwitchObject* speed_effect;      // 0x25b0
    UnkSwitchObject* speed_effect_alt;  // 0x25b8
    bool speed_on;                      // 0x25c0

    void* vf_0x2a8() { return reinterpret_cast<void* (*)(UnkBallMode_l93efdc*)>(vtable[0x2a8 / 8])(this); }
    void vf_0x260() { reinterpret_cast<void (*)(UnkBallMode_l93efdc*)>(vtable[0x260 / 8])(this); }
    void vf_0x2b0(void* value) {
        reinterpret_cast<void (*)(UnkBallMode_l93efdc*, void*)>(vtable[0x2b0 / 8])(this, value);
    }
    void vf_0x2b8() { reinterpret_cast<void (*)(UnkBallMode_l93efdc*)>(vtable[0x2b8 / 8])(this); }


    void SetGrounded(bool value) {
        if (grounded != value) {
            grounded = value;
            vf_0x2b8();
        }
    }
    void SetAirborne(bool value) {
        if (airborne != value) {
            airborne = value;
            vf_0x260();
        }
    }
    void Move(f32 speed) {
        fn_710093fd88(reinterpret_cast<UnkMorphBall_fd88*>(this), reinterpret_cast<const u32*>(&direction), field_0x58,
                      speed);
    }
    void StopMoving() {
        direction = {0.0f, 0.0f, 0.0f, 0.0f};
        Move(0.0f);
        field_0x6e8 = Vector3(0.0f, 0.0f, 0.0f);
    }
    void StopBoostEffect() {
        if (boost_on) {
            boost_on = false;
            if (boost_effect)
                fn_710114ffb8(reinterpret_cast<UnkRinkaControl_ruc*>(owner->world), boost_def->name_hash, false, false);
        }
    }
    void StopSpeedEffects() {
        if (speed_on) {
            speed_on = false;
            if (speed_effect)
                fn_7100146e60(speed_effect, false);
            if (speed_effect_alt)
                fn_7100146e60(speed_effect_alt, false);
        }
    }
};
static_assert(__builtin_offsetof(UnkBallMode_l93efdc, direction) == 0x2310, "layout");
static_assert(__builtin_offsetof(UnkBallMode_l93efdc, field_0x2550) == 0x2550, "layout");
static_assert(__builtin_offsetof(UnkBallMode_l93efdc, speed_on) == 0x25c0, "layout");

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

// The sound `handle` names, if it is still the one the handle was made for.
static inline void* SoundOf(const SoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return handle.ref->object;
    return nullptr;
}

// CLEANUP(steering): padding: the unit's unwritten statics between the sound's path, the description's guard and the description
// CLEANUP(steering): goto: a second copy of `previous == 3` for modes 1 and 2, which keeps the compare of `previous` with the mode
void fn_710093efdc(UnkBallMode_l93efdc* self, u32 mode, u32, u32) {
    fn_710093fab8(reinterpret_cast<UnkMorphBall_l93f98c*>(self), 0.0f, false);
    const u32 previous = self->mode;
    self->mode = mode;
    bool probe = false;
    switch (mode) {
    case 1:
        self->field_0x2540 = false;
        self->field_0x2541 = false;
        self->field_0x2544 = 0.0f;
        self->field_0x254c = false;
        self->vf_0x2b0(self->vf_0x2a8());
        self->rolling = false;
        self->StopBoostEffect();
        self->StopSpeedEffects();
        if (self->contact.object.IsAlive() && self->contact.normal.y < 0.0f) {
            const f32 along = self->field_0x248c.x;
            reinterpret_cast<Vector3&>(self->direction) = Vector3(fabsf(along) > 0.3f ? Sign(along) : 0.0f, 0.0f, 0.0f);
            const f32 lean = fabsf(self->field_0x249c);
            self->direction.w = lean > 0.1f ? (lean > 0.7f ? 1.0f : 0.5f) : 0.0f;
            self->Move(self->direction.w);
            const f32 side = Sign(self->field_0x248c.x);
            self->field_0x6e8 = Vector3(side, 0.0f, fabsf(self->field_0x249c) * side);
            self->field_0x23d4 = true;
            self->SetGrounded(false);
            self->SetAirborne(true);
            self->air_time = self->max_air_time + 1e-05f;
        } else {
            self->landed = true;
            const bool grounded =
                self->contact.object.IsAlive() && self->contact.normal.y > 0.3f && previous != 3;
            self->SetAirborne(!grounded);
            self->SetGrounded(grounded);
            if (!grounded)
                self->air_time = self->max_air_time + 1e-05f;
            probe = true;
        }
        goto second_test;
    case 2:
        self->field_0x2520 = 0.0f;
        self->field_0x2544 = 0.0f;
        self->field_0x254c = false;
        self->vf_0x2b0(self->vf_0x2a8());
        self->SetAirborne(false);
        if (previous == 4) {
            self->StopSpeedEffects();
            self->landed = true;
        } else {
            self->SetGrounded(true);
            self->landed = true;
            self->field_0x23d5 = true;
            probe = true;
        }
        goto second_test;
    case 3: {
        self->field_0x2541 = false;
        self->field_0x254c = false;
        UnkCollisionContainer* collisions = self->owner->collisions;
        self->vf_0x2b0(collisions ? fn_71008640a4(collisions, reinterpret_cast<const CStrId*>(
                                                                  &GameManagerIdTable().pad_0xa90[8]))
                                  : self->vf_0x2a8());
        if (self->contact.object.IsAlive()) {
            self->field_0x248c = fn_710094aab8(reinterpret_cast<UnkMorphBall_aab8*>(self), -self->contact.direction);
            self->field_0x2550 = Vector3(-self->field_0x248c.y, self->field_0x248c.x, self->field_0x248c.z);
        }
        {
            UnkHit_l93efdc none;
            fn_710097a664(reinterpret_cast<UnkMorphBall_l94b548*>(self), reinterpret_cast<UnkProbeHit_l94b548*>(&none));
        }
        fn_710093ed64(reinterpret_cast<UnkMorphBall_eb64*>(self));
        self->velocity = Vector3(0.0f, 0.0f, 0.0f);
        self->direction = {1.0f, 0.0f, 0.0f, 1.0f};
        self->Move(1.0f);
        self->field_0x6e8 = Vector3(1.0f, 0.0f, 1.0f);
        if (!SoundOf(self->sound)) {
            static UnkSoundDesc s_params;
            s_params.kind.field_0x0 = 0;
            s_params.path = g_unk_7172739498;
            s_params.field_0x38 = 0.3f;
            s_params.field_0x3c = 500.0f;
            s_params.field_0x40 = 5000.0f;
            s_params.field_0x44 = 0.1f;
            s_params.field_0x6c = true;
            s_params.field_0x6d = true;
            self->sound = fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->owner), &s_params, &g_empty_str_id,
                                        true, true, true);
        }
        break;
    }
    case 4:
        self->field_0x2520 = 0.0f;
        self->field_0x254c = false;
        self->vf_0x2b0(self->vf_0x2a8());
        self->SetAirborne(false);
        self->StopBoostEffect();
        self->StopMoving();
        break;
    case 5: {
        self->field_0x254c = false;
        self->vf_0x2b0(self->vf_0x2a8());
        self->SetAirborne(false);
        WeakHandle* handle = self->contact.object.ptr;
        base::math::Matrix44 xform =
            fn_7100d36a2c(reinterpret_cast<UnkShape*>(handle ? handle->target : nullptr));
        self->field_0x6f8 = atan2f(xform.m[5], xform.m[1]);
        break;
    }
    default:
        probe = true;
        break;
    }

    if (previous == 3)
        goto leave;
    goto done;
second_test:
    if (previous == 3) {
    leave:
        if (previous != self->mode) {
            fn_710114fe8c(self->owner->world, self->climb_def->name_hash, 0, 0);
            fn_7100d7c48c(self->owner, &g_unk_7172739498, 0.0f, 0.0f);
            self->sound = g_unk_7108b6c460;
        }
    }
done:
    if (probe) {
        if (previous != self->mode)
            self->StopMoving();
        fn_710093ed64(reinterpret_cast<UnkMorphBall_eb64*>(self));
    }
}


// Dots within this of zero snap to zero.
static inline f32 SnapNearAxis(f32 d) {
    return (d < 0.995f && d > -0.995f) ? 0.0f : d;
}

// The nearest of the four axes to a direction, with the direction's sign along it.
base::math::Vector3 fn_710094aab8(UnkMorphBall_aab8* self, base::math::Vector3 dir) {
    const f32 kDiagonal = 0x1.6a0358p-1f;  // about 1/sqrt(2)
    const Vector3 up(0.0f, 1.0f, 0.0f);
    const Vector3 right(1.0f, 0.0f, 0.0f);
    const Vector3 diagonal(kDiagonal, kDiagonal, 0.0f);
    const Vector3 antidiagonal(-kDiagonal, kDiagonal, 0.0f);

    f32 dot_up = SnapNearAxis(Dot(dir, up));
    f32 dot_right = SnapNearAxis(Dot(dir, right));
    f32 dot_diagonal = Dot(dir, diagonal);
    f32 dot_antidiagonal = Dot(dir, antidiagonal);

    f32 abs_up = __builtin_fabsf(dot_up);
    f32 abs_right = __builtin_fabsf(dot_right);
    f32 abs_diagonal = __builtin_fabsf(dot_diagonal);
    f32 abs_antidiagonal = __builtin_fabsf(dot_antidiagonal);

    f32 best = abs_up < abs_right ? abs_right : abs_up;
    best = best < abs_diagonal ? abs_diagonal : best;
    best = best < abs_antidiagonal ? abs_antidiagonal : best;

    Vector3 axis;
    f32 z;
    if (abs_up == best) {
        f32 sign = Sign(dot_up);
        axis.x = up.x * sign;
        axis.y = up.y * sign;
        z = up.z * sign;
    } else if (abs_right == best) {
        f32 sign = Sign(dot_right);
        axis.x = right.x * sign;
        axis.y = right.y * sign;
        z = right.z * sign;
    } else if (abs_diagonal == best) {
        f32 sign = Sign(dot_diagonal);
        axis.x = diagonal.x * sign;
        axis.y = diagonal.y * sign;
        z = diagonal.z * sign;
    } else if (!(abs_antidiagonal == best)) {
        // A direction that is not a number.
        axis = up;
        return axis;
    } else {
        f32 sign = Sign(dot_antidiagonal);
        axis.x = antidiagonal.x * sign;
        axis.y = antidiagonal.y * sign;
        axis.z = antidiagonal.z * sign;
        return axis;
    }
    axis.z = z;
    return axis;
}
