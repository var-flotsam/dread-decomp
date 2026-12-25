#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkValuesIdHalf.h"
#include "game/UnkIdPolyRecord.h"
#include "types.h"

// A record whose leading part is assigned by fn_710011dac0 (after two values and a flag set
// on assignment), then a value and the arrays record.
struct UnkPartsRecord {
    u64 unk_0x0[5];
    u32 field_0x28;
    bool field_0x2c;
    bool field_0x2d;
    u64 unk_0x30[2];
    u32 field_0x40;
    UnkArraysRecord arrays;

    UnkPartsRecord& operator=(const UnkPartsRecord& other);
};
inline UnkPartsRecord& UnkPartsRecord::operator=(const UnkPartsRecord& other) {
    field_0x28 = other.field_0x28;
    field_0x2c = other.field_0x2c;
    field_0x2d = true;
    fn_710011dac0(this, &other);
    field_0x40 = other.field_0x40;
    fn_7100e4f444(&arrays, &other.arrays);
    return *this;
}
