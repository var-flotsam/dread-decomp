// Unit 437 (CAimComponent): reads the aim's input for this update: the stick's direction and angle, turned
// against the way the owner faces where the limits allow it, the aim button's events and the smoothed
// direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cmath>

#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/ActionInput.h"
#include "game/CInputComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFloatList_b46a1.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU39.h"
#include "game/UnkTU437.h"
#include "reflected/CCharClassBackAimSnapsToVerticalAxisTrack.h"
#include "reflected/CCharClassIgnoreAimPressedTrack.h"
#include "reflected/CCharClassLockAnalogInputAngTrack.h"
#include "reflected/CCharClassTurnTrack.h"
#include "types.h"

struct UnkAim_l34eb70;
struct UnkAimCtrl_l3525a4;
u32 fn_71009e0db0(char* p0);

struct UnkInputView_l344904 {
    u8 pad_0x0[0x9ec];
    AnalogInput move;  // 0x9ec
};

struct UnkAimMovement_l344904 {
    u8 pad_0x0[0x58];
    base::math::CVector3D facing;  // 0x58
};

struct UnkAimOwner_l344904 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 matrix;  // 0x38
    u8 pad_0x78[0x1d8 - 0x78];
    UnkInputView_l344904* input;  // 0x1d8
    u8 pad_0x1e0[0x10];
    UnkAimMovement_l344904* movement;  // 0x1f0
    u8 pad_0x1f8[0x10];
    void* player;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkAimOwner_l344904, input) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkAimOwner_l344904, animation) == 0x220, "layout");

struct UnkAimState_l344904 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkAim_l344904 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l344904* owner;  // 0x30
    u8 pad_0x38[0x18];
    UnkAimState_l344904* state;  // 0x50
    u8 pad_0x58[0x2b8 - 0x58];
    f32 field_0x2b8;
    f32 side;  // 0x2bc: the way the owner looks, 1 or -1
    u8 pad_0x2c0[0x31c - 0x2c0];
    u32 event_count;           // 0x31c
    const ActionEvent* events;  // 0x320
    u8 pad_0x328[0x8];
    AnalogInput input;  // 0x330
    f32 angle;          // 0x33c: up from the horizontal
    u8 pad_0x340[0x4];
    bool reversed;  // 0x344
    bool easing;    // 0x345: the stick is on its way back, so the last input is kept
    u8 pad_0x346[0x2];
    base::math::CVector2D direction;       // 0x348: smoothed
    base::math::CVector2D last_direction;  // 0x350
    u8 pad_0x358[0x4];
    f32 release_time;  // 0x35c
    bool held;         // 0x360
    bool pressed;      // 0x361
    bool field_0x362;
    u8 pad_0x363[0x5];
    UnkFloatList_b46a1 upper_limit;  // 0x368
    u8 pad_0x368[0xb0 - sizeof(UnkFloatList_b46a1)];
    UnkFloatList_b46a1 lower_limit;  // 0x418
    u8 pad_0x418[0xb0 - sizeof(UnkFloatList_b46a1)];
    bool has_limits;  // 0x4c8
    u8 pad_0x4c9[0x670 - 0x4c9];
    f32 field_0x670;
    u8 pad_0x674[0x8];
    f32 field_0x67c;
    u8 pad_0x680[0x68];
    u8 field_0x6e8[0xb0];  // a timer
    u8 field_0x798[0x8];   // a timer
};
static_assert(__builtin_offsetof(UnkAim_l344904, event_count) == 0x31c, "layout");
static_assert(__builtin_offsetof(UnkAim_l344904, input) == 0x330, "layout");
static_assert(__builtin_offsetof(UnkAim_l344904, lower_limit) == 0x418, "layout");
static_assert(__builtin_offsetof(UnkAim_l344904, has_limits) == 0x4c8, "layout");
static_assert(__builtin_offsetof(UnkAim_l344904, field_0x798) == 0x798, "layout");

struct UnkAimTunable_l344904 {
    u8 pad_0x0[0xa8];
    f32 upper_limit;  // 0xa8
    u8 pad_0xac[0xc];
    f32 lower_limit;  // 0xb8
};

static const u64 kActionTrack_l344904 = 0xf4061ff25a2163d6;

static inline const UnkAimTunable_l344904& Tunable_l344904() {
    return reinterpret_cast<const UnkAimTunable_l344904&>(g_tunable_aim);
}

static inline void Clear_l344904(AnalogInput& input) {
    input.direction.x = 0.0f;
    input.direction.y = 0.0f;
    input.amount = 0.0f;
}

// Whether `a` lies within `range` of `b`.
static inline bool IsWithin_l344904(f32 a, f32 b, f32 range) {
    return a - range <= b && a + range >= b;
}

static inline f32 Sign_l344904(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

// Moves from one value to another, faster the farther apart they are.
static inline f32 Approach_l344904(f32 from, f32 to, f32 dt) {
    f32 t = dt * 24.0f * (fabsf(from - to) * 0.5f * 0.7f + 0.3f);
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 kept = from * (1.0f - t);
    return to * t + kept;
}

// How far the direction points along the way the matrix faces.
static inline f32 AlongFacing_l344904(const base::math::Matrix44& matrix, const base::math::CVector2D& direction) {
    base::math::CVector2D facing;
    const base::math::Matrix44& m = fn_710002614c(&matrix);
    base::math::Vector3 forward(m.m[2], m.m[6], m.m[10]);
    fn_710007b430(&facing, reinterpret_cast<const base::math::CVector3D*>(&forward));
    return direction.x * facing.x + direction.y * facing.y;
}

void fn_7100344904(UnkAim_l34eb70* self_, f32 dt) {
    UnkAim_l344904* self = reinterpret_cast<UnkAim_l344904*>(self_);
    UnkAimCtrl_l3525a4* ctrl = reinterpret_cast<UnkAimCtrl_l3525a4*>(self);
    UnkInputView_l344904* input = self->owner->input;
    bool was_held = self->held;
    self->held = false;
    self->pressed = false;
    self->direction = base::math::CVector2D();

    if (input) {
        AnalogInput move = input->move;
        if (fn_710117b348(self->owner->animation, CCharClassLockAnalogInputAngTrack::refl_GetClass()))
            move = self->input;
        bool easing = false;
        if (!self->easing && !IsNear(move.amount, 0.0f)) {
            bool same = IsNear(move.amount, self->input.amount);
            if (!(self->input.amount < move.amount) && !same &&
                !(move.direction.x * self->input.direction.x + move.direction.y * self->input.direction.y <= 0.0f))
                easing = true;
        }
        if (!easing)
            self->input = move;
        self->easing = easing;
    }

    if (fn_710002fb70(self->field_0x798))
        Clear_l344904(self->input);
    self->angle = atan2f(self->input.direction.y, fabsf(self->input.direction.x));
    self->reversed = false;

    void* player = self->owner->player;
    if (player && !IsNear(self->input.amount, 0.0f) && !(self->state && self->state->kind == 2) &&
        !fn_71009e12d0(player)) {
        base::math::CVector2D facing;
        fn_710007b430(&facing, &self->owner->movement->facing);
        f32 along = self->input.direction.x * facing.x + self->input.direction.y * facing.y;
        u32 keeps_side = fn_71009e0db0(static_cast<char*>(self->owner->player));
        f32 upper = fn_7100030dec(&self->upper_limit);
        f32 lower = fn_7100030dec(&self->lower_limit);
        bool has_limits = self->has_limits;
        if (along < 0.0f && !(keeps_side & 1)) {
            if (has_limits ? self->angle <= upper && self->angle >= lower
                           : self->angle <= Tunable_l344904().upper_limit && self->angle >= Tunable_l344904().lower_limit) {
                facing.x = -facing.x;
                facing.y = -facing.y;
                along = -along;
                self->reversed = true;
            }
        }

        if (fn_710117b348(self->owner->animation, CCharClassTurnTrack::refl_GetClass())) {
            self->input.direction.x = fabsf(self->input.direction.x) * facing.x;
        } else if (along < 0.0f && !(self->state && self->state->kind == 3)) {
            if (fn_710117b348(self->owner->animation, CCharClassBackAimSnapsToVerticalAxisTrack::refl_GetClass()) &&
                (has_limits ? self->angle >= upper || self->angle <= lower
                            : self->angle >= Tunable_l344904().upper_limit ||
                                  self->angle <= Tunable_l344904().lower_limit)) {
                self->input.direction.x = 0.0f;
                self->input.direction.y = self->input.amount * Sign_l344904(self->input.direction.y);
            } else {
                Clear_l344904(self->input);
            }
        }
        self->angle = atan2f(self->input.direction.y, fabsf(self->input.direction.x));
    }

    if (!IsNear(self->input.amount, 0.0f) && self->field_0x67c < 0.2f &&
        fn_710117ae38(self->owner->animation, 0xe44e8c50e893562a, false) &&
        AlongFacing_l344904(self->owner->matrix, self->input.direction) < 0.0f) {
        base::math::Vector3 point = base::math::Vector3(0.0f, 0.0f, 0.0f);
        if (!fn_71003451c8(ctrl, &point)) {
            f32 angle = fn_7100345464(ctrl, true);
            if (IsWithin_l344904(angle, 0.0f, 30.0f)) {
                UnkSendAction(self->owner->animation, 0x77524a2f49e86d76, kActionTrack_l344904, 0,
                              base::global::timeline::AllLayers().bits);
            } else {
                self->field_0x670 = angle;
                UnkSendAction(self->owner->animation, 0xce302f5ecc6dd2da, kActionTrack_l344904, 0,
                              base::global::timeline::AllLayers().bits);
            }
            self->side = -self->side;
        }
    }

    if (!input || fn_710087238c(reinterpret_cast<UnkInputComponent*>(input))) {
        self->event_count = 0;
        return;
    }

    for (u32 i = 0; i < self->event_count; ++i) {
        const ActionEvent& event = self->events[i];
        switch (event.phase) {
        case 1:
            if (static_cast<u32>(event.action) == 0x40)
                self->pressed = true;
            break;
        case 2:
            if (static_cast<u32>(event.action) == 0x40)
                self->held = true;
            break;
        }
    }
    self->event_count = 0;

    if (fn_710002fb70(self->field_0x6e8))
        self->held = true;
    if ((self->pressed || self->held) && self->owner->player)
        fn_71009eaa88(self->owner->player);

    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && fn_710117b348(animation, CCharClassIgnoreAimPressedTrack::refl_GetClass())) {
        if (self->pressed)
            self->field_0x362 = true;
        else if (!self->held)
            self->field_0x362 = false;
    } else {
        self->field_0x362 = false;
    }

    self->direction.x = Approach_l344904(self->last_direction.x, self->input.direction.x, dt);
    self->direction.y = Approach_l344904(self->last_direction.y, self->input.direction.y, dt);
    self->last_direction.x = self->direction.x;
    self->last_direction.y = self->direction.y;

    if (was_held && !self->held) {
        self->release_time = g_unk_7101d47310->field_0x2444;
        if (!(self->state && self->state->kind == 3))
            self->field_0x2b8 = 0.0f;
    }
}
