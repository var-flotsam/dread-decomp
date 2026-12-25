// CCharClassRodotukAIComponent's unit (tools/tu_map.py unit 991): the same state code as fn_710041b180
// (src/game/CCharClassRobotAIComponent/CCharClassRobotAIComponent_State.cpp): 4 without the actor's
// component at +0x2f8, else 5 or 4 by fn_710092b6f8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CMeleeComponent.h"
#include "types.h"

struct UnkActor991 {
    u8 pad_0x0[0x2f8];
    void* component;  // 0x2f8
};

static inline bool CheckActorComponent(UnkActor991* actor) {
    if (actor == nullptr)
        return false;
    void* component = actor->component;
    if (component == nullptr)
        return false;
    return fn_710092b6f8(component);
}

u32 fn_710066fbc0(void* self, void* arg, UnkActor991* actor) {
    u32 state = 4;
    if (CheckActorComponent(actor))
        state = 5;
    return state;
}
