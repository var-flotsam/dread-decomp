#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkStrIdField.h"
#include "game/UnkTU2528.h"
#include "types.h"

// An element of UnkLightsArray_b42a3 (game/UnkLightsArray_b42a3.h): moved by fn_7100d9b18c, its two ids released after.
struct UnkLightsElem_7100d9b18c {
    u8 pad_0x0[0x8];
    UnkStrIdField field_0x8;
    UnkStrIdField field_0x10;
    u8 pad_0x18[0x48];

    UnkLightsElem_7100d9b18c(UnkLightsElem_7100d9b18c&& other) {
        fn_7100d9b18c(reinterpret_cast<UnkIdRecord60*>(this), reinterpret_cast<UnkIdRecord60*>(&other));
    }
    ~UnkLightsElem_7100d9b18c() {
        field_0x10.Release();
        field_0x8.Release();
    }
};
