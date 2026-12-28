#pragma once

// The cutscene manager (tools/tu_map.py unit 2730; the singleton g_unk_7101d47330), as far as the sources that
// include this know it: the names of the cutscenes not played yet and the blackboard section the played flags
// live in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkCutsceneManager {
    u8 pad_0x0[0xae8];
    base::UnkStrIdVec unplayed;  // 0xae8: filled by fn_7101198978
    u8 pad_0xb10[0xb18 - 0xb10];
    base::global::CStrId section;  // 0xb18
};
static_assert(__builtin_offsetof(UnkCutsceneManager, unplayed) == 0xae8, "placeholder layout");
static_assert(__builtin_offsetof(UnkCutsceneManager, section) == 0xb18, "placeholder layout");
