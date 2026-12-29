#pragma once

// An object of CAimComponent's unit (tools/tu_map.py unit 437) with two key lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiRoot.h"
#include "types.h"

struct UnkAimKeyListOwner {
    u8 unk_0x0[0x6e8];
    UnkGuiKeyList list_0x6e8;
    u8 unk_0x718[0x80];
    UnkGuiKeyList list_0x798;
};
