#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../src/game_aca57c/UnkBufferString.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkIdWords4.h"
#include "game/UnkWord_b49.h"
#include "game/UnkWords5.h"
#include "types.h"

// The 0xc8-byte record that fn_7100e6c960 destroys: three string ids, taken over on a move, a u64 after the first, a
// string with 0x40 bytes of storage and plain values.
struct UnkIdsString40_b49 {
    UnkMovedStrId field_0x0;
    u64 field_0x8;
    UnkMovedStrId field_0x10;
    UnkMovedStrId field_0x18;
    UnkBufferString<0x40, g_inline_string_64_allocator_vtable> field_0x20;
    UnkWord_b49 field_0xa8;
    UnkWord_b49 field_0xac;
    UnkWordBlock5 field_0xb0;
};
static_assert(sizeof(UnkIdsString40_b49) == 0xc8, "UnkIdsString40_b49 layout");
