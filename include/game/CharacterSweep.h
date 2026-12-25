#pragma once

// The sweep that moves a character's collider through the level (the names are inferred: no RTTI, reflected type or
// string names them). fn_7100d4c198 runs one: given its settings, the collider, the displacement and the hits so far,
// it calls the settings' first callback for each contact and the second when it is done.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct WeakHandle;

// The sweep itself, which keeps nothing between two runs: a class with a virtual destructor and no data
// (fn_7100d4c17c builds it; its virtual table is the original's object at 0x7101aa8830).
class CharacterSweep {
public:
    virtual ~CharacterSweep();
};
static_assert(sizeof(CharacterSweep) == 0x8, "CharacterSweep layout");

// A callback into the character's movement, copied into the settings of each sweep.
struct SweepCallback {
    void* context;       // the movement, untyped by design
    void (*function)();  // cast to the step's signature where it is called
};

// An object whose contacts are left out for a time.
struct IgnoredObject {
    WeakHandle* object;
    f32 time_left;
};
static_assert(sizeof(IgnoredObject) == 0x10, "IgnoredObject layout");
