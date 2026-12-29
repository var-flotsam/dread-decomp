#pragma once

// CEnemyMovement as fn_71010c9a50 and the AI components that ask about its state see it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMovementState_9a50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98(bool a, bool b, bool c);
    u8 pad_0x8[0x8];
    s32 kind;  // 0x10
};

struct UnkEnemyMovement_9a50 {
    u8 pad_0x0[0x848];
    UnkMovementState_9a50* state;  // 0x848
    u8 pad_0x850[0x17a0 - 0x850];
    u8 event[0x10];  // 0x17a0
};
