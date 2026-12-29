#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../src/game_aca57c/UnkBufferString.h"
#include "base/global/UnkMoveBuiltString.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkBufferStringPool.h"
#include "types.h"

struct UnkKeyed118Words5 {
    u32 field_0x0[5];
};
struct UnkKeyed118Words3 {
    u32 field_0x0[3];
};
struct UnkKeyed118Halves3 {
    u16 field_0x0[3];
};

// The part of a 0x118-byte value from +0x40 on (0xd8 bytes).
struct UnkKeyed118Value_0x40 {
    UnkKeyed118Words5 field_0x0;
    u32 unk_0x14;
    UnkMoveBuiltString field_0x18;
    u32 field_0x48;
    u32 unk_0x4c;
    UnkKeyed118Words3 field_0x50;
    UnkBufferString<0x20, g_unk_7101a1b5a0> field_0x60;
    u32 field_0xc8;
    u32 unk_0xcc;
    UnkKeyed118Halves3 field_0xd0;

    UnkKeyed118Value_0x40(UnkKeyed118Value_0x40&& other)
        : field_0x0(other.field_0x0), field_0x18(static_cast<UnkMoveBuiltString&&>(other.field_0x18)),
          field_0x48(other.field_0x48), field_0x50(other.field_0x50), field_0x60(other.field_0x60),
          field_0xc8(other.field_0xc8), field_0xd0(other.field_0xd0) {}
};

// A 0x118-byte value of the array keyed by u32 that fn_7100eae988 appends to.
struct UnkKeyed118Value {
    u64 field_0x0;
    UnkMovedStrId field_0x8;
    UnkMovedStrId field_0x10;
    UnkMovedStrId field_0x18;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u32 unk_0x3c;
    UnkKeyed118Value_0x40 field_0x40;

    UnkKeyed118Value(UnkKeyed118Value&& other)
        : field_0x0(other.field_0x0), field_0x8(static_cast<UnkMovedStrId&&>(other.field_0x8)),
          field_0x10(static_cast<UnkMovedStrId&&>(other.field_0x10)),
          field_0x18(static_cast<UnkMovedStrId&&>(other.field_0x18)), field_0x20(other.field_0x20),
          field_0x24(other.field_0x24), field_0x28(other.field_0x28), field_0x2c(other.field_0x2c),
          field_0x30(other.field_0x30), field_0x34(other.field_0x34), field_0x38(other.field_0x38),
          field_0x40(static_cast<UnkKeyed118Value_0x40&&>(other.field_0x40)) {}
};
static_assert(sizeof(UnkKeyed118Value) == 0x118, "UnkKeyed118Value layout");
