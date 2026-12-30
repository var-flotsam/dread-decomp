#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

// A 0x120-byte value of the map below: its string id first.
struct UnkElement_7100c9a818 {
    base::global::CStrId id;
    u8 pad_0x8[0x118];

    u64 Key() const { return id.data->Key(); }
};

// What the actions of fn_7100c98b04 and fn_7100c9a818 have at +0x10: an object with a map at +0x80, by key.
struct UnkMapHolder_7100c9a818 {
    u8 pad_0x0[0x80];
    base::global::CRntSmallDictionary<u64, UnkElement_7100c9a818> field_0x80;

    UnkElement_7100c9a818* Get(u64 key) {
        UnkElement_7100c9a818* value = field_0x80.Find(key);
        return value == field_0x80.End() ? nullptr : value;
    }
};
