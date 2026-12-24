// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// What spells a query's owned parts as members: querysystem::CQuerySystemDef's arrays of filters and evaluators, and
// the one filter querysystem::CFilterToEvaluator turns into an evaluator. A member needs no more of the two classes
// than their names.
#include <memory>

#include "base/global/CRntVector.h"

namespace querysystem {
class CEvaluator;
class CFilter;
}  // namespace querysystem
