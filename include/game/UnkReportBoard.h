#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkRecord_7101147868.h"

// A report board (0x30 bytes): the records and a flag.
struct UnkReportBoard {
    base::global::CRntVector<UnkRecord_7101147868> records{0xf};
    bool flag_0x28 = true;
};
static_assert(sizeof(UnkReportBoard) == 0x30, "UnkReportBoard layout");
