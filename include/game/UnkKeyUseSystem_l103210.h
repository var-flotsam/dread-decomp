#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkKeyRecord_l103210 {
    u8 pad_0x0[0x14];
    u32 users;
};

using UnkKeyMap_l103210 = base::global::CRntDictionary<u64, UnkKeyRecord_l103210*>;

struct UnkKeyUser_l103210 {
    u64 id;
    u32 field_0x8;
    u8 pad_0xc[0x8];
    u32 uses;  // 0x14
    u64 key;   // 0x18
};

struct UnkKeyUseSystem_l103210 {
    u8 pad_0x0[0x341];
    bool field_0x341;
    u8 pad_0x342;
    bool field_0x343;
    u8 pad_0x344;
    bool field_0x345;
    u8 pad_0x346[0x2a];
    u32 field_0x370;
    f32 field_0x374;
    u8 pad_0x378[0x400410];
    base::global::CRntDictionary<u32, void*> field_0x400788;
    base::global::CRntDictionary<u32, void*> field_0x4007d0;
    base::global::CRntVector<u64> ids;  // 0x400818
    u8 pad_0x400840[0x28];
    UnkKeyMap_l103210* records;  // 0x400868
    u8 pad_0x400870[0x8];
    base::global::CRntDictionary<u64, UnkKeyUser_l103210*>* field_0x400878;
};
static_assert(__builtin_offsetof(UnkKeyUseSystem_l103210, field_0x370) == 0x370, "layout");
static_assert(__builtin_offsetof(UnkKeyUseSystem_l103210, field_0x400788) == 0x400788, "layout");
static_assert(__builtin_offsetof(UnkKeyUseSystem_l103210, ids) == 0x400818, "layout");
static_assert(__builtin_offsetof(UnkKeyUseSystem_l103210, records) == 0x400868, "layout");
static_assert(__builtin_offsetof(UnkKeyUseSystem_l103210, field_0x400878) == 0x400878, "layout");
