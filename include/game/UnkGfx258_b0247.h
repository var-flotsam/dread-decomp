#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkTU258.h"

struct UnkGfxPairEntry;  // engine/UnkGfxPairEntry.h
namespace base::global { class CStrId; }

struct UnkRenderItem_b0247 {
    u8 pad_0x0[0x18];
    u32 field_0x18;
    u8 pad_0x1c[0x2c];
    u32 field_0x48;
    u8 pad_0x4c[0x34];
    u8 field_0x80;
    u8 pad_0x81[0xcb];
    f32 field_0x14c[4];
    u8 pad_0x15c[0x10];
    f32 field_0x16c[4];
};

struct UnkRenderCmd_b0247 {
    void* field_0x0;
    UnkRenderItem_b0247* item;  // 0x8
};

struct UnkDrawState_b0247 {
    u8 pad_0x0[0x20];
    void* field_0x20[8];  // 0x20: indexed by field_0x98
    u8 pad_0x60[0x38];
    u32 field_0x98;
    u8 pad_0x9c[4];
    void* field_0xa0;
    void* field_0xa8;
    u32 field_0xb0;
    u32 field_0xb4;
    u32 field_0xb8;
    u8 pad_0xbc[4];
    void* field_0xc0;
    u8 pad_0xc8[8];
    u32 field_0xd0;
    u32 field_0xd4;
    u32 field_0xd8;
    u8 pad_0xdc[4];
    u32 field_0xe0[4];
    u8 pad_0xf0[0xc];
    u32 field_0xfc;
    u8 pad_0x100[0x30];
    u32 field_0x130;
    u8 pad_0x134[2];
    u8 field_0x136;
};

struct UnkDrawState2_b0247 {
    u8 pad_0x0[0xa0];
    void* field_0xa0[2];  // 0xa0: indexed by field_0xb0
    u32 field_0xb0;
    u8 pad_0xb4[4];
    void* field_0xb8;
    void* field_0xc0;
    u8 pad_0xc8[8];
    u32 field_0xd0;
    u32 field_0xd4;
    u32 field_0xd8;
    u8 pad_0xdc[4];
    f32 field_0xe0[4];
    u8 pad_0xf0[0x40];
    u32 field_0x130;
    u8 pad_0x134[2];
    u8 field_0x136;
};

struct UnkRenderEntry_b0247 {
    u8 pad_0x0[0x8];
    UnkRenderCmd_b0247* cmd;  // 0x8
    u8 pad_0x10[0x20];
    const base::math::Matrix44* field_0x30;
};

// The named textures: values beside the ids that name them (searched by base/UnkParallelFind.h).
struct UnkTextureMap_b0247 {
    UnkGfxPairEntry* values;
    base::global::CStrId* keys;
    u32 count;
};

struct UnkGfx258_b0247 {
    u8 pad_0x0[0x317a998];
    u32 field_0x317a998;
    u32 field_0x317a99c;
    u8 pad_0x317a9a0[0x317aa08 - 0x317a9a0];
    s32 field_0x317aa08[4];
    u8 pad_0x317aa18[0x317ab28 - 0x317aa18];
    const base::math::Matrix44* field_0x317ab28;
    u8 pad_0x317ab30[0x317acc0 - 0x317ab30];
    UnkRenderItem_b0247* field_0x317acc0;
    u8 pad_0x317acc8[0x317add0 - 0x317acc8];
    u32 field_0x317add0;
    u8 pad_0x317add4[0x317ae18 - 0x317add4];
    u64 field_0x317ae18;
    u8 pad_0x317ae20[0x317af68 - 0x317ae20];
    struct UnkUniformTables* field_0x317af68;
    void* field_0x317af70;
    s32 field_0x317af78;
    u8 pad_0x317af7c[0x3183628 - 0x317af7c];
    UnkTextureMap_b0247 field_0x3183628;
    u8 pad_0x3183640[0x3183650 - 0x3183640];
    s32 field_0x3183650;
    u8 pad_0x3183654[0x3183667 - 0x3183654];
    u8 field_0x3183667;
    u8 pad_0x3183668[3];
    u8 field_0x318366b;
};
static_assert(__builtin_offsetof(UnkGfx258_b0247, field_0x3183650) == 0x3183650, "layout");
static_assert(__builtin_offsetof(UnkGfx258_b0247, field_0x318366b) == 0x318366b, "layout");
