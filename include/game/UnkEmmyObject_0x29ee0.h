#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What slot 0xd8 of UnkEmmyObject_0x29ee0 returns.
struct UnkEmmyBlock_0x29ee0 {
    u8 pad_0x0[0x90];
    f32 field_0x90;
    f32 field_0x94;
    bool field_0x98;
    u8 pad_0x99[0xb0 - 0x99];
    bool field_0xb0;
    u8 pad_0xb1[0xbc - 0xb1];
    f32 field_0xbc;
};
static_assert(__builtin_offsetof(UnkEmmyBlock_0x29ee0, field_0xbc) == 0xbc, "UnkEmmyBlock_0x29ee0 layout");

// The object at +0x29ee0 of the E.M.M.I.'s AI component.
struct UnkEmmyObject_0x29ee0 {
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
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual UnkEmmyBlock_0x29ee0* vf_0xd8();
};
