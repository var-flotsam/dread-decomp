#pragma once

// The runs of timeline entries fn_710006b990 finds (tools/tu_map.py unit 45, defined in
// src/game/nn/time/time_Timeline_ovb0044.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTimelineEntry_ovb0044;    // an entry, filed under the id at +0x8
struct UnkTimelineEntries_ovb0044;  // a vector of entries (pointer and count)

// A run of entries: the first and how many (returned in memory: its copy is user-written).
struct UnkTimelineRun_ovb0044 {
    UnkTimelineEntry_ovb0044** first;
    s64 count;

    UnkTimelineRun_ovb0044() : first(nullptr), count(0) {}
    UnkTimelineRun_ovb0044(UnkTimelineEntry_ovb0044** f, s64 n) : first(f), count(n) {}
    UnkTimelineRun_ovb0044(const UnkTimelineRun_ovb0044& o) : first(o.first), count(o.count) {}
};

// The first run of consecutive entries with the id (empty when there is none).
UnkTimelineRun_ovb0044 fn_710006b990(UnkTimelineEntries_ovb0044* self, u64 id);
