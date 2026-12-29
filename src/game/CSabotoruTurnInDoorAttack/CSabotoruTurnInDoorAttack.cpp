// CSabotoruTurnInDoorAttack: fn_7100673b60 runs the attack base step (fn_71003609b8), then, when the
// weak handle at +0x50 still has a target, hands the target the object at +0x38 (fn_710117b3f0) and
// drops the handle (as fn_71005c7210); finally tells the actor's AI component (+0x240), when it is
// a CSabotoruAIComponent, fn_7100679410 with 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CSabotoruAIComponent.h"
#include "game/UnkAttack.h"
#include "game/UnkLinkedAttack.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkSabotoruTurnInDoor;  // a UnkLinkedAttack

void CSabotoruTurnInDoorAttack_UnhookLinkAndNotifyAI(UnkSabotoruTurnInDoor* attack) {
    auto* self = reinterpret_cast<UnkLinkedAttack*>(attack);
    fn_71003609b8(self);
    if (WeakHandle* handle = self->field_0x50) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->field_0x38);
        ResetRef(&self->field_0x50);
    }
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->field_0x8->field_0x240);
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100677dd4()))
        fn_7100679410(ai, true);
}
