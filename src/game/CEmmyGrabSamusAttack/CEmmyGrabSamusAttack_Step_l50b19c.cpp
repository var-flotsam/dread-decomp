// CEmmyGrabSamusAttack unit (tools/tu_map.py unit 800): one step of the grab's state machine at +0x28. Unless
// the tutorial's camera is still to come it looks at the current state and, from the timer against the
// E.M.M.I.'s tunables, starts an effect and requests the next state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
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
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CStrId;

extern UnkGrabArg_b61 g_unk_71726de598 __attribute__((visibility("hidden")));
__attribute__((visibility("hidden"), aligned(8))) extern u8 g_unk_71726de5d8[];  // a CStrId

struct UnkSmState_l50b19c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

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
    base::UnkCountedArray<UnkSmState_l50b19c*, 16> states;
    s32 pending;
    bool busy;

    static const s32 kNoState = 14;

    UnkSmState_l50b19c* FindState(s32 id) { return base::FindState(states, id); }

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

struct UnkGrabCamera_l50b19c {
    u8 pad_0x0[0x2b0];
    CStrId id;  // 0x2b0: what the camera shows
};

struct UnkGrabStep_l50b19c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x28 - 0x10];
    UnkSmMachine_l50b19c machine;
    u8 pad_0xd8[0x6b1 - 0xd8];
    bool field_0x6b1;
    u8 pad_0x6b2[0x6bc - 0x6b2];
    f32 field_0x6bc;  // the countdown
    u8 pad_0x6c0[0x790 - 0x6c0];
    bool tutorialEnabled;  // 0x790
    u8 pad_0x791[0x7b1 - 0x791];
    bool field_0x7b1;
    bool field_0x7b2;
};
static_assert(__builtin_offsetof(UnkGrabStep_l50b19c, machine.pending) == 0xcc, "layout");

void fn_710050b7bc(UnkGrabStep_l50b19c* self);

// The E.M.M.I.'s character class, or null.
static inline UnkGrabCharClass_l50b19c* EmmyCharClass(UnkActor* owner) {
    auto* ai = static_cast<UnkGrabAI_l50b19c*>(owner->field_0x240);
    if (!ai)
        return nullptr;
    UnkGrabCharClass_l50b19c* char_class = ai->char_class;
    if (!char_class)
        return nullptr;
    return fn_710009d50c(char_class->vf_0x0(), fn_710051e010()) ? char_class : nullptr;
}

static inline bool PlayerIgnoresMelee() {
    auto* player = reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310));
    return fn_710117b348(static_cast<UnkAnimationComponent*>(player->field_0x220), fn_7100d0e6e8());
}

static inline void StartEffect(UnkGrabStep_l50b19c* self, UnkGrabArg_b61* effect) {
    fn_710050afd0(reinterpret_cast<UnkGrabFx4_b61*>(self), effect);
}

void fn_710050b19c(UnkGrabStep_l50b19c* self) {
    bool camera_busy = false;
    if (self->tutorialEnabled) {
        if (CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310)) {
            UnkCameraCtrl* ctrl = fn_71010e389c(holder, &GameManagerIdTable().field_0x7c8);
            if (ctrl && ctrl->vf_0x0() == fn_71010e7f90())
                camera_busy = !(reinterpret_cast<UnkGrabCamera_l50b19c*>(ctrl)->id ==
                                *reinterpret_cast<const CStrId*>(g_unk_71726de5d8));
        }
    }
    UnkGrabCharClass_l50b19c* char_class = EmmyCharClass(self->owner);
    if (camera_busy)
        return;
    UnkSmState_l50b19c* state = self->machine.current;
    if (!state)
        return;
    switch (state->id) {
    case 4: {
        f32 limit = char_class ? char_class->vf_0xd8()->field_0x104 : -1.0f;
        if (self->field_0x6bc <= limit && self->field_0x7b1) {
            StartEffect(self, &g_unk_71726de598);
            self->machine.RequestState(7);
        } else {
            self->machine.RequestState(6);
        }
        break;
    }
    case 5:
        self->field_0x6b1 = true;
        if (!PlayerIgnoresMelee())
            self->machine.RequestState(7);
        break;
    case 6:
    case 8:
    case 9: {
        fn_710050b7bc(self);
        if (self->tutorialEnabled) {
            StartEffect(self, &g_unk_71726de5a0);
            self->machine.RequestState(13);
            break;
        }
        auto* player = reinterpret_cast<UnkGrabPlayer_l50b19c*>(fn_7100dec788(g_unk_7101d47310));
        if (player->field_0x1c0->field_0x5c) {
            StartEffect(self, &g_unk_71726de5a0);
            self->machine.RequestState(13);
            break;
        }
        f32 limit = char_class ? char_class->vf_0xd8()->field_0x118 : -1.0f;
        if (self->field_0x6bc <= limit && self->field_0x7b2) {
            StartEffect(self, &g_unk_71726de5a0);
            self->machine.RequestState(13);
        } else {
            self->machine.RequestState(11);
        }
        break;
    }
    case 10:
        self->field_0x6b1 = true;
        if (!PlayerIgnoresMelee())
            self->machine.RequestState(13);
        break;
    default:
        break;
    }
}
