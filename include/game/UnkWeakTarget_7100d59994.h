#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkTracker_71008618cc;

// What fn_7100d59994 links to a UnkTracker_71008618cc: a weak target that holds the tracker and an index.
struct UnkWeakTarget_7100d59994 : UnkWeakTarget {
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();

    u8 pad_0x8[0x28 - 0x8];
    bool field_0x28;
    u8 pad_0x29[0x30 - 0x29];
    UnkTracker_71008618cc* field_0x30;
    u32 field_0x38;
    u8 pad_0x3c[0x40 - 0x3c];
    f32 x0;  // 0x40
    f32 y0;  // 0x44
    f32 x1;  // 0x48
    f32 y1;  // 0x4c
    u8 pad_0x50[0x60 - 0x50];
    bool field_0x60;

    void Link(UnkTracker_71008618cc* tracker, u32 slot) {
        field_0x30 = tracker;
        field_0x38 = slot;
    }
};
