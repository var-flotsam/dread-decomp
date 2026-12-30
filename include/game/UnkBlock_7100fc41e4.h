#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/UnkTU57.h"
#include "types.h"

// A string built with a reserved size.
struct UnkSizedString_7100fc41e4 {
    alignas(8) u8 storage[sizeof(base::global::CRntString)];

    explicit UnkSizedString_7100fc41e4(u32 size) {
        fn_710007eba0(reinterpret_cast<UnkString_7100fc4b34*>(this), size);
    }
    ~UnkSizedString_7100fc41e4() { reinterpret_cast<base::global::CRntString*>(this)->~CRntString(); }
};

// Zeroed bytes with the word that follows them.
struct alignas(4) UnkZeroedBytes_7100fc41e4 {
    u8 field_0x0[0x25];
    u32 field_0x28;

    UnkZeroedBytes_7100fc41e4() : field_0x28(0) { __builtin_memset(field_0x0, 0, sizeof(field_0x0)); }
};

// A save slot's data (game/UnkEntryData_b0235.h), as the constructor fills it.
struct UnkBlock_7100fc41e4 {
    bool field_0x0 = false;
    UnkZeroedBytes_7100fc41e4 field_0x4;
    u8 field_0x30[0x16];
    u8 field_0x48[7] __attribute__((aligned(8))) = {};
    bool field_0x4f = true;
    u8 field_0x50[0x1a] = {};
    u8 field_0x6c[0x14] __attribute__((aligned(4))) = {};
    UnkSizedString_7100fc41e4 field_0x80{0};

    UnkBlock_7100fc41e4() { __builtin_memset(field_0x30, 0, sizeof(field_0x30)); }
};
static_assert(sizeof(UnkBlock_7100fc41e4) == 0xb0, "UnkBlock_7100fc41e4 layout");
