#pragma once

// What spells a query's owned parts as members: querysystem::CQuerySystemDef's arrays of filters and evaluators, and
// the one filter querysystem::CFilterToEvaluator turns into an evaluator. A member needs no more of the two classes
// than their names.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/global/CRntVector.h"

namespace querysystem {
class CEvaluator;
class CFilter;
}  // namespace querysystem
