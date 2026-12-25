#pragma once

// The grapple swing object of unit 1454 (tools/tu_map.py unit 1454) as its swing functions read it, and the
// input they are given each step. Only the members those functions read are spelled out; the names and the
// layout are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What the swing step is given: the requested value, the swing input and the rope's state.
struct UnkGrappleRope_TU1454 {
    f32 field_0x0;
    f32 field_0x4;
    u8 pad_0x8[0x4];
    f32 tension;  // 0xc
    u8 pad_0x10[0xc];
    f32 dir[3];  // 0x1c
    f32 pos[3];  // 0x28
    u8 pad_0x34[0x4];
    f32 speed;  // 0x38
    f32 field_0x3c;
    u8 pad_0x40[0x8];
    bool field_0x48;
    bool field_0x49;
};
static_assert(__builtin_offsetof(UnkGrappleRope_TU1454, field_0x49) == 0x49, "layout");

struct UnkGrappleInput_TU1454 {
    s32 kind;
    f32 field_0x4;
    s32 requested;  // 0x8
    UnkGrappleRope_TU1454 rope;  // 0xc
    u8 pad_0x58[0x60 - 0x58];
    const f32* dt;  // 0x60
};
static_assert(__builtin_offsetof(UnkGrappleInput_TU1454, dt) == 0x60, "layout");

struct UnkSwingMachine_TU1454;

struct UnkSwingState_TU1454 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous);
    virtual void OnExit(s32 next);

    UnkSwingMachine_TU1454* machine;
    u32 id;
};

// The swing's state machine (the same shape as fn_7100985774's): states by id, switched on request
// unless a switch is in progress.
struct UnkSwingMachine_TU1454 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkSwingState_TU1454* previous, UnkSwingState_TU1454* next);
    virtual void OnExited(UnkSwingState_TU1454* current, UnkSwingState_TU1454* next);

    void* owner;
    UnkSwingState_TU1454* current;
    UnkSwingState_TU1454* previous;
    u32 count;
    u32 states[0x20];  // UnkSwingState_TU1454* entries, 4-byte aligned
    u32 pending;
    bool busy;
    u8 pad_0xa9[0xb0 - 0xa9];

    UnkSwingState_TU1454** States() { return reinterpret_cast<UnkSwingState_TU1454**>(states); }

    bool Find(u32 id, UnkSwingState_TU1454*& out) {
        UnkSwingState_TU1454** p = States();
        UnkSwingState_TU1454** end = p + count;
        while (p != end && (*p)->id != id)
            ++p;
        if (p == end)
            return false;
        out = *p;
        return out != nullptr;
    }

    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkSwingState_TU1454* next;
        if (!Find(id, next))
            return;
        if (current) {
            current->OnExit(id);
            OnExited(current, next);
        }
        previous = current;
        current = next;
        next->OnEnter(previous ? previous->id : 3);
        OnEntered(previous, next);
    }

    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        SwitchTo(id);
        pending = 3;
    }
};
static_assert(sizeof(UnkSwingMachine_TU1454) == 0xb0, "layout");

struct UnkGrappleSwing_TU1454 {
    u8 pad_0x0[0xe0];
    UnkSwingMachine_TU1454 machine;  // 0xe0
    u8 pad_0x190[0x3c0 - 0x190];
    bool active;  // 0x3c0
    f32 dir;  // 0x3c4
    s32 mode;  // 0x3c8
    f32 timer;  // 0x3cc
    f32 delay;  // 0x3d0
    u8 pad_0x3d4[0x3d8 - 0x3d4];
    u32 current_value;  // 0x3d8
    u8 pad_0x3dc[0x3e9 - 0x3dc];
    bool field_0x3e9;
    u8 pad_0x3ea[0x3ec - 0x3ea];
    u32 requested_value;  // 0x3ec
};
static_assert(__builtin_offsetof(UnkGrappleSwing_TU1454, requested_value) == 0x3ec, "layout");
