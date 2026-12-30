#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRecordIter_ld47a40.h"
#include "types.h"

#pragma pack(push, 4)
struct UnkShapeRecordArray_ld47a40 {
    UnkShapeRecord_ld47a40** data;
    u32 count;

    UnkRecordIter_ld47a40 Records() const { return UnkRecordIter_ld47a40{data, data + count}; }
};

struct UnkShapeGroup_ld47a40 {
    u8 pad_0x0[0x10];
    UnkShapeRecordArray_ld47a40 field_0x10;
    u8 pad_0x1c[0x1c];
    bool field_0x38;
    u8 pad_0x39[0x3];
    u32 field_0x3c;
    u8 pad_0x40[0x50];
};
static_assert(sizeof(UnkShapeGroup_ld47a40) == 0x90, "layout");

struct UnkShapeGroups_ld47a40 {
    u8 pad_0x0[0x58];
    bool field_0x58;
    u8 pad_0x59[0x37];
    UnkShapeRecordArray_ld47a40 field_0x90;
    u8 pad_0x9c[0x1c];
    u32 group_count;   // 0xb8
    u8 storage[0x90];  // 0xbc, group_count groups

    UnkShapeGroup_ld47a40* begin() { return reinterpret_cast<UnkShapeGroup_ld47a40*>(storage); }
    UnkShapeGroup_ld47a40* end() { return begin() + group_count; }
};
static_assert(__builtin_offsetof(UnkShapeGroups_ld47a40, storage) == 0xbc, "layout");
#pragma pack(pop)
