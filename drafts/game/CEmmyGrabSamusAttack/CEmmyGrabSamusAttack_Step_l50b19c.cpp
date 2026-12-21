// CEmmyGrabSamusAttack unit (tools/tu_map.py unit 800): one step of the grab's state machine at +0x28. Unless
// the animated camera is busy it looks at the current state and, from the timer against the E.M.M.I.'s
// tunables, starts an effect and requests the next state. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCameraComponent.h"
#include "game/CEmmyGrabSamusAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkSmState_l50b19c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

typedef UnkSmState_l50b19c* __attribute__((aligned(4))) UnkSmStatePtr_l50b19c;

// A small state machine: 14 meaning no state.
struct UnkSmMachine_l50b19c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSmState_l50b19c* previous, UnkSmState_l50b19c* next);  // after entering
    virtual void vf_0x28(UnkSmState_l50b19c* current, UnkSmState_l50b19c* next);   // after leaving

    u64 field_0x8;
    UnkSmState_l50b19c* current;
    UnkSmState_l50b19c* previous;
    u32 count;
    UnkSmStatePtr_l50b19c states[16];
    s32 pending;
    bool busy;

    static const s32 kNoState = 14;

    UnkSmState_l50b19c* FindState(s32 id) { return FindStateById(states, count, id); }

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkSmState_l50b19c* cur = current;
        if (!cur || cur->id != id) {
            if (UnkSmState_l50b19c* next = FindState(id)) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};

struct UnkGrabTunables_l50b19c {
    u8 pad_0x0[0x104];
    f32 field_0x104;
    u8 pad_0x108[0x10];
    f32 field_0x118;
};

struct UnkGrabCharClass_l50b19c {
    void** vtable;
    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkGrabCharClass_l50b19c*)>(vtable[0])(this);
    }
    UnkGrabTunables_l50b19c* vf_0xd8() {
        return reinterpret_cast<UnkGrabTunables_l50b19c* (*)(UnkGrabCharClass_l50b19c*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkGrabAI_l50b19c {
    u8 pad_0x0[0x10];
    UnkGrabCharClass_l50b19c* char_class;  // 0x10
};

struct UnkGrabPart_l50b19c {
    u8 pad_0x0[0x5c];
    bool field_0x5c;
};

struct UnkGrabPlayer_l50b19c {
    u8 pad_0x0[0x1c0];
    UnkGrabPart_l50b19c* field_0x1c0;
};

struct UnkCamBusy_l50b19c {
    u8 pad_0x0[0x2b0];
    u64 field_0x2b0;
};

struct UnkGrabStep_l50b19c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x28 - 0x10];
    UnkSmMachine_l50b19c machine;
    u8 pad_0xd8[0x6b1 - 0xd8];
    bool field_0x6b1;
    u8 pad_0x6b2[0x6bc - 0x6b2];
    f32 field_0x6bc;
    u8 pad_0x6c0[0x790 - 0x6c0];
    bool field_0x790;
    u8 pad_0x791[0x7b1 - 0x791];
    bool field_0x7b1;
    bool field_0x7b2;
};
static_assert(__builtin_offsetof(UnkGrabStep_l50b19c, machine.pending) == 0xcc, "layout");

struct UnkGrabFx4_b61;
struct UnkGrabArg_b61;
extern UnkGrabArg_b61 g_unk_71726de598 __attribute__((visibility("hidden")));
extern u64 g_unk_71726de5d8 __attribute__((visibility("hidden")));
void fn_710050b7bc(UnkGrabStep_l50b19c* self);

void fn_710050b19c(UnkGrabStep_l50b19c* self) {
    bool camera_busy = false;
    if (self->field_0x790) {
        if (void* holder = fn_7100defcec(g_unk_7101d47310)) {
            UnkCameraCtrl* ctrl = fn_71010e389c(holder, GameManagerIdTable().pad_0x0 + 0x7c8);
            if (ctrl && ctrl->vf_0x0() == fn_71010e7f90())
                camera_busy = reinterpret_cast<UnkCamBusy_l50b19c*>(ctrl)->field_0x2b0 != g_unk_71726de5d8;
        }
    }
    auto* ai = static_cast<UnkGrabAI_l50b19c*>(self->owner->field_0x240);
    UnkGrabCharClass_l50b19c* cc = nullptr;
    if (ai) {
        UnkGrabCharClass_l50b19c* inner = ai->char_class;
        if (inner && fn_710009d50c(inner->vf_0x0(), fn_710051e010()))
            cc = inner;
    }
    if (camera_busy)
        return;
    UnkSmState_l50b19c* state = self->machine.current;
    if (!state)
        return;
    switch (state->id) {
    case 9: {
        fn_710050b7bc(self);
        if (self->field_0x790) {
            fn_710050afd0(reinterpret_cast<UnkGrabFx4_b61*>(self), &g_unk_71726de5a0);
            self->machine.RequestState(13);
            return;
        }
        auto* player = reinterpret_cast<UnkGrabPlayer_l50b19c*>(fn_7100dec788(g_unk_7101d47310));
        if (player->field_0x1c0->field_0x5c) {
            fn_710050afd0(reinterpret_cast<UnkGrabFx4_b61*>(self), &g_unk_71726de5a0);
            self->machine.RequestState(13);
            return;
        }
        f32 limit = cc ? cc->vf_0xd8()->field_0x118 : -1.0f;
        if (self->field_0x6bc <= limit && self->field_0x7b2) {
            fn_710050afd0(reinterpret_cast<UnkGrabFx4_b61*>(self), &g_unk_71726de5a0);
            self->machine.RequestState(13);
        } else {
            self->machine.RequestState(11);
        }
        return;
    }
    case 4: {
        f32 limit = cc ? cc->vf_0xd8()->field_0x104 : -1.0f;
        if (self->field_0x6bc <= limit && self->field_0x7b1) {
            fn_710050afd0(reinterpret_cast<UnkGrabFx4_b61*>(self), &g_unk_71726de598);
            self->machine.RequestState(7);
        } else {
            self->machine.RequestState(6);
        }
        return;
    }
    case 5:
        self->field_0x6b1 = true;
        if (fn_710117b348(static_cast<UnkAnimationComponent*>(reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310))->field_0x220),
                          fn_7100d0e6e8()))
            return;
        self->machine.RequestState(7);
        return;
    case 10:
        self->field_0x6b1 = true;
        if (fn_710117b348(static_cast<UnkAnimationComponent*>(reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310))->field_0x220),
                          fn_7100d0e6e8()))
            return;
        self->machine.RequestState(13);
        return;
    default:
        return;
    }
}
