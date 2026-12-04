// Unit 2510: finds the slot of the tracker's pointer array (+0x8, count at +0x10) whose entry is set and
// refers to `object` (+0x10); the end slot when there is none. Names and layouts are placeholders.
#include <algorithm>

#include "types.h"

struct UnkTrackedObject_ld5a990;

struct UnkTrackedEntry_ld5a990 {
    u8 pad_0x0[0x10];
    UnkTrackedObject_ld5a990* object;  // 0x10
};

struct UnkTracker_ld5a990 {
    u8 pad_0x0[8];
    UnkTrackedEntry_ld5a990** data;  // 0x8
    u32 count;                       // 0x10
};

// As its caller (src/game/UnkTU2577/UnkTU2577_SubAreaMgr_ovb0189.cpp) declares it; its views are cast to this
// file's.
struct UnkAreaTracker_b189;
struct UnkAreaObject_b189;

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
UnkAreaObject_b189** fn_7100d5a990(UnkAreaTracker_b189* area_tracker, UnkAreaObject_b189* area_object) {
    UnkTracker_ld5a990* tracker = reinterpret_cast<UnkTracker_ld5a990*>(area_tracker);
    UnkTrackedObject_ld5a990* object = reinterpret_cast<UnkTrackedObject_ld5a990*>(area_object);
    UnkTrackedEntry_ld5a990** begin = tracker->data;
    UnkTrackedEntry_ld5a990** end = begin + tracker->count;
    UnkTrackedEntry_ld5a990** found = std::find_if(begin, end, [object](const UnkTrackedEntry_ld5a990* entry) {
        return entry && entry->object == object;
    });
    return reinterpret_cast<UnkAreaObject_b189**>(found);
}
