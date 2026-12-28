#pragma once

// UnkIdPolyRecord: one definition for the 4 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHandleCallbackSet.h"
#include "game/UnkTU2563.h"
#include "types.h"

// Four values, an id, a record assigned by fn_7100e4f444 and a value.
struct UnkArraysRecord {
    u64 unk_0x0[0xc];
};

// An id, a value, an array of polymorphic records (assigned by fn_7100e4e898), flags, values
// and two arrays records.
struct UnkPolyVector {
    u64 unk_0x0[5];

    UnkPolyVector& operator=(const UnkPolyVector& other);
};

struct UnkIdPolyRecord {
    base::global::CStrId id;
    u32 field_0x8;
    u64 unk_0x10;
    UnkPolyVector records;
    bool field_0x40;
    u8 unk_0x41[0x1f];
    bool field_0x60;
    u32 field_0x64;
    u32 field_0x68;
    u32 field_0x6c;
    u32 field_0x70;
    UnkArraysRecord first;
    UnkArraysRecord second;

    __attribute__((always_inline)) UnkIdPolyRecord& operator=(const UnkIdPolyRecord& other) {
        id = other.id;
        field_0x8 = other.field_0x8;
        records = other.records;
        field_0x40 = other.field_0x40;
        field_0x60 = other.field_0x60;
        field_0x64 = other.field_0x64;
        field_0x68 = other.field_0x68;
        field_0x6c = other.field_0x6c;
        field_0x70 = other.field_0x70;
        fn_7100e4f444(&first, &other.first);
        fn_7100e4f444(&second, &other.second);
        return *this;
    }
};
