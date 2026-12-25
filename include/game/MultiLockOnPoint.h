#pragma once

// What CMultiLockOnBlockComponent keeps for each point of its block (the names are inferred: no RTTI, reflected type
// or string names it). CMultiLockOnBlockComponent_MarkPointLocked marks a point locked, zeroes its time and plays
// `lock_timeline` on the block; the update (fn_71008831d8) counts the time and at the tunable's limit takes the lock
// off again and plays `relax_timeline`. `activated` says whether the hit that locked it activates it: the block opens
// once every point is locked and activated.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

class CActor;

struct MultiLockOnPoint {
    bool locked;
    f32 lock_time;
    base::global::CStrId lock_timeline;
    base::global::CStrId relax_timeline;
    bool activated;
};
static_assert(sizeof(MultiLockOnPoint) == 0x20, "MultiLockOnPoint layout");
