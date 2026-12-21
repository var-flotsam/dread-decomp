#pragma once

// UnkTU2726: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2726,
// 0x71011868fc-0x71011902d4), and the in-game menu's shared statics. One declaration per symbol: include this
// instead of declaring one. Names and layouts are placeholders.
#include "engine/scene/UnkToggle.h"
#include "game/UnkItemBase_71011a91c4.h"
#include "types.h"

struct UnkColorStore_l1898b4;
struct UnkPlacedObj;
bool fn_710118a8d0(UnkPlacedObj* placed);
void fn_7101187e2c();

// The in-game menu (the members its revive and quit steps touch).
struct UnkMenu_l18a284 {
    u8 pad_0x0[0x250];
    s32 field_0x250;
    u8 pad_0x254[0x2b8 - 0x254];
    f32 field_0x2b8;
};
void fn_7101189cdc(UnkMenu_l18a284* self);
void fn_7101189e6c(UnkMenu_l18a284* self);

// The camera the menu's first item looks through, and the object that holds it.
struct UnkCamera_l1898b4 {
    u8 pad_0x0[0xf8];
    f32 x, y, z;
};
struct UnkCameraHolder_l1898b4 {
    u8 pad_0x0[0x78];
    UnkCamera_l1898b4* camera;
};

// One of the menu's two render items: registered with the render manager on layer 2, with its
// visibility toggle at +0x18.
struct UnkMenuItem_l187f44 : UnkItemBase_71011a91c4 {
    u8 pad_0x8[0x10];
    UnkToggle toggle;  // 0x18
    u8 pad_0x128[0x178 - 0x128];
    UnkCameraHolder_l1898b4* holder;  // 0x178
};

// The in-game menu's GUI objects: two added to the GUI root and two toggled items.
struct UnkMenuObjects_l187f44 {
    void* field_0x0;
    void* field_0x8;
    UnkMenuItem_l187f44* items[2];  // 0x10
};
__attribute__((visibility("hidden"))) extern UnkMenuObjects_l187f44 g_unk_7172a0b8e0;

// The two render items the in-game menu shows on layer 2.
__attribute__((visibility("hidden"))) extern UnkMenuItem_l187f44* g_unk_7172a0b8f0[2];
extern UnkColorStore_l1898b4 g_unk_7172a0b7f8;
