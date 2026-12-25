#pragma once

// What CBaseTriggerComponent keeps of what is inside it (the names are inferred).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/math/CVector.h"
#include "types.h"

struct WeakHandle;

// A shot, as CShotManager lists them (its vector at +0x58). Not laid out here.
struct Shot;

// An entity inside the trigger, through its weak handle, and where it touches: what fn_7100a4734c appends when it comes
// in and fn_7100a47560 brings up to date.
struct TriggerEntityContact {
    WeakHandle* entity;
    base::math::CVector3D point;
};
static_assert(sizeof(TriggerEntityContact) == 0x18, "TriggerEntityContact layout");

// A shot inside the trigger and where it touches (fn_7100a47950).
struct TriggerShotContact {
    Shot* shot;
    base::math::CVector3D point;
};
static_assert(sizeof(TriggerShotContact) == 0x18, "TriggerShotContact layout");
