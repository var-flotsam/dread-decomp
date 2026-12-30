#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CGameObject.h"
#include "game/CReserveTankInfo.h"
#include "types.h"

// The first 0x10 bytes of the objects with the vtable g_unk_7101caa4d0: fn_7101043904 (game/CGameObject.h)
// constructs them, then the vtable is set. Two ids follow at +0x10 and +0x20
// (src/game/CReserveTankInfo/CReserveTankInfo.cpp).
struct UnkObject_7101caa4d0 {
    void** vtable;
    u8 pad_0x8[0x8];

    UnkObject_7101caa4d0() {
        fn_7101043904(this);
        vtable = reinterpret_cast<void**>(g_unk_7101caa4d0) + 2;
    }
};
