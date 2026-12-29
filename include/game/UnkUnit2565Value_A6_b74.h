#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU2563.h"
#include "types.h"

struct UnkUnit2565Base_A6_b74 {
    char* vtable;
    u8 data[0x5f54];

    UnkUnit2565Base_A6_b74(const UnkUnit2565Base_A6_b74& o) : vtable(reinterpret_cast<char*>(g_unk_7101aa9d38) + 0x10) {
        __builtin_memcpy(data, o.data, sizeof(data));
    }
};

struct UnkUnit2565Value_A6_b74 {
    base::global::CStrId id;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    UnkUnit2565Base_A6_b74 base;

    UnkUnit2565Value_A6_b74(const UnkUnit2565Value_A6_b74& o)
        : id(o.id), field_0x8(o.field_0x8), field_0xc(o.field_0xc), field_0x10(o.field_0x10), field_0x14(o.field_0x14),
          base(o.base) {}
};
static_assert(sizeof(UnkUnit2565Value_A6_b74) == 0x5f78, "UnkUnit2565Value_A6_b74 layout");
