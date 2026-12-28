#pragma once

// The E.M.M.I.'s grab attack (CEmmyGrabSamusAttack's unit, tools/tu_map.py unit 800), as far as the
// hand-written sources know it: one layout, grown by each source that reads a member it does not have yet.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkGrabState_l507d24 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

// The grab's state machine.
struct UnkGrabStateMachine_l507d24 {
    static const s32 kNone = 0xe;

    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkGrabState_l507d24* previous, UnkGrabState_l507d24* next);  // after entering
    virtual void vf_0x28(UnkGrabState_l507d24* current, UnkGrabState_l507d24* next);   // after leaving

    u64 field_0x8;
    UnkGrabState_l507d24* current;
    UnkGrabState_l507d24* previous;
    base::UnkCountedArray<UnkGrabState_l507d24*, 16> states;
    s32 pending;
    bool field_0xa8;

    UnkGrabState_l507d24* Find(s32 id) {
        return base::FindState(states, id);
    }

    void Request(s32 id) {
        pending = id;
        if (field_0xa8)
            return;
        UnkGrabState_l507d24* cur = current;
        if (!cur || cur->id != id) {
            if (UnkGrabState_l507d24* next = Find(id)) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : kNone);
                vf_0x20(previous, next);
            }
        }
        pending = kNone;
    }
};
static_assert(__builtin_offsetof(UnkGrabStateMachine_l507d24, pending) == 0xa4, "layout");

struct UnkGrabAttack_b58a3 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x18];
    UnkGrabStateMachine_l507d24 state_machine;  // 0x28
    u8 pad_0xd8[0x5d8];
    bool field_0x6b0;
};
static_assert(__builtin_offsetof(UnkGrabAttack_b58a3, field_0x6b0) == 0x6b0, "layout");
