#pragma once

// What spells an owned collision shape as a member (CLogicShapeComponent's pLogicShape). A member of it needs no more
// of the shape's class than its name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

namespace game::logic::collision {
class CShape;
}
