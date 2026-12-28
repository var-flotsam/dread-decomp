#pragma once

// The behaviour-tree observer (CBTObserverComponent's unit, tools/tu_map.py unit 2216) as its first callback
// (fn_7100caacd0) reads it: the map at +0x128 of deferred callback sets keyed by numeric ids, kept as two
// parallel arrays (base/UnkParallelFind.h). The constructor in src/game/CBTObserverComponent.cpp lays the same
// object out as UnkBTObserver, with an untyped pair of arrays at +0x128.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "types.h"

namespace base {
template <class Arg>
struct DeferredCallback;
}  // namespace base

// The callbacks told of an event under one id (fn_7100ca0118 calls them).
using UnkObserverSlot = base::DeferredSet<base::DeferredCallback<const void*>>;

struct UnkObserverSlotMap {
    u8 pad_0x0[0x128];
    UnkObserverSlot* values;  // 0x128
    u32* keys;                // 0x130
    u32 count;                // 0x138
};
