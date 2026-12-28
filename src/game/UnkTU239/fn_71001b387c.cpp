// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "game/UnkTU0.h"
#include "game/UnkTU182.h"
#include "base/UnkPooledStrId.h"

struct UnkTrackedBlock_71001b387c {
    u8 pad_0x0[4];
    u32 field_0x4;  // 0x4
    u32 field_0x8;  // 0x8
    u32 field_0xc;  // 0xc
    u32 field_0x10;  // 0x10
    u32 field_0x14;  // 0x14
    u32 field_0x18;  // 0x18
    u8 pad_0x1c[4];
    u64 field_0x20;  // 0x20
    u64 field_0x28;  // 0x28
};

struct Unk0_71001b387c {
    u64 field_0x0;  // 0x0
    u32 field_0x8;  // 0x8
    u32 field_0xc;  // 0xc
    bool field_0x10;  // 0x10
};

struct UnkTrackedTarget_71001b387c {
    u8 field_0x0;  // 0x0
    u8 pad_0x1[0xf];
    UnkTrackedBlock_71001b387c* field_0x10;  // 0x10
    u32 field_0x18;  // 0x18
    u32 field_0x1c;  // 0x1c
    u32 field_0x20;  // 0x20
    u32 field_0x24;  // 0x24
    u32 field_0x28;  // 0x28
    u8 pad_0x2c[4];
    base::global::CStrId field_0x30;  // 0x30
    Unk0_71001b387c field_0x38;  // 0x38
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001b387c(UnkTrackedTarget_71001b387c* self, void*) {
    if (!self->field_0x10 || self->field_0x0)
        return;

    // The block's offsets become addresses.
    u64 address = reinterpret_cast<u64>(self->field_0x10);
    if (self->field_0x10->field_0x28)
        self->field_0x10->field_0x28 += address;
    if (self->field_0x10->field_0x20)
        self->field_0x10->field_0x20 += address;

    UnkTrackedBlock_71001b387c* block = self->field_0x10;
    if (block->field_0x28) {
        fn_710015f810(reinterpret_cast<UnkRenderTargetSlot*>(&self->field_0x38), block->field_0x8,
                                     block->field_0x10, block->field_0x14, block->field_0xc,
                                     reinterpret_cast<void*>(block->field_0x28), block + 1, block->field_0x18, 0);
        self->field_0x18 = self->field_0x10->field_0x4;
        self->field_0x1c = self->field_0x10->field_0xc;
        self->field_0x20 = self->field_0x10->field_0x10;
        self->field_0x24 = self->field_0x10->field_0x14;
        self->field_0x28 = self->field_0x10->field_0x18;
        base::global::CStrId name(reinterpret_cast<const char*>(self->field_0x10->field_0x20), true);
        self->field_0x30.ReleaseAndTake(name);
    }
    self->field_0x0 = 1;
}
