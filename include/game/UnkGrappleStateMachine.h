#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "game/UnkGrappleState_l81ade8.h"
#include "types.h"

// The state machine at +0x480 of CGrappleBeamComponent: 5 meaning no state.
struct UnkGrappleStateMachine {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkGrappleState_l81ade8* previous, UnkGrappleState_l81ade8* next);  // after entering
    virtual void vf_0x28(UnkGrappleState_l81ade8* current, UnkGrappleState_l81ade8* next);   // after leaving

    u64 field_0x8;
    UnkGrappleState_l81ade8* current;
    UnkGrappleState_l81ade8* previous;
    base::UnkCountedArray<UnkGrappleState_l81ade8*, 16> states;
    s32 pending;
    bool busy;

    static const s32 kNoState = 5;

    UnkGrappleState_l81ade8* FindState(s32 id) { return base::FindState(states, id); }

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkGrappleState_l81ade8* cur = current;
        if (!cur || cur->id != id) {
            if (UnkGrappleState_l81ade8* next = FindState(id)) {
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
static_assert(__builtin_offsetof(UnkGrappleStateMachine, pending) == 0xa4, "UnkGrappleStateMachine layout");
