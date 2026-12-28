// CCharClassAutclastAIComponent unit (tools/tu_map.py): a state code. The base code from fn_710041b180
// (src/game/CCharClassRobotAIComponent/CCharClassRobotAIComponent_State.cpp) becomes 2 while the actor's
// character class (+0x220) runs the class fn_7100ce9338 names, else 1 while it runs the class fn_7100bfca98
// names (the same pattern as CCharClassShakernautAIComponent_b39.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharClassRobotAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

// Declared as src/game/CCharClassRobotAIComponent/CCharClassRobotAIComponent_State.cpp defines it.
struct UnkActor621;

// True when the actor has a character class (+0x220) and it is in a track of the class the getter names.
static inline bool IsInTrackOfClass(UnkActor* actor, const base::reflection::CClass* (*getter)()) {
    UnkAnimationComponent* cls = static_cast<UnkAnimationComponent*>(actor->field_0x220);
    return cls && fn_710117b348(cls, getter());
}

u32 fn_71003ba368(void* self, UnkActor* arg, UnkActor621* actor) {
    u32 state = fn_710041b180(self, arg, actor);
    if (IsInTrackOfClass(arg, fn_7100ce9338))
        return 2;
    if (IsInTrackOfClass(arg, fn_7100bfca98))
        return 1;
    return state;
}
