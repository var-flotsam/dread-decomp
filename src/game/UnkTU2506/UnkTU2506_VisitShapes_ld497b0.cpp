// Unit 2506: hands every shape of the collision groups and of the loose list to the pair test
// (fn_7100d498fc) with one shape's settings, deferring removals while the lists are walked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkScenarioSub.h"
#include "game/UnkTU2178.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2510.h"
#include "types.h"

struct UnkShapeRecord_ld47a40 {
    u8 pad_0x0[0x10];
    UnkShape_ld47a40* shape;
};

// Walks a list of record slots, skipping the empty ones.
struct UnkRecordIter_ld47a40 {
    UnkShapeRecord_ld47a40** it;
    UnkShapeRecord_ld47a40** last;

    // Moves to the first filled slot from the current one; false once past the end.
    bool FindLive() {
        while (it != last) {
            if (*it)
                return true;
            ++it;
        }
        return false;
    }
};

#pragma pack(push, 4)
struct UnkRecordList_ld47a40 {
    UnkShapeRecord_ld47a40** data;
    u32 count;

    UnkRecordIter_ld47a40 Records() const { return UnkRecordIter_ld47a40{data, data + count}; }
};

struct UnkShapeGroup_ld47a40 {
    u8 pad_0x0[0x10];
    UnkRecordList_ld47a40 records;  // 0x10
    u8 pad_0x1c[0x1c];
    bool iterating;                 // 0x38
    u8 pad_0x39[0x3];
    u32 iteration_depth;            // 0x3c
    u8 pad_0x40[0x50];
};
static_assert(sizeof(UnkShapeGroup_ld47a40) == 0x90, "layout");

struct UnkTracker_ld47a40 {
    u8 pad_0x0[0x58];
    bool pending;                  // 0x58
    u8 pad_0x59[0x37];
    UnkRecordList_ld47a40 loose;   // 0x90
    u8 pad_0x9c[0x1c];
    u32 group_count;               // 0xb8
    u8 storage[0x90];              // 0xbc, group_count groups

    UnkShapeGroup_ld47a40* begin() { return reinterpret_cast<UnkShapeGroup_ld47a40*>(storage); }
    UnkShapeGroup_ld47a40* end() { return begin() + group_count; }
};
static_assert(__builtin_offsetof(UnkTracker_ld47a40, storage) == 0xbc, "layout");
#pragma pack(pop)

// The pair test's settings, held by reference as a capturing lambda would.
struct UnkPairTest_ld497b0 {
    UnkShape_ld47a40*& shape;
    u32& value;
    u32& layers;
    u16& flags;
    f32& time;
    const UnkBounds_ld47a40& bounds;
    UnkWorld_ld47a40* world;
};

void fn_7100d498fc(UnkPairTest_ld497b0* test, UnkShape_ld47a40* other);

void fn_7100d497b0(UnkWorld_ld47a40* self, UnkTracker_ld47a40* tracker, f32 time, UnkShape_ld47a40* shape, u16 flags,
                   u32 layers, u32 value, const UnkBounds_ld47a40* bounds) {
    UnkPairTest_ld497b0 test = {shape, value, layers, flags, time, *bounds, self};

    for (UnkShapeGroup_ld47a40& group : *tracker) {
        group.iterating = true;
        ++group.iteration_depth;
        for (UnkRecordIter_ld47a40 it = group.records.Records(); it.it != it.last; ++it.it)
            fn_7100d498fc(&test, *it.it ? (*it.it)->shape : nullptr);
        fn_7100c78914(&group);
    }

    const bool pending = tracker->pending;
    tracker->pending = false;
    for (UnkRecordIter_ld47a40 it = tracker->loose.Records(); it.it != it.last; ++it.it) {
        if (UnkShape_ld47a40* other = *it.it ? (*it.it)->shape : nullptr)
            fn_7100d498fc(&test, other);
    }
    tracker->pending = pending;
    if (pending)
        fn_7100d59dd8(reinterpret_cast<UnkScenarioSub*>(tracker));
}
