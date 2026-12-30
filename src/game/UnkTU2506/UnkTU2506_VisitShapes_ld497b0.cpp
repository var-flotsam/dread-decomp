// Unit 2506: hands every shape of the collision groups and of the loose list to the pair test
// (fn_7100d498fc) with one shape's settings, deferring removals while the lists are walked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPairTest_ld497b0.h"
#include "game/UnkScenarioSub.h"
#include "game/UnkShapeGroups_ld47a40.h"
#include "game/UnkShapeRecord_ld47a40.h"
#include "game/UnkTU2178.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU2510.h"
#include "types.h"

void fn_7100d498fc(UnkPairTest_ld497b0* test, UnkShape_ld47a40* other);

void fn_7100d497b0(UnkWorld_ld47a40* self, UnkTracker_ld47a40* tracker, f32 time, UnkShape_ld47a40* shape, u16 flags,
                   u32 layers, u32 value, const UnkBounds_ld47a40* bounds) {
    UnkShapeGroups_ld47a40* groups = reinterpret_cast<UnkShapeGroups_ld47a40*>(tracker);
    UnkPairTest_ld497b0 test = {shape, value, layers, flags, time, *bounds, self};

    for (UnkShapeGroup_ld47a40& group : *groups) {
        group.field_0x38 = true;
        ++group.field_0x3c;
        for (UnkRecordIter_ld47a40 it = group.field_0x10.Records(); it.it != it.last; ++it.it)
            fn_7100d498fc(&test, *it.it ? (*it.it)->shape : nullptr);
        fn_7100c78914(&group);
    }

    const bool pending = groups->field_0x58;
    groups->field_0x58 = false;
    // The array at +0x90, outside the groups.
    for (UnkRecordIter_ld47a40 it = groups->field_0x90.Records(); it.it != it.last; ++it.it) {
        if (UnkShape_ld47a40* other = *it.it ? (*it.it)->shape : nullptr)
            fn_7100d498fc(&test, other);
    }
    groups->field_0x58 = pending;
    if (pending)
        fn_7100d59dd8(reinterpret_cast<UnkScenarioSub*>(groups));
}
