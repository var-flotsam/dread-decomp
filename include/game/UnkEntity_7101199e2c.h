#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkAudio_l199ac4;
struct UnkPositionalSound_l14bfac;
struct UnkSoundId_l199ac4;

// The entity fn_7101199e2c takes, by the members fn_7101196ccc and fn_7101199ac4 read (UnkActor in game/UnkActor.h is
// another view).
struct UnkEntity_7101199e2c : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkSoundId_l199ac4* field_0x30;
    u8 pad_0x38[0x218];
    UnkPositionalSound_l14bfac* field_0x250;
    u8 pad_0x258[0x60];
    UnkAudio_l199ac4* field_0x2b8;
};
static_assert(__builtin_offsetof(UnkEntity_7101199e2c, field_0x2b8) == 0x2b8, "layout");
