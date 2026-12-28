#pragma once

// CHecathonAIComponent as its timeline and attack-restart functions read it (tools/tu_map.py unit 865).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

struct UnkHecathonPathHolder;

struct UnkHecathonAI_b60 {
    u8 pad_0x0[0x18];
    void* field_0x18;
    u8 pad_0x20[0x10];
    UnkActor* owner;
    u8 pad_0x38[0x14764 - 0x38];
    f32 field_0x14764;
    f32 field_0x14768;
    f32 field_0x1476c;
    f32 field_0x14770;
    f32 field_0x14774;
    f32 field_0x14778;
    u8 pad_0x1477c[0x147a0 - 0x1477c];
    f32 field_0x147a0;  // a distance: how near the path's last node counts as reached (fn_71005ab190)
    f32 field_0x147a4;
    u8 pad_0x147a8[0x147b8 - 0x147a8];
    u32 field_0x147b8;
    u8 pad_0x147bc[0x147c8 - 0x147bc];
    bool field_0x147c8;
    u8 pad_0x147c9[3];
    bool field_0x147cc;
    u8 pad_0x147cd;
    bool field_0x147ce;
    u8 pad_0x147cf;
    bool active;
    bool field_0x147d1;
    u8 pad_0x147d2;
    bool field_0x147d3;
    u8 pad_0x147d4[0x147d8 - 0x147d4];
    UnkHecathonPathHolder* field_0x147d8;
};
static_assert(__builtin_offsetof(UnkHecathonAI_b60, field_0x147a4) == 0x147a4, "layout");
static_assert(__builtin_offsetof(UnkHecathonAI_b60, field_0x147d8) == 0x147d8, "layout");
