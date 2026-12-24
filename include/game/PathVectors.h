// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// What spells the reflected collections a path of the scene is made of as members: a rail's sub-rails and their nodes
// (SCameraRail's tSubRails, SCameraSubRail's tNodes), a path's sub-paths and theirs (SLogicPath's tSubPaths,
// SLogicSubPath's tNodes). A member of one needs no more of the element's class than its name.
#include "base/global/CRntVector.h"

class SCameraRailNode;
class SCameraSubRail;
class SLogicPathNode;
class SLogicSubPath;
