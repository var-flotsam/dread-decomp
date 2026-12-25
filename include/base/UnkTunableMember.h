#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTunableGroup;

// What a group lists first: objects whose first word points back at the group.
struct UnkTunableMember {
    UnkTunableGroup* owner;
};
