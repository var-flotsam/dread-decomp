#pragma once

// One step of a character's movement (the name is inferred: no RTTI, reflected type or string names it), 0x118 bytes:
// where the step starts, how far it goes and where it ends. CCharacterMovement keeps one (fn_71009796dc puts it, with
// the owner, on the collision manager's list) and the movement states and followers build others. fn_7100978aa8,
// fn_71009788f4 and fn_7100978740 start one from a transform, fn_7100978c24 works out its end from a velocity and an
// acceleration, and fn_7100978f18 gives the end to an entity.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct MovementStep {
    f32 time;         // 0x0: the time the step takes, -1 before the first
    Transform start;  // 0x4: where the step starts
    // 0x60: how far the owner's animation and own speed take it, and 0x6c the same less what the floor takes off:
    // fn_71010d2118 works both out, and only the second goes into the end.
    base::math::CVector3D full_displacement;
    base::math::CVector3D displacement;
    base::math::Matrix44 rotation;  // 0x78: how the owner turns in the step
    Transform end;                  // 0xb8: where the step ends
    // Documented unknown: fn_7100978aa8 clears it with the next one, a copy (fn_71009ab50c) takes both along, and
    // nothing found sets or reads it (data/documented_unknowns.csv)
    bool field_0x114;
    // Documented unknown: like field_0x114, cleared and copied, and nothing found sets or reads it
    // (data/documented_unknowns.csv)
    bool field_0x115;
    bool end_valid;  // 0x116: fn_7100978f18 gives the end to the entity only while it is set
};
static_assert(sizeof(MovementStep) == 0x118, "MovementStep layout");
