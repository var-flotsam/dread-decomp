#pragma once

// The unit of src/game/UnkTU395: its entries of 16 bytes and their list, whose copy and assignment are out of line there
// (fn_71002cbc20, fn_71002cbddc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkEntry16_ovb0180 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;

    UnkEntry16_ovb0180(const UnkEntry16_ovb0180& other) { __builtin_memcpy(this, &other, sizeof(*this)); }
};
using UnkEntries16_ovb0180 = base::global::CRntVector<UnkEntry16_ovb0180>;

struct UnkEntryList16 {
    UnkEntries16_ovb0180 list;
    UnkEntryList16() : list(0xf) {}
    UnkEntryList16(const UnkEntryList16& other) asm("fn_71002cbc20");
    UnkEntryList16& operator=(const UnkEntryList16& other) asm("fn_71002cbddc");
    ~UnkEntryList16() { list.Free(); }
};
