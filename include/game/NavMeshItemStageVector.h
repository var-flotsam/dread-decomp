#pragma once

// What spells CNavMeshItemComponent's `stages` as a member: a vector of stages it owns (fn_71009bf9a8 makes one and
// deletes what growing leaves over).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/global/CRntVector.h"

class CNavMeshItemStage;
