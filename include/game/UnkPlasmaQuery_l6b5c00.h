#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityShinespark.h"
#include "game/UnkPlasmaHit_l6b5c00.h"
#include "game/UnkTU365.h"

struct UnkPlasmaQuery_l6b5c00 {
    void** vtable;
    UnkPlasmaHit_l6b5c00 hit;
    bool field_0x50;

    UnkPlasmaQuery_l6b5c00() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkPlasmaQuery_l6b5c00() { vtable = g_unk_7101a20ed8 + 2; }
};
