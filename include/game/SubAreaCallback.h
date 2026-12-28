#pragma once

// A callback registered with the sub-area manager (CSubAreaManager, its set at +0xa60; fn_71005c41bc adds and
// fn_71005c4828 removes): the manager calls it when the sub-area changes. fn_7100eeaa48, which tells everyone,
// first calls the script function "CurrentScenario.OnSubAreaChange" with the same five values: four ids and a flag.
// SubAreaChange is an inferred name for the record of the five that the callbacks get by address (the projectile's
// function, fn_7100ac6850, reads the flag at +0x20); it is not laid out here.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"

struct SubAreaChange;
using SubAreaCallback = base::DeferredCallback<const SubAreaChange*>;
static_assert(sizeof(SubAreaCallback) == 0x18, "SubAreaCallback layout");
