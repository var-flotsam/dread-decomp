#pragma once

// What spells the reflected collections of owned definitions CEmmyAIComponent holds as members
// (tOverrideGrabPosition, tOverrideDeathPosition, tAutoForbiddenEdges, tAutoGlobalSmartLinks). A member of one needs
// no more of the definition's class than its name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/global/CRntVector.h"

class CEmmyAutoForbiddenEdgesDef;
class CEmmyAutoGlobalSmartLinkDef;
class CEmmyOverrideDeathPositionDef;
