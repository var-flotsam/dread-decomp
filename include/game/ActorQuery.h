#pragma once

// A function called with an actor, and the context it was given: CPickableComponent asks one whether an actor may
// pick its owner up (fn_71009cd9e0, which goes on when it says yes) and tells another who did (fn_71009cdcf4). The name
// is inferred: no RTTI, reflected type or string names it. Null when nobody asked to be called.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

class CActor;

struct ActorQuery {
    void* context;
    bool (*fn)(void* context, CActor* actor);
};
static_assert(sizeof(ActorQuery) == 0x10, "ActorQuery layout");
