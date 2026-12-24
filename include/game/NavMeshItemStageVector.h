// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// What spells CNavMeshItemComponent's `stages` as a member: a vector of stages it owns (fn_71009bf9a8 makes one and
// deletes what growing leaves over).
#include <memory>

#include "base/global/CRntVector.h"

class CNavMeshItemStage;
