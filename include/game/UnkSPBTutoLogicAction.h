#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CGameLink.h"
#include "game/UnkSPRTutoLogicAction.h"
#include "types.h"

struct UnkSPBTutoLogicAction_b52 {
    void* vtable;
    u8 unk_0x8[0x8];
    bool field_0x10;
    bool field_0x11;
    bool field_0x12;
    s32 field_0x14;
    u8 field_0x18;
    u8 field_0x19;
    u8 field_0x1a;
    u8 field_0x1b;
    CGameLink<CActor> wpCentralUnitDoor;  // 0x20
    CGameLink<CActor> wpCentralUnit;      // 0x60
    UnkSPRTutoLogicAction_b52 spr;  // 0xa0
    bool field_0x190;
    void* field_0x198;
    void* target;      // 0x1a0
    void (*method)();  // 0x1a8
    u64 adjust;        // 0x1b0
};
static_assert(__builtin_offsetof(UnkSPBTutoLogicAction_b52, adjust) == 0x1b0, "layout");
