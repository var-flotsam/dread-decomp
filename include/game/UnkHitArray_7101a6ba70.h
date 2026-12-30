#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "game/UnkCollisionHit48.h"
#include "game/UnkTU1119.h"
#include "types.h"

// Up to ten hits, kept in place (vtable g_unk_7101a6ba70). fn_7100700d58 is its destructor out of line, which reads it
// as the UnkHitRecordList of game/UnkHitRecordList.h.
struct UnkHitArray_7101a6ba70 {
    void** vtable;
    base::FixedVector<UnkCollisionHit48, 10> hits;

    UnkHitArray_7101a6ba70() { vtable = g_unk_7101a6ba70 + 2; }
    ~UnkHitArray_7101a6ba70() { vtable = g_unk_7101a6ba70 + 2; }
};
static_assert(__builtin_offsetof(UnkHitArray_7101a6ba70, hits.storage) == 0xc, "UnkHitArray_7101a6ba70 layout");
