// CCharClassSabotoruAIComponent's unit (tools/tu_map.py; the name from reflection): a state code
// from the actor's component at +0x2f8 while the state at +0x600 is 1: 1 when fn_710092b6f8 holds,
// else 4 (the shape of fn_71003bd180).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CMeleeComponent.h"
#include "types.h"

struct UnkSabotoruAI_b45a2 {
    u8 pad_0x0[0x600];
    s32 state;
};

struct UnkSabotoruActor_b45a2 {
    u8 pad_0x0[0x2f8];
    void* component;
};

static inline bool StateOneComponentPasses_7100677398(UnkSabotoruAI_b45a2* self, UnkSabotoruActor_b45a2* actor) {
    if (actor == nullptr || self->state != 1)
        return false;
    void* component = actor->component;
    if (component == nullptr)
        return false;
    return fn_710092b6f8(component);
}

u32 fn_7100677398(UnkSabotoruAI_b45a2* self, void* arg, UnkSabotoruActor_b45a2* actor) {
    return StateOneComponentPasses_7100677398(self, actor) ? 1 : 4;
}
