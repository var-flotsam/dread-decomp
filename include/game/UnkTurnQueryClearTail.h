#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTurnQuery.h"

// Sets the block's vtable and clears its members from +0x1c on. ClearTurnQuery (game/UnkTurnQueryClear.h) clears the
// ones before them too.
inline void ClearTurnQueryTail(UnkTurnQuery* query) {
    query->vtable = g_unk_7101a24b58 + 2;
    query->field_0x1c = 0;
    query->field_0x34 = 0;
    query->field_0x20 = 0;
    query->field_0x28 = 0;
    query->field_0x30 = 0;
}
