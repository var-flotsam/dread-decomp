// Unit 2510: finds the slot of the tracker's pointer array (+0x8, count at +0x10) whose entry is set and
// refers to `object` (+0x10); the end slot when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkIter.h"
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

    UnkIter<UnkTrackedEntry_ld5a990*> begin() { return {data}; }
    UnkIter<UnkTrackedEntry_ld5a990*> end() { return {data + count}; }
    UnkIter<UnkTrackedEntry_ld5a990*> Find(const UnkTrackedObject_ld5a990* object) {
        for (UnkIter<UnkTrackedEntry_ld5a990*> it = begin(); it != end(); ++it)
            if (*it && (*it)->object == object)
                return it;
        return end();
    }
};

// As its caller (src/game/UnkTU2577/UnkTU2577_SubAreaMgr_ovb0189.cpp) declares it; its views are cast to this
// file's.
struct UnkAreaTracker_b189;
struct UnkAreaObject_b189;

// NON_MATCHING(minor): order: the loop's pointer and its byte counter are set up and stepped in the other order, so
// their registers are exchanged.
UnkAreaObject_b189** fn_7100d5a990(UnkAreaTracker_b189* area_tracker, UnkAreaObject_b189* area_object) {
    UnkTracker_ld5a990* tracker = reinterpret_cast<UnkTracker_ld5a990*>(area_tracker);
    UnkTrackedObject_ld5a990* object = reinterpret_cast<UnkTrackedObject_ld5a990*>(area_object);
    return reinterpret_cast<UnkAreaObject_b189**>(tracker->Find(object).p);
}
