#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTurnQuery.h"

// Sets the block's vtable and clears its members. UnkTakumakuQuery_b58 (game/UnkTakumakuQuery_b58.h) is another view of
// the block, whose constructor does the same.
inline void ClearTurnQuery(UnkTurnQuery* query) {
    query->vtable = g_unk_7101a24b58 + 2;
    query->field_0x1c = 0;
    query->field_0x34 = 0;
    query->field_0x20 = 0;
    query->field_0x28 = 0;
    query->field_0x30 = 0;
    query->field_0x8.x = 0.0f;
    query->field_0x8.y = 0.0f;
    query->field_0x8.z = 0.0f;
    query->field_0x14 = 0;
}
