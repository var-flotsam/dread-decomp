#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

// What CDredhedAIComponent's +0x14730 points to.
struct UnkObject_71004e7b2c {
    u8 pad_0x0[0x600];
    s32 field_0x600;
};

// Another view of CDredhedAIComponent (reflected/CDredhedAIComponent.h).
struct UnkDredhedAIComponent_71004e7b2c {
    u8 pad_0x0[0x30];
    UnkActor* entity;
    u8 pad_0x38[0x146c8 - 0x38];
    bool field_0x146c8;
    u8 pad_0x146c9[0x14730 - 0x146c9];
    UnkObject_71004e7b2c* field_0x14730;
};
