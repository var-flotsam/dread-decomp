#pragma once

// UnkTU260: the unit's statics that its initialiser (0x71001e0820) sets, one declaration for every file that reads
// them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkPair_TU260 {
    u32 field_0x0;
    u32 field_0x4;
};

struct UnkCountScale_TU260 {
    u32 field_0x0;
    f32 field_0x4;
};

// The unit's statics, merged by the compiler into one block.
struct UnkStatics_TU260 {
    bool field_0x0;
    u8 pad_0x1[3];
    u32 field_0x4;
    u8 pad_0x8[0x18];
    base::global::StrIdBase field_0x20;
    base::global::StrIdBase field_0x28;
    // The profiler marker names. Separate members: as an array the initialiser compiles otherwise.
    base::global::StrIdBase field_0x30;
    base::global::StrIdBase field_0x38;
    base::global::StrIdBase field_0x40;
    base::global::StrIdBase field_0x48;
    base::global::StrIdBase field_0x50;
    base::global::StrIdBase field_0x58;
    base::global::StrIdBase field_0x60;
    base::global::StrIdBase field_0x68;
    base::global::StrIdBase field_0x70;
    base::global::StrIdBase field_0x78;
    base::global::StrIdBase field_0x80;
    base::global::StrIdBase field_0x88;
    base::global::StrIdBase field_0x90;
    base::global::StrIdBase field_0x98;
    base::global::StrIdBase field_0xa0;
    base::global::StrIdBase field_0xa8;
    base::global::StrIdBase field_0xb0;
    base::global::StrIdBase field_0xb8;
    base::global::StrIdBase field_0xc0;
    base::global::StrIdBase field_0xc8;
    base::global::StrIdBase field_0xd0;
    base::global::StrIdBase field_0xd8;
    base::global::StrIdBase field_0xe0;
    base::global::StrIdBase field_0xe8;
    base::global::StrIdBase field_0xf0;
    base::global::StrIdBase field_0xf8;
    // The render pass names.
    base::global::StrIdBase field_0x100;
    base::global::StrIdBase field_0x108;
    base::global::StrIdBase field_0x110;
    base::global::StrIdBase field_0x118;
    base::global::StrIdBase field_0x120;
    base::global::StrIdBase field_0x128;
    base::global::StrIdBase field_0x130;
    base::global::StrIdBase field_0x138;
    base::global::StrIdBase field_0x140;
    base::global::StrIdBase field_0x148;
    base::global::StrIdBase field_0x150;
    base::global::StrIdBase field_0x158;
    base::global::StrIdBase field_0x160;
    base::global::StrIdBase field_0x168;
    base::global::StrIdBase field_0x170;
    base::global::StrIdBase field_0x178;
    base::global::StrIdBase field_0x180;
    base::global::StrIdBase field_0x188;
    base::global::StrIdBase field_0x190;
    base::global::StrIdBase field_0x198;
    base::global::StrIdBase field_0x1a0;
    base::global::StrIdBase field_0x1a8;
    base::global::StrIdBase field_0x1b0;
    base::global::StrIdBase field_0x1b8;
    base::global::StrIdBase field_0x1c0;
    base::global::StrIdBase field_0x1c8;
    base::global::StrIdBase field_0x1d0;
    base::global::StrIdBase field_0x1d8;
    u8 pad_0x1e0[0x328];
    u64 field_0x508;
    UnkPair_TU260 field_0x510;
    UnkCountScale_TU260 field_0x518;
};
static_assert(__builtin_offsetof(UnkStatics_TU260, field_0x508) == 0x508, "layout");
extern UnkStatics_TU260 g_unk_716e596038 __attribute__((visibility("hidden")));
