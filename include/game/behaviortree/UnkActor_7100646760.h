#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/UnkQuetzoaFollowInPath_l646760.h"
#include "types.h"

// Another view of UnkActor (game/UnkActor.h): what +0x18 of UnkQuetzoaFollowInPath_l646760
// (game/behaviortree/UnkQuetzoaFollowInPath_l646760.h) points to.
struct UnkActor_7100646760 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x240 - 0x38 - sizeof(Transform)];
    base::reflection::ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298
};

inline UnkActor_7100646760* Actor_0x18(const UnkQuetzoaFollowInPath_l646760* self) {
    return reinterpret_cast<UnkActor_7100646760*>(self->owner);
}
