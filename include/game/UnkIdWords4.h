#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkWord_b49.h"
#include "types.h"

// A 0x18-byte record: a string id taken over on a move (released in two steps when destroyed) and four words. The
// record of game/UnkIdWords4_e711dc.h, which copies its id.
struct UnkIdWords4 {
    UnkMovedStrId id;
    UnkWord_b49 field_0x8;
    UnkWord_b49 field_0xc;
    UnkWord_b49 field_0x10;
    UnkWord_b49 field_0x14;

    UnkIdWords4(UnkIdWords4&& other) = default;
    ~UnkIdWords4() { reinterpret_cast<base::global::CStrId*>(&id)->Reset(); }
};
static_assert(sizeof(UnkIdWords4) == 0x18, "UnkIdWords4 layout");
