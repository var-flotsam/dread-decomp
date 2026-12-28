#pragma once

// One collider of CDemolitionBlockSonarTargetComponent that the sonar can show (the name is inferred: no RTTI,
// reflected type or string names it). fn_7100a0ed5c builds it from the owner, the collider and an id; it is polymorphic
// (its virtual table is the original's object at 0x7101a8b8a0, its destructor fn_7100a0ef60). fn_7100a0f37c says
// whether the collider is on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct WeakHandle;

struct SonarCollider {
    virtual ~SonarCollider();
    WeakHandle* owner;     // 0x8: the component's actor
    WeakHandle* collider;  // 0x10
    u64 type;              // 0x18: the hash of an id, the unit's own for every collider of a block
};
static_assert(sizeof(SonarCollider) == 0x20, "SonarCollider layout");
