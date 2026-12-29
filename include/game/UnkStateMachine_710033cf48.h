#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "types.h"

// The state machine at +0x3a8 of the object fn_710033cf48 takes: up to 16 states found by id, 4 for none.
struct UnkStateMachine_710033cf48 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(base::State* previous, base::State* next);
    virtual void vf_0x28(base::State* current, base::State* next);

    u64 field_0x8;
    base::State* current;
    base::State* previous;
    u32 count;
    u8 storage[16 * sizeof(base::State*)];
    s32 pending;
    bool busy;

    base::State** begin() { return reinterpret_cast<base::State**>(storage); }
    base::State** end() { return begin() + count; }

    base::State* Find(s32 id) {
        base::State** it = begin();
        for (; it != end(); ++it) {
            if ((*it)->id == id)
                break;
        }
        return it != end() ? *it : nullptr;
    }

    void Request(s32 id) {
        pending = id;
        if (busy)
            return;
        if (!current || current->id != id) {
            if (base::State* next = Find(id)) {
                if (current) {
                    current->OnLeave(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->OnEnter(previous ? previous->id : 4);
                vf_0x20(previous, next);
            }
        }
        pending = 4;
    }
};
