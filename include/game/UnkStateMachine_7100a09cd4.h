#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "game/UnkSmMachine_b60.h"
#include "game/UnkSmState_b60.h"
#include "types.h"

struct UnkStateMachine_7100a09cd4 : UnkSmMachine_b60 {
    static const u32 kLast = 7;
    static const u32 kNone = 6;

    UnkSmState_b60* Find(u32 id) {
        return base::FindState(states, id);
    }

    void Request(u32 id) {
        pending = id;
        if (id > kLast || busy)
            return;
        UnkSmState_b60* cur = current;
        if (!cur || cur->id != id) {
            UnkSmState_b60* next = Find(id);
            if (!next && id != 0) {
                pending = kNone;
                return;
            }
            if (cur) {
                cur->vf_0x18(id);
                vf_0x28(current, next);
            }
            previous = current;
            current = next;
            if (next) {
                next->vf_0x10(previous ? previous->id : kNone);
                vf_0x20(previous, next);
            }
        }
        pending = kNone;
    }
};
static_assert(__builtin_offsetof(UnkStateMachine_7100a09cd4, pending) == 0xa4, "layout");
