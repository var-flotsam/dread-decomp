#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameBlackboard.h"
#include "types.h"

// The two properties as the unit's readers see them (a named definition); here they are built as
// UnkPropertyEx<0x160>.
struct UnkMapNamedDef_ovb0203 : GameBBPropDef {
    u64 field_0x8;
    UnkQualifiedName name;
};
