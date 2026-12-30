#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/UnkListLink_l200790.h"
#include "types.h"

struct UnkList_7101200c78 {
    void** vtable;
    u8 pad_0x8[0xb0];
    u8 field_0xb8[0x110];
    u32 count;  // 0x1c8
    u8 pad_0x1cc[0x4];
    UnkListLink_l200790* head;  // 0x1d0
    u8 pad_0x1d8[0x6c];
    s32 field_0x244;
    s32 field_0x248;
    u8 pad_0x24c[0x14];
    bool bDebugBehaviour;  // 0x260

    UnkListLink_l200790* LinkAt(u32 index) {
        UnkListLink_l200790* link = head;
        for (u32 i = 0; i < index; ++i)
            link = link->next;
        return link;
    }
};
static_assert(__builtin_offsetof(UnkList_7101200c78, bDebugBehaviour) == 0x260, "bDebugBehaviour");
