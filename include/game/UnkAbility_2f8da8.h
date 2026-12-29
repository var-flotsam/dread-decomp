#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAbilityState.h"
#include "types.h"

struct UnkAbility_2f8da8 {
    u8 pad_0x0[0x20];
    UnkAbilityState* field_0x20;
    u8 pad_0x28[0x8c];
    s32 field_0xb4;

    s32 State() const {
        s32 state = field_0xb4;
        if (state == 7 && field_0x20)
            state = field_0x20->field_0x10;
        return state;
    }
};
