// Unit 2702 (CAIComponent): undoes fn_7101111060. When the component's flag is set, clears it and, while
// the owner's navigation follows a record of kind 2 or 4, resets the owner's animation channels and hands
// the navigation a parameter block of that kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <atomic>

#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAIComponent.h"
#include "game/UnkTU2702Component.h"
#include "game/UnkTU2702ComponentVtbl.h"
#include "game/UnkTU2702NavOptions.h"
#include "game/UnkTU2702NavRequest.h"
#include "game/UnkTU2702NavRequest4.h"
#include "game/UnkTU2702NavState.h"
#include "game/UnkTU2702OptValue.h"
#include "game/UnkTU2702Owner.h"
#include "game/UnkTU2702Settings.h"
#include "game/behaviortree/CFlyingFollowPathAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

// The counted handle target through which the navigation holds it; the object is at +0x10.
struct UnkTU2702NavTarget : base::RefCounted {
    std::atomic<UnkTU2702NavState*> object;

    UnkTU2702NavState* Get() const { return object.load(std::memory_order_relaxed); }
};

// The handle target of what the navigation follows, or null.
static inline UnkTU2702NavTarget* CurrentTarget(UnkNavigation* navigation) {
    UnkTU2702NavTarget** slot = static_cast<UnkTU2702NavTarget**>(navigation->field_0xb0);
    return slot ? *slot : nullptr;
}

void fn_71011113d8(UnkTU2702Component* self) {
    UnkTU2702Owner* owner = self->owner;
    UnkNavigation* navigation = owner->navigation;
    if (navigation == nullptr || !self->field_0x14688 || !self->settings->field_0x49d) {
        return;
    }
    self->field_0x14688 = false;
    UnkTU2702NavTarget* target = CurrentTarget(navigation);
    if (target == nullptr || (target->Get()->kind != 2 && target->Get()->kind != 4)) {
        return;
    }

    UnkActorTarget* animation = owner->animation;
    if (animation != nullptr &&
        fn_7101178e6c(reinterpret_cast<UnkTakumakuComponent*>(animation), 12)) {
        fn_710117662c(animation, 6, 0, false, true, -1.0f);
        fn_7101178e08(animation, 11, false, true, -1.0f);
        fn_7101178e08(animation, 12, false, true, -1.0f);
    }

    target = CurrentTarget(navigation);
    if (target != nullptr && target->Get()->kind == 2) {
        UnkTU2702NavRequest request;
        request.kind = 2;
        UnkTU2702Settings* settings = self->settings;
        request.field_0x18.Set(settings->field_0x4a8);
        request.field_0x3c[4].Set(settings->field_0x4ac);
        fn_71006f4b0c(navigation, &request, 0);
    } else {
        UnkTU2702NavRequest4 request;
        request.kind = 4;
        UnkTU2702Settings* settings = self->settings;
        request.field_0x18.Set(settings->field_0x4a8);
        request.field_0x3c[4].Set(settings->field_0x4ac);
        fn_71006f4b0c(navigation, &request, 0);
    }
}
