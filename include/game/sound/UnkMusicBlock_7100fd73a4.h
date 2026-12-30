#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// An element of the array at +0x28 of UnkMusicBlock_7100fd73a4: its file and two words (0x18 bytes).
struct UnkMusicElement_7100fd73a4 {
    base::global::CFilePathStrId field_0x0;
    u64 field_0x8;
    u64 field_0x10;
};

struct UnkMusicArray_7100fd73a4 : base::global::CRntVector<UnkMusicElement_7100fd73a4> {
    explicit UnkMusicArray_7100fd73a4(u32 flags) : base::global::CRntVector<UnkMusicElement_7100fd73a4>(flags) {}
    ~UnkMusicArray_7100fd73a4() { Free(); }
};

// What fn_7100fd73a4 fills (0x60 bytes).
struct UnkMusicBlock_7100fd73a4 {
    u32 field_0x0 = 0;
    u32 field_0x4 = 1;
    f32 field_0x8 = 1.0f;
    f32 field_0xc = 0.0f;
    f32 field_0x10 = 0.0f;
    f32 field_0x14 = 1.0f;
    u8 field_0x18[6] = {};
    u16 field_0x1e = 0;
    u32 field_0x20 = 0;
    u8 field_0x24[2] = {};
    bool field_0x26 = true;
    UnkMusicArray_7100fd73a4 field_0x28{0xf};
    void* field_0x50 = nullptr;
    base::global::CStrId field_0x58{"", true};
};
static_assert(sizeof(UnkMusicBlock_7100fd73a4) == 0x60, "UnkMusicBlock_7100fd73a4 layout");
