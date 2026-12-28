#pragma once

// The dropped-item manager's paired array: 0x78-byte entries (three id pairs at +0x30) and their 8-byte keys.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "game/UnkTU32.h"
#include "types.h"

typedef u64 UnkAliasWord_le2fa5c;

struct UnkIdPairs_le2fa5c {
    u8 pair0[0x18];
    u8 pair1[0x18];
    u8 pair2[0x18];

    ~UnkIdPairs_le2fa5c() {
        fn_7100026f70(reinterpret_cast<UnkIdPair*>(pair2));
        fn_7100026f70(reinterpret_cast<UnkIdPair*>(pair1));
        fn_7100026f70(reinterpret_cast<UnkIdPair*>(pair0));
    }
};

struct UnkEntry_le2fa5c {
    u8 pad_0x0[0x30];
    UnkIdPairs_le2fa5c pairs;  // 0x30
};
static_assert(sizeof(UnkEntry_le2fa5c) == 0x78, "size");

using UnkEntryArray_le2fa5c = base::global::CRntSmallDictionary<UnkAliasWord_le2fa5c, UnkEntry_le2fa5c>;
