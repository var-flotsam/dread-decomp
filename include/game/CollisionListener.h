#pragma once

// What a component gives the collision component to hear of what its colliders touch (the name is inferred: no RTTI,
// reflected type or string names it): an interface without data, at +0x40 of CAttackComponent,
// CFootstepPlatformComponent, CRotationalPlatformComponent and CTunnelTrapMorphballComponent, whose own functions fill
// its virtual table (the second table of each class).
// fn_71008656d8 adds one to a CCollisionComponent for the layers of a mask and fn_71008659c4 takes it off again.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

class CollisionListener {
public:
    virtual ~CollisionListener();
};
static_assert(sizeof(CollisionListener) == 0x8, "CollisionListener layout");
