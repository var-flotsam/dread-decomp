#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "game/UnkModel_ovb0032.h"
#include "types.h"

struct UnkModelPartKey_ovb0032 {
    u8 pad_0x0[0x30];
    s64 id;  // 0x30
};

struct UnkModelPart_ovb0032 {
    u8 pad_0x0[0x10];
    UnkModelPartKey_ovb0032** key;  // 0x10
    u8 pad_0x18[0x8];
};

struct UnkModelParts_ovb0032 {
    u8 pad_0x0[0x34];
    u32 count;  // 0x34
    UnkModelPart_ovb0032* parts;  // 0x38
};

struct UnkModelSlots_ovb0032 {
    u8 pad_0x0[0x78];
    UnkModelParts_ovb0032* parts;  // 0x78
    u8 pad_0x80[0x2dc];
    bool field_0x35c;
    bool field_0x35d;
};

struct UnkModelUpdater_ovb0032 {
    u8 pad_0x0[0x40];
    u32 layer;  // 0x40
    u8 pad_0x44[0x4];
    base::global::CFilePathStrId loaded_path;  // 0x48
    UnkModel_ovb0032* model;  // 0x50
    u8 pad_0x58[0xa0];
    u64 name_hash;  // 0xf8
    u8 pad_0x100[0x58];
    bool field_0x158;
};
