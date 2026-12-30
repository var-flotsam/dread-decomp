#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkListener_7100105f94;

// What fn_7100105f94 and fn_7100105f1c set a transition on: the value now, the one it starts from and the one it goes
// to (+0x64 to +0x6c), then a time and a float reset with it. UnkSoundVoice2_b56 (base/snd/UnkSoundVoice2.h) is
// another view of one.
struct UnkInterp_7100105f94 {
    u8 pad_0x0[0x64];
    s32 current;
    s32 start;
    s32 target;
    f32 field_0x70;
    f32 field_0x74;
    UnkListener_7100105f94* field_0x78;
    u8 pad_0x80[0x60];
    s32 field_0xe0;
};
static_assert(__builtin_offsetof(UnkInterp_7100105f94, field_0xe0) == 0xe0, "UnkInterp_7100105f94 layout");
