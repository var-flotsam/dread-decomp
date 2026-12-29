#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/UnkPooledId.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

// An element (0x60 bytes) of the array fn_7100fddcb4 grows: words, three bytes, a file-path list, a 64-bit
// value and a string id.
struct UnkMusicElement_7100fddcb4 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u8 field_0x24;
    u8 field_0x25;
    u8 field_0x26;
    UnkMusicPathList field_0x28;
    u64 field_0x50;
    UnkPooledId<&g_string_pool> field_0x58;

    UnkMusicElement_7100fddcb4(const UnkMusicElement_7100fddcb4& o)
        : field_0x0(o.field_0x0), field_0x4(o.field_0x4), field_0x8(o.field_0x8), field_0xc(o.field_0xc),
          field_0x10(o.field_0x10), field_0x14(o.field_0x14), field_0x18(o.field_0x18),
          field_0x1c(o.field_0x1c), field_0x20(o.field_0x20), field_0x24(o.field_0x24),
          field_0x25(o.field_0x25), field_0x26(o.field_0x26), field_0x28(o.field_0x28),
          field_0x50(o.field_0x50), field_0x58(o.field_0x58) {}
};
