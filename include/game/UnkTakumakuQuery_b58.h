#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTakumakuDir_b58.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "types.h"

struct UnkTakumakuQuery_b58 {
    void** vtable;
    UnkTakumakuDir_b58 field_0x8;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    void* field_0x20;
    void* field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    UnkTakumakuQuery_b58() {
        vtable = g_unk_7101a24b58 + 2;
        field_0x8 = {};
        field_0x14 = 0;
        field_0x1c = 0;
        field_0x20 = nullptr;
        field_0x28 = nullptr;
        field_0x30 = 0;
        field_0x34 = 0;
    }
};
