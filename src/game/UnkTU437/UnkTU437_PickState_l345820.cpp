// Unit 437 (CAimComponent): picks the state the aim should move to from `current`: 1 with the aim free, 2 with
// the button held, 3 on the target, 0 for none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cmath>

#include "base/CountedRef.h"
#include "base/UnkAim.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/IsNear.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CFrozenComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkAimTunable.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU39.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "reflected/CCharClassAnalogAimActionTrack.h"
#include "reflected/CCharClassAnalogAimTrack.h"
#include "reflected/CCharClassAttackFailTrack.h"
#include "reflected/CCharClassAutoLockOnForbiddenTrack.h"
#include "reflected/CCharClassCanBeGrabbedTrack.h"
#include "reflected/CCharClassCrazyTrack.h"
#include "reflected/CCharClassIgnoreAimPressedTrack.h"
#include "reflected/CCharClassIgnoreAimTrack.h"
#include "reflected/CCharClassMaintainAnalogTrack.h"
#include "reflected/CCharClassPushTrack.h"
#include "types.h"

struct UnkAim_l347540;

// A direction, copied word by word.
struct UnkDirection_l345820 {
    f32 x;
    f32 y;

    UnkDirection_l345820(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkDirection_l345820(const UnkDirection_l345820& other) { *this = other; }
    UnkDirection_l345820& operator=(const UnkDirection_l345820& other) {
        reinterpret_cast<u32&>(x) = reinterpret_cast<const u32&>(other.x);
        reinterpret_cast<u32&>(y) = reinterpret_cast<const u32&>(other.y);
        return *this;
    }
};

struct UnkAimInput_l345820 {
    u8 pad_0x0[0x9ec];
    UnkDirection_l345820 direction;  // 0x9ec
    f32 amount;                      // 0x9f4
};

struct UnkAimPlayer_l345820 {
    u8 pad_0x0[0x7e4];
    bool field_0x7e4;
    u8 pad_0x7e5[0x233c - 0x7e5];
    f32 side;  // 0x233c
};

struct UnkAimGun_l345820 {
    u8 pad_0x0[0x130];
    u8 firing;  // 0x130
};

// What the aim asks its target before it locks on.
struct UnkAimLock_l345820 {
    u8 pad_0x0[0x70];
    u32 field_0x70;
    u8 pad_0x74[0x4];
    f32 field_0x78;
};

struct UnkAimActor_l345820 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x1b8 - 0x48];
    UnkAimLock_l345820* lock;  // 0x1b8
    u8 pad_0x1c0[0x18];
    UnkAimInput_l345820* input;  // 0x1d8
    u8 pad_0x1e0[0x10];
    UnkGroundPlayer_b52* movement;  // 0x1f0
    u8 pad_0x1f8[0x10];
    UnkAimPlayer_l345820* player;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x80];
    UnkAimGun_l345820* gun;  // 0x2a8
    u8 pad_0x2b0[0x18];
    UnkFrostbiteComponent* frozen;  // 0x2c8
};
static_assert(__builtin_offsetof(UnkAimActor_l345820, player) == 0x208, "layout");
static_assert(__builtin_offsetof(UnkAimActor_l345820, frozen) == 0x2c8, "layout");

// A counted holder of the target.
struct UnkAimHeld_l345820 {
    u8 pad_0x0[0x10];
    UnkAimActor_l345820* actor;  // 0x10
};

struct UnkAimTunable_l345820 {
    u8 pad_0x0[0x70];
    f32 field_0x70;
};

struct UnkMovementTunable_l345820 {
    u8 pad_0x0[0x3c];
    bool field_0x3c;
};

struct UnkAim_l345820 {
    u8 pad_0x0[0x30];
    UnkAimActor_l345820* owner;  // 0x30
    u8 pad_0x38[0x2b0 - 0x38];
    UnkAimTunable_l345820* tunable;  // 0x2b0
    f32 angle;                       // 0x2b8
    u8 pad_0x2bc[0x360 - 0x2bc];
    bool held;     // 0x360
    bool pressed;  // 0x361
    bool field_0x362;
    u8 pad_0x363[0x580 - 0x363];
    f32 aim_angle;  // 0x580
    u8 pad_0x584[0x680 - 0x584];
    UnkAimHeld_l345820* target;  // 0x680
    u8 pad_0x688[0x798 - 0x688];
    u8 field_0x798[0x8];  // a timer
};
static_assert(__builtin_offsetof(UnkAim_l345820, tunable) == 0x2b0, "layout");
static_assert(__builtin_offsetof(UnkAim_l345820, aim_angle) == 0x580, "layout");
static_assert(__builtin_offsetof(UnkAim_l345820, field_0x798) == 0x798, "layout");

// The aim record that fn_71003460ec fills in, all zero at first.
struct UnkAimRecord_l345820 {
    u64 field_0x0 = 0;
    u64 field_0x8[2] = {};
    u64 field_0x18[2] = {};
    u64 field_0x28[2] = {};
    u32 field_0x38 = 0;
    base::global::CStrId name;  // 0x40
    base::RefCounted* ref = nullptr;  // 0x48
    u64 field_0x50[10] = {};
    u32 field_0xa0 = 0;

    UnkAimRecord_l345820() : name(g_empty_text, true) {}
    ~UnkAimRecord_l345820() {
        if (base::RefCounted* p = ref) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};
static_assert(__builtin_offsetof(UnkAimRecord_l345820, name) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkAimRecord_l345820, field_0xa0) == 0xa0, "layout");

// A track that fills a request in.
struct UnkAimRequestTrack_l345820 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

static const u64 kActionTrack_l345820 = 0xf4061ff25a2163d6;

static inline bool HasTrack_l345820(UnkAnimationComponent* animation, const base::reflection::CClass* cls) {
    return fn_710117b348(animation, cls);
}

// Whether `a` lies within `range` of `b`.
static inline bool IsWithin_l345820(f32 a, f32 b, f32 range) {
    return a - range <= b && a + range >= b;
}

static inline f32 Sign_l345820(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline UnkAimActor_l345820* Target_l345820(const UnkAim_l345820* self) {
    return self->target ? self->target->actor : nullptr;
}

static inline ActionInsertRequest PickRequest_l345820(UnkAim_l345820* self, u32* kind) {
    return fn_7100346c38(reinterpret_cast<UnkAimUpdate_l351830*>(self), kind, 0, nullptr);
}

static inline bool IsPlaying_l345820(UnkAnimationComponent* animation, const ActionInsertRequest& request) {
    return fn_710117ae38(animation, request.action, false);
}

// Whether the action track would take the action, with the flags by value.
inline bool CanSend_l345820(UnkAnimationComponent* animation, s64 action, UnkFlags_7101176ea8 flags) {
    return fn_7101178394(reinterpret_cast<UnkAnimComponent_ovb0009*>(animation), kActionTrack_l345820,
                         reinterpret_cast<void*>(action), &flags.value);
}

// Whether the aim keeps its target; the last word is fn_7100d7b184's.
static inline bool KeepsLock_l345820(UnkAim_l345820* self) {
    UnkAimActor_l345820* target = Target_l345820(self);
    if (!target)
        return false;
    UnkAimLock_l345820* lock = target->lock;
    if (!lock || lock->field_0x78 > self->tunable->field_0x70)
        return true;
    UnkAnimationComponent* target_animation = target->animation;
    if (target_animation && lock->field_0x70 != 2) {
        bool helpless = HasTrack_l345820(target_animation, CCharClassCrazyTrack::refl_GetClass()) ||
                        HasTrack_l345820(target_animation, CCharClassPushTrack::refl_GetClass()) ||
                        HasTrack_l345820(target_animation, CCharClassCanBeGrabbedTrack::refl_GetClass()) ||
                        HasTrack_l345820(target_animation, CCharClassAttackFailTrack::refl_GetClass());
        if (!(helpless && !HasTrack_l345820(target_animation, CCharClassAutoLockOnForbiddenTrack::refl_GetClass())) &&
            !fn_710002fb70(self->field_0x798)) {
            UnkFrostbiteComponent* frozen = self->target->actor->frozen;
            if (!frozen || !fn_71007f9f20(frozen) || fn_71007f9fd0(frozen))
                return true;
        }
    }
    return fn_7100d7b184(reinterpret_cast<UnkBossOwner_b49*>(Target_l345820(self)));
}

u32 fn_7100345820(UnkAim_l347540* self_, u32 current, bool forced) {
    UnkAim_l345820* self = reinterpret_cast<UnkAim_l345820*>(self_);
    if (current == 4)
        return 0;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return 0;

    u32 kind = 0;
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    bool ignores_aim = fn_71010d1598(self->owner->movement) ||
                       HasTrack_l345820(animation, CCharClassIgnoreAimTrack::refl_GetClass());
    bool ignores_button = HasTrack_l345820(animation, CCharClassIgnoreAimPressedTrack::refl_GetClass());
    bool aims = HasTrack_l345820(animation, CCharClassAnalogAimTrack::refl_GetClass());
    if (ignores_aim && (current != 3 || !aims))
        return 1;

    UnkAimInput_l345820* input = self->owner->input;
    f32 amount = input ? input->amount : 0.0f;
    UnkDirection_l345820 direction = input ? input->direction : UnkDirection_l345820(0.0f, 0.0f);
    if (fn_710002fb70(self->field_0x798))
        direction = UnkDirection_l345820(0.0f, 0.0f);

    if (current == 3) {
        u32 next = 1;
        if (self->held)
            next = self->aim_angle > 1.5707964f && self->aim_angle < 4.712389f ? 1 : 2;
        UnkTrackQuery query = {CCharClassAnalogAimTrack::refl_GetClass(), nullptr, -1.0f};
        fn_710117b08c(animation, &query);
        if (!query.result && !forced)
            return 1;
        if (!Target_l345820(self))
            return next;

        f32 angle = IsNear(amount, 0.0f) ? 0.0f : atan2f(direction.y, fabsf(direction.x));
        bool leaves;
        UnkAimPlayer_l345820* player = self->owner->player;
        if (player && Sign_l345820(player->side) == Sign_l345820(direction.x)) {
            leaves = angle > g_tunable_aim.field_0xa8 || angle < g_tunable_aim.field_0xb8;
        } else if (IsWithin_l345820(direction.x, 0.0f, 0.1f) && IsWithin_l345820(direction.y, 0.0f, 0.1f)) {
            leaves = false;
        } else {
            leaves = true;
        }

        UnkTrackQuery action_query = {CCharClassAnalogAimActionTrack::refl_GetClass(), nullptr, -1.0f};
        fn_710117b08c(animation, &action_query);
        if (action_query.result) {
            ActionInsertRequest action_request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                               base::global::timeline::AllLayers().bits);
            reinterpret_cast<UnkAimRequestTrack_l345820*>(action_query.result)->vf_0x18(&action_request);
            if (action_request.action != -1 && !IsPlaying_l345820(animation, action_request))
                CAnimationComponent_SendActionRequestRecordToTrack(
                    reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                    reinterpret_cast<const UnkRequest_7101176ea8*>(&action_request), kActionTrack_l345820);
        }

        if (leaves) {
            u8 firing = self->owner->gun->firing;
            bool drops;
            if (self->held || firing) {
                drops = firing == 0;
                UnkAimRecord_l345820 record;
                f32 to = fn_71003460ec(reinterpret_cast<UnkAimUpdate_b49*>(self), &record, 0x17, -1.0f);
                if (to < 0.0f)
                    to += 6.2831855f;
                fn_710007a170(reinterpret_cast<UnkAim*>(&to), self->angle);
                drops &= !IsWithin_l345820(to, self->angle, 0.3f);
            } else {
                const CCharClassAnalogAimTrack* track = static_cast<const CCharClassAnalogAimTrack*>(query.result);
                drops = !track || track->eAbortAnalogAimInput == CCharClassAnalogAimTrack::EAbortAnalogAimInput::Any ||
                        (track->eAbortAnalogAimInput == CCharClassAnalogAimTrack::EAbortAnalogAimInput::Back &&
                         (self->target->actor->x - self->owner->x) * direction.x < 0.0f);
            }
            if (drops)
                return self->held ? 2 : 1;
        }

        return KeepsLock_l345820(self) ? next : 0;
    }

    if (ignores_button && !self->pressed && !self->field_0x362 && !self->owner->gun->firing)
        return 0;
    UnkAimActor_l345820* target = Target_l345820(self);
    if (target && target->lock && target->lock->field_0x78 <= self->tunable->field_0x70) {
        if (current == 2)
            return 3;
        request = PickRequest_l345820(self, &kind);
        if (request.action != -1 && (IsPlaying_l345820(animation, request) ||
                                     CanSend_l345820(animation, request.action, request.insertFlags.bits)))
            return 3;
    }
    if (!self->held)
        return !HasTrack_l345820(animation, CCharClassMaintainAnalogTrack::refl_GetClass());
    if (current == 2)
        return !HasTrack_l345820(animation, CCharClassAnalogAimTrack::refl_GetClass());
    if (request.action == -1)
        request = PickRequest_l345820(self, &kind);
    if (!CanSend_l345820(animation, request.action, request.insertFlags.bits) &&
        !IsPlaying_l345820(animation, request))
        return 1;
    if (self->owner->player && self->owner->player->field_0x7e4)
        return reinterpret_cast<const UnkMovementTunable_l345820&>(g_tunable_player_movement).field_0x3c ? 2 : 1;
    return 2;
}
