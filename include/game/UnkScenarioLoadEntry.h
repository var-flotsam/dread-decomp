#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/UnkClearedPtrList.h"
#include "types.h"

// One element (0x208 bytes) of the array fn_7100fc77b0 adds to: strings and the blackboards it is given. The name is
// the one in that function's symbol. fn_7100fc7500 (game/UnkTU2622.h) assigns `scenario` to the string at +0x0, `name`
// to +0x30, `project` to +0x60, `s2` to +0x90 and `s3` to +0xc0.
struct UnkScenarioLoadEntry {
    base::global::CRntString field_0x0;
    base::global::CRntString field_0x30;
    base::global::CRntString field_0x60;
    base::global::CRntString field_0x90;
    base::global::CRntString field_0xc0;
    UnkClearedPtrList blackboards;  // 0xf0
    base::global::CRntString field_0x120;
    u8 unk_0x150[0x88];
    base::global::CRntString field_0x1d8;

    inline ~UnkScenarioLoadEntry() {}
};
static_assert(sizeof(UnkScenarioLoadEntry) == 0x208, "UnkScenarioLoadEntry layout");
