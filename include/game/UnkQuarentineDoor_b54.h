#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

// Another view of CQuarentineDoorComponent (reflected/CQuarentineDoorComponent.h).
struct UnkQuarentineDoor_b54 {
    u8 pad_0x0[0x30];
    UnkActor* entity;
    u8 pad_0x38[0x42];
    bool field_0x7a;
    u8 pad_0x7b[0x2a0 - 0x7b];
    bool field_0x2a0;
    bool field_0x2a1;
};
