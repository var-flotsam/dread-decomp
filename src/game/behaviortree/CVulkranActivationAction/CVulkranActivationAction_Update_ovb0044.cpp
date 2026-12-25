// behaviortree::CVulkranActivationAction's unit (tools/tu_map.py unit 1081).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActivationAction_ovb0044.h"
#include "game/UnkActivationOwner_ovb0044.h"
#include "types.h"

using base::reflection::ReflectedObject;

bool fn_71006dcdec(ReflectedObject* ai);

// Updates the action: while the owner's AI component (+0x240), as a CVulkranAIComponent, says
// fn_71006dcdec holds, the action runs on (5); otherwise it ends (2).
static inline bool IsActivating(UnkActivationAction_ovb0044* self) {
    ReflectedObject* ai = self->owner->ai;
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_71006db2b8()))
        return false;
    return fn_71006dcdec(ai);
}

u32 fn_71006d6f88(UnkActivationAction_ovb0044* self) {
    return IsActivating(self) ? 5 : 2;
}
