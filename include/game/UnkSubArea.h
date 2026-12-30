#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// A sub-area (a placeholder for the fields used here): two ids and a flag.
// A sub-area (a placeholder for the fields used here): its first id.
// A sub-area (a placeholder for the fields used here): two ids.
struct UnkSubArea {
    base::global::CStrId field_0x0;
    u8 pad_0x8[0x30];
    u8 field_0x38[0x18];  // passed to fn_7100ee8044 as the previous sub-area's part
    base::global::CStrId field_0x50;
    u8 pad_0x58[0x58];
    base::global::CRntVector<base::global::CStrId> field_0xb0;
    u8 pad_0xd8[0x2d];
    bool field_0x105;
    u8 pad_0x106[0x4a];
    base::global::CRntVector<base::global::CStrId> field_0x150;
    u8 pad_0x178[0x8];
    bool field_0x180;
    bool field_0x181;
};
