#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

// A weak reference and three words after it.
struct UnkTriggerWeakRecord {
    WeakHandle* handle;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;

    // The copy-assignment, out of line (fn_7100a64a58): the handle of the other's target is taken
    // (created on first use) unless both are the same record.
    UnkTriggerWeakRecord& operator=(const UnkTriggerWeakRecord& other) asm("fn_7100a64a58");
};
static_assert(sizeof(UnkTriggerWeakRecord) == 0x18, "UnkTriggerWeakRecord layout");
