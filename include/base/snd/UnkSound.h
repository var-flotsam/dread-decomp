#pragma once

// A sound object: the voice the dialogs play (game/UnkAdamDialog.cpp) and the target of the sound
// handles the callers keep (a reference with a serial). The functions on it seen so far
// (fn_7100105034, fn_7100105a80, fn_7100105ef4) are in unit 101 of tools/tu_map.py
// (0x7100104ef4-0x71001061f4), between the sound system's units 99 and 103. Only the members
// fn_7100105a80 touches and +0x124 are spelled out; the name and the layout are placeholders.
//
// Names, layouts and comments in this file: (checked #1412)

#include "types.h"

struct UnkSound;

// The callback object at +0x80 (fn_7100106024 sets it): told once (vf_0) when the sound is stopped or
// released, and then dropped.
class UnkSoundCallback {
public:
    virtual void vf_0(UnkSound* owner) = 0;
};

struct UnkSound {
    u32 field_0x0;   // a level (a float) that fades from +0x4 to +0x8: to 0 when the sound is stopped
    u32 field_0x4;
    u32 field_0x8;
    f32 field_0xc;   // the fade's length
    u32 field_0x10;  // the time into the fade
    u8 pad_0x14[0x78 - 0x14];
    void* field_0x78;  // the sound system
    UnkSoundCallback* field_0x80;
    u8 pad_0x88[0x100 - 0x88];
    f32 field_0x100;  // the fade-out time of a stop
    f32 field_0x104;  // the time left until a delayed stop, counted down while positive
    u8 pad_0x108[0x110 - 0x108];
    f32 field_0x110;  // the time left until a delayed start, counted down while positive
    u8 pad_0x114[0x118 - 0x114];
    bool field_0x118;  // started, or waiting for its delayed start (+0x110); a stop clears it
    u8 pad_0x119[0x121 - 0x119];
    bool field_0x121;  // over (fn_7100105034, a stop before the start or its fade done): the update skips it
    bool field_0x122;  // a stop was asked for
    u8 pad_0x123;
    bool field_0x124;  // read by the audio component (CAudioComponent_b50.cpp)
};
static_assert(__builtin_offsetof(UnkSound, field_0x78) == 0x78, "UnkSound placeholder layout");
static_assert(__builtin_offsetof(UnkSound, field_0x100) == 0x100, "UnkSound placeholder layout");
static_assert(__builtin_offsetof(UnkSound, field_0x110) == 0x110, "UnkSound placeholder layout");
static_assert(__builtin_offsetof(UnkSound, field_0x118) == 0x118, "UnkSound placeholder layout");
static_assert(__builtin_offsetof(UnkSound, field_0x122) == 0x122, "UnkSound placeholder layout");

// Stops the sound: tells the callback object and drops it, then, when +0x118 is set, clears it. One still
// waiting for its start never starts (+0x121). Otherwise it fades out over `fade` seconds (the stored time at
// +0x100 when negative) through fn_71000ff8c4 of the sound system at +0x78: after `delay` seconds (at most
// 10, stored at +0x104) when that is positive, else at once, and then the level at +0x0 fades to 0 too. The
// callers mostly pass 0.2 and 0. Defined in src/game_lo/fn_7100105a80.cpp.
void fn_7100105a80(UnkSound* self, f32 fade, f32 delay);
