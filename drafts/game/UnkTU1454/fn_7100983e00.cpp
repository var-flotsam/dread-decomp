// Unit 1454 (tools/tu_map.py): fn_7100983e00 reads the vertical stick, fires a direction once it was held for
// the tunable's time, runs the state machine at +0xe0 (up to ten updates) with that input and sends the
// resulting parameters to the target. Names and layouts are placeholders.
#include <math.h>
#include "base/UnkNoArg.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkTU1450.h"
#include "types.h"

// CSamusGrappleMovementState::CTunableSamusGrappleMovementState, the tunable g_unk_717273ba88 is.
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

struct UnkVec3_l983e00 {
    f32 x, y, z;
};

struct UnkTransformOwner_l983e00 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0x54 - 0x48];
    f32 y;
    u8 pad_0x58[0x64 - 0x58];
    f32 z;
};

struct UnkAim_l983e00 {
    f32 values[20];
};

struct UnkStickState_l983e00 {
    s32 direction;
    f32 x;
    s32 fired;
};

struct UnkStepInput_l983e00 {
    UnkStickState_l983e00 stick;
    UnkAim_l983e00 aim;
    const f32* dt;
};

struct UnkMachine_l983e00;

struct UnkState_l983e00 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous);
    virtual void OnExit(s32 next);
    virtual void Update(UnkStepInput_l983e00* input);

    UnkMachine_l983e00* machine;
    u32 id;
};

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
    u32 count;
    u32 states[0x20];  // UnkState_l983e00* entries, 4-byte aligned
    u32 pending;
    bool busy;
    u8 pad_0xa9[0xb0 - 0xa9];

    UnkState_l983e00** States() { return reinterpret_cast<UnkState_l983e00**>(states); }

    // Looks up the registered state with `id`.
    bool Find(u32 id, UnkState_l983e00*& out) {
        UnkState_l983e00** p = States();
        UnkState_l983e00** end = p + count;
        while (p != end && (*p)->id != id)
            ++p;
        if (p == end)
            return false;
        out = *p;
        return out != nullptr;
    }

    // Switches to state `id`; id 0 with no such state leaves the machine without a state.
    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkState_l983e00* next = nullptr;
        bool found = Find(id, next);
        if (!found && id != 0)
            return;
        if (current) {
            current->OnExit(id);
            OnExited(current, next);
        }
        previous = current;
        current = next;
        if (found) {
            next->OnEnter(previous ? previous->id : 3);
            OnEntered(previous, next);
        }
    }

    void ApplyPending() {
        if (pending < 3) {
            SwitchTo(pending);
            pending = 3;
        }
    }

    u32 CurrentId() { return current ? current->id : 3; }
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

struct Unk_l983e00 {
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
};
static_assert(__builtin_offsetof(Unk_l983e00, field_0x3f0) == 0x3f0, "layout");

UnkAim_l983e00 fn_71009842e4(Unk_l983e00* self, const UnkVec3_l983e00* position, f32 stickX);
void fn_710098475c(Unk_l983e00* self, UnkNoArg, UnkNoArg, const f32* dt);
void fn_710099c364(void* target, const f32* dt, const UnkParams_l983e00* params, bool flag);

// The aim for the owner's position and the stick's horizontal value.
inline UnkAim_l983e00 AimFrom(Unk_l983e00* self, f32 stickX) {
    UnkTransformOwner_l983e00* owner =
        reinterpret_cast<UnkTransformOwner_l983e00*>(fn_710097f1b8(reinterpret_cast<UnkUnit1452_b56*>(self)));
    UnkVec3_l983e00 position = {owner->x, owner->y, owner->z};
    return fn_71009842e4(self, &position, stickX);
}

void fn_7100983e00(Unk_l983e00* self, const f32* dt) {
    UnkStick_l983e00* stick =
        reinterpret_cast<UnkLink_l983e00*>(fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)))->owner->stick;
    const UnkGrappleTunable_l983e00& tunable = GrappleTunable();

    UnkStickState_l983e00 state = {0, 0.0f, 0};
    if (stick) {
        state.x = stick->x;
        if (stick->y < -0.5f)
            state.direction = 2;
        else if (stick->y > 0.5f)
            state.direction = 1;
    }

    bool counting = false;
    if (state.direction == 0) {
        self->armed = true;
    } else if (fabsf(state.x) < 0.35f && !(state.direction == 1 && self->field_0x3f0)) {
        counting = self->heldDirection == 0 ? self->armed : self->heldDirection == state.direction;
    }
    if (counting) {
        f32 time = *dt + self->heldTime;
        self->armed = false;
        self->heldDirection = state.direction;
        self->heldTime = time;
        if (!(time < tunable.holdTime)) {
            state.fired = state.direction;
            self->heldTime = 0.0f;
            self->heldDirection = 0;
        }
    } else {
        self->heldTime = 0.0f;
        self->heldDirection = 0;
    }

    UnkAim_l983e00 aim = AimFrom(self, state.x);
    UnkStepInput_l983e00 input = {state, aim, dt};

    UnkMachine_l983e00& machine = self->machine;
    machine.busy = true;
    machine.ApplyPending();
    for (s32 i = 0; i < 10; ++i) {
        UnkState_l983e00* state = machine.current;
        if (!state)
            break;
        state->Update(&input);
        if (machine.pending == 3)
            break;
        machine.ApplyPending();
    }
    machine.busy = false;
    fn_710098475c(self, UnkNoArg(), UnkNoArg(), dt);

    void* target = self->link ? self->link->target : nullptr;
    u32 stateId = machine.CurrentId();
    UnkParams_l983e00 params = {};
    params.field_0x0 = tunable.field_0x74;
    params.field_0x8 = self->mode == 1 ? tunable.field_0x28 : tunable.field_0x2c;
    params.field_0xc = tunable.field_0x50;
    if (self->mode == 2) {
        if (stateId == 1) {
            params.field_0x4 = tunable.field_0x64;
        } else {
            params.field_0x4 = tunable.field_0x68;
            if (state.direction == 2)
                params.field_0x4 = tunable.field_0x6c;
            else if (self->field_0x3c8 == 1)
                params.field_0x4 = 0.0f;
        }
    } else if (self->mode == 1) {
        params.field_0x4 = tunable.field_0x60;
    }
    params.field_0x10 = tunable.field_0x70;
    fn_710099c364(target, dt, &params, true);
}
