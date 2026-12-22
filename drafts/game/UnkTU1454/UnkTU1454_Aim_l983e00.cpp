// Unit 1454: reads the stick, fires a direction once it was held for the tunable's time, runs the state machine
// at +0xe0 with that input and sends the resulting parameters to the target. Names and layouts are placeholders.
#include <math.h>
#include "base/UnkCountedArray.h"
#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkTU1450.h"
#include "game/UnkTurnTarget_l983970.h"
#include "types.h"

struct UnkGrappleTunable_l983e00 {
    u8 pad_0x0[0x28];
    f32 field_0x28;
    f32 field_0x2c;
    u8 pad_0x30[0x50 - 0x30];
    f32 field_0x50;
    u8 pad_0x54[0x60 - 0x54];
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    f32 field_0x74;
    u8 pad_0x78[0x7c - 0x78];
    f32 holdTime;
};

static inline const UnkGrappleTunable_l983e00& GrappleTunable() {
    return reinterpret_cast<const UnkGrappleTunable_l983e00&>(g_unk_717273ba88);
}

struct UnkStick_l983e00 {
    u8 pad_0x0[0x9ec];
    f32 x;
    f32 y;
};

struct UnkInputOwner_l983e00 {
    u8 pad_0x0[0x1d8];
    UnkStick_l983e00* stick;
};

struct UnkLink_l983e00 {
    u8 pad_0x0[0x30];
    UnkInputOwner_l983e00* owner;
};

struct UnkTransformOwner_l983e00 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
};

struct UnkPair_l983e00 {
    f32 x, y;
};

struct UnkAim_l983e00 {
    f32 field_0x0;
    f32 field_0x4;
    base::math::CVector3D field_0x8;
    base::math::CVector3D field_0x14;
    f32 field_0x20;
    f32 field_0x24;
    base::math::CVector3D field_0x28;
    UnkPair_l983e00 field_0x34;
    UnkPair_l983e00 field_0x3c;
    f32 field_0x44;
    UnkPair_l983e00 field_0x48;

    UnkAim_l983e00() {}
    UnkAim_l983e00(const UnkAim_l983e00& o)
        : field_0x0(o.field_0x0),
          field_0x4(o.field_0x4),
          field_0x8(o.field_0x8),
          field_0x14(o.field_0x14),
          field_0x20(o.field_0x20),
          field_0x24(o.field_0x24),
          field_0x28(o.field_0x28),
          field_0x34(o.field_0x34),
          field_0x3c(o.field_0x3c),
          field_0x44(o.field_0x44),
          field_0x48(o.field_0x48) {}
};
static_assert(sizeof(UnkAim_l983e00) == 0x50, "layout");

struct UnkStickState_l983e00 {
    s32 direction;
    f32 x;
    s32 fired;
};

struct UnkStepInput_l983e00 {
    UnkStickState_l983e00 stick;
    UnkAim_l983e00 aim;
    const UnkTurnTarget_l983970* target;

    UnkStepInput_l983e00(const UnkStickState_l983e00& stick_, const UnkAim_l983e00& aim_,
                         const UnkTurnTarget_l983970* target_)
        : stick(stick_), aim(aim_), target(target_) {}
};

struct UnkMachine_l983e00;

struct UnkState_l983e00 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous);
    virtual void OnExit(s32 next);
    virtual void Update(UnkStepInput_l983e00& input);

    UnkMachine_l983e00* machine;
    u32 id;
};

struct UnkGrappleState_l983e00 : UnkState_l983e00 {};

struct UnkMachine_l983e00 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkState_l983e00* previous, UnkState_l983e00* next);
    virtual void OnExited(UnkState_l983e00* current, UnkState_l983e00* next);

    void* owner;
    UnkState_l983e00* current;
    UnkState_l983e00* previous;
    base::UnkCountedArray<UnkGrappleState_l983e00*, 0x10> states;
    u32 pending;
    bool busy;

    UnkGrappleState_l983e00* Find(u32 id) {
        for (UnkGrappleState_l983e00 **it = states.begin(), **end = states.end(); it != end; ++it) {
            if ((*it)->id == id)
                return *it;
        }
        return nullptr;
    }

    __attribute__((always_inline)) void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkGrappleState_l983e00* next = Find(id);
        if (!next && id != 0)
            return;
        if (current) {
            current->OnExit(id);
            OnExited(current, next);
        }
        previous = current;
        current = next;
        if (next) {
            next->OnEnter(previous ? previous->id : 3);
            OnEntered(previous, next);
        }
    }

    __attribute__((always_inline)) void ApplyPending() {
        if (pending < 3) {
            SwitchTo(pending);
            pending = 3;
        }
    }

    u32 CurrentId() const { return current ? current->id : 3; }

    __attribute__((always_inline)) void Update(UnkStepInput_l983e00& input) {
        busy = true;
        ApplyPending();
        for (s32 i = 0; i < 10 && current; ++i) {
            current->Update(input);
            if (pending == 3)
                break;
            ApplyPending();
        }
        busy = false;
    }
};
static_assert(sizeof(UnkMachine_l983e00) == 0xb0, "layout");

struct UnkTarget_l983e00 {
    u8 pad_0x0[0x8];
    void* target;
};

struct UnkParams_l983e00 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
};

struct UnkTurnSelf_l98475c {
    u8 pad_0x0[0x8];
    UnkTarget_l983e00* link;
    u8 pad_0x10[0xe0 - 0x10];
    UnkMachine_l983e00 machine;  // 0xe0
    u8 pad_0x190[0x3c8 - 0x190];
    s32 field_0x3c8;
    u8 pad_0x3cc[0x3d4 - 0x3cc];
    s32 heldDirection;
    s32 mode;
    bool armed;
    u8 pad_0x3dd[0x3e0 - 0x3dd];
    f32 heldTime;
    u8 pad_0x3e4[0x3f0 - 0x3e4];
    bool field_0x3f0;

    void ResetHold() {
        heldTime = 0.0f;
        heldDirection = 0;
    }
};
static_assert(__builtin_offsetof(UnkTurnSelf_l98475c, field_0x3f0) == 0x3f0, "layout");

UnkAim_l983e00 fn_71009842e4(UnkTurnSelf_l98475c* self, const base::math::Vector3& position, f32 stickX);
void fn_710098475c(UnkTurnSelf_l98475c* self, UnkNoArg, UnkNoArg, UnkTurnTarget_l983970* target);
void fn_710099c364(void* object, UnkTurnTarget_l983970* target, const UnkParams_l983e00& params, bool flag);

static inline UnkStickState_l983e00 ReadStick(const UnkStick_l983e00* stick) {
    UnkStickState_l983e00 state = {0, 0.0f, 0};
    if (stick) {
        state.x = stick->x;
        if (stick->y < -0.5f)
            state.direction = 2;
        else if (stick->y > 0.5f)
            state.direction = 1;
    }
    return state;
}

// Counts the held direction up and fires it once it was held for the tunable's time.
static inline void StepHold(UnkTurnSelf_l98475c* self, UnkStickState_l983e00& state, f32 delta,
                            const UnkGrappleTunable_l983e00& tunable) {
    if (!(state.direction == 1 && self->field_0x3f0) &&
        (self->heldDirection == 0 ? self->armed : self->heldDirection == state.direction)) {
        f32 time = delta + self->heldTime;
        self->armed = false;
        self->heldDirection = state.direction;
        self->heldTime = time;
        if (time >= tunable.holdTime) {
            state.fired = state.direction;
            self->ResetHold();
        }
    } else {
        self->ResetHold();
    }
}

static inline UnkAim_l983e00 AimFrom(UnkTurnSelf_l98475c* self, f32 stickX) {
    UnkTransformOwner_l983e00* owner = reinterpret_cast<UnkTransformOwner_l983e00*>(
        fn_710097f1b8(reinterpret_cast<UnkUnit1452_b56*>(self)));
    const base::math::Matrix44& transform = owner->transform;
    return fn_71009842e4(self, base::math::Vector3(transform.m[3], transform.m[7], transform.m[11]), stickX);
}

// CLEANUP(steering): always_inline: SwitchTo is expanded at both of its call sites
void fn_7100983e00(UnkTurnSelf_l98475c* self, UnkTurnTarget_l983970* target) {
    UnkStick_l983e00* stick = reinterpret_cast<UnkLink_l983e00*>(
                                  fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)))->owner->stick;
    const UnkGrappleTunable_l983e00& tunable = GrappleTunable();

    UnkStickState_l983e00 state = ReadStick(stick);

    if (state.direction == 0) {
        self->armed = true;
        self->ResetHold();
    } else if (fabsf(state.x) < 0.35f) {
        StepHold(self, state, target->field_0x0, tunable);
    } else {
        self->ResetHold();
    }

    UnkAim_l983e00 aim = AimFrom(self, state.x);
    UnkStepInput_l983e00 input(state, aim, target);
    self->machine.Update(input);
    fn_710098475c(self, UnkNoArg(), UnkNoArg(), target);

    void* object = self->link ? self->link->target : nullptr;
    u32 stateId = self->machine.CurrentId();
    UnkParams_l983e00 params = {};
    params.field_0x0 = tunable.field_0x74;
    params.field_0x8 = self->mode == 1 ? tunable.field_0x28 : tunable.field_0x2c;
    params.field_0xc = tunable.field_0x50;
    switch (self->mode) {
    case 1:
        params.field_0x4 = tunable.field_0x60;
        break;
    case 2:
        if (stateId == 1) {
            params.field_0x4 = tunable.field_0x64;
        } else {
            params.field_0x4 = tunable.field_0x68;
            if (state.direction == 2)
                params.field_0x4 = tunable.field_0x6c;
            else if (self->field_0x3c8 == 1)
                params.field_0x4 = 0.0f;
        }
        break;
    }
    params.field_0x10 = tunable.field_0x70;
    fn_710099c364(object, target, params, true);
}
