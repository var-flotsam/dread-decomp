#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAssignedSlot.h"
#include "game/UnkSpitVec3_3f3e04.h"
#include "types.h"

struct UnkSpitAim_3f3e04 {
    UnkAssignedSlot field_0x0;
    UnkAssignedSlot field_0x8;
    UnkSpitVec3_3f3e04 field_0x10;
    UnkSpitVec3_3f3e04 field_0x1c;
    UnkSpitVec3_3f3e04 field_0x28;
    UnkSpitVec3_3f3e04 field_0x34;
    f32 field_0x40;

    UnkSpitAim_3f3e04& operator=(const UnkSpitAim_3f3e04& other) {
        if (this != &other) {
            field_0x0 = other.field_0x0;
            field_0x8 = other.field_0x8;
            field_0x10 = other.field_0x10;
            field_0x1c = other.field_0x1c;
            field_0x28 = other.field_0x28;
            field_0x34 = other.field_0x34;
            field_0x40 = other.field_0x40;
        }
        return *this;
    }
};
