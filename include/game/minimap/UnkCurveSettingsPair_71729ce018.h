#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCurveSettings.h"

// A value of the dictionary g_unk_71729ce018 (game/UnkTU2567.h): two curves' settings.
struct UnkCurveSettingsPair_71729ce018 {
    UnkCurveSettings field_0x0;
    UnkCurveSettings field_0x80;
};
static_assert(sizeof(UnkCurveSettingsPair_71729ce018) == 0x100, "UnkCurveSettingsPair_71729ce018 layout");
