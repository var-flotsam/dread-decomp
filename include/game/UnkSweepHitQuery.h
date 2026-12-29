#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityShinespark.h"
#include "game/UnkCollisionHit_l64b884.h"
#include "game/UnkTU365.h"
#include "types.h"

// The hit query a segment or sweep test fills.
struct UnkSweepHitQuery {
    void** vtable;
    UnkCollisionHit_l64b884 hit;
    bool field_0x50;

    UnkSweepHitQuery() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkSweepHitQuery() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(sizeof(UnkSweepHitQuery) == 0x58, "UnkSweepHitQuery layout");
