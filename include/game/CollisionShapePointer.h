// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// What spells an owned collision shape as a member (CLogicShapeComponent's pLogicShape). A member of it needs no more
// of the shape's class than its name.
#include <memory>

namespace game::logic::collision {
class CShape;
}
